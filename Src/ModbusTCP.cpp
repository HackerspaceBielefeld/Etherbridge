/*
 * ModbusTCP.cpp
 *
 *  Created on: Jun 5, 2025
 *      Author: Fki
 *
 *  Modbus TCP/UDP side of the gateway on the network library (Libs/Net):
 *  receives requests, checks them, queues them in rtuQueue and sends the
 *  responses back.
 */

#include <cstring>

#include "Board.hpp"
#include "ProjectSettings.h"
#include "main.h"
#include "ModbusTCP.h"
#include "crc.hpp"

constinit Net::UdpSocket modbusUdp(net);
constinit Net::TcpServer modbusTcp(net);
constinit Net::Dhcp dhcp(net);

namespace
{
const uint8_t masks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

constexpr uint8_t mbapSize = 6;         // transaction ID, protocol ID, length (unit ID not included)

// Modbus TCP requests per socket waiting in the RTU queue. While > 0 the
// connection is busy and never closed by the TCP server.
uint8_t requestsInQueue[Net::W5500::socketCount];

// Incomplete Modbus TCP frame per socket: since when the rest is missing.
struct PartialFrame
{
    bool waiting = false;
    uint8_t generation = 0;     // of the connection the data belongs to
    uint32_t since = 0;
};
PartialFrame partialFrame[Net::W5500::socketCount];

bool staticFallback = false;    // static IP applied because DHCP has no lease

Net::Ip4 toIp(const uint8_t a[4])
{
    return Net::Ip4(a[0], a[1], a[2], a[3]);
}

Net::MacAddress toMac(const uint8_t m[6])
{
    return Net::MacAddress{ m[0], m[1], m[2], m[3], m[4], m[5] };
}

Net::IpConfig staticConfig()
{
    return Net::IpConfig{ toIp(data.config.ip), toIp(data.config.subnet), toIp(data.config.gateway), toIp(data.config.dns) };
}

/// Same client: the same TCP connection, or the same UDP address and port.
bool sameClient(const RequestHeader & a, const RequestHeader & b)
{
    if ((a.requestType & TCP_REQUEST) != (b.requestType & TCP_REQUEST)) {
        return false;
    }
    if (a.requestType & TCP_REQUEST) {
        return a.conn == b.conn;
    }
    return a.remIP == b.remIP && a.remPort == b.remPort;
}

/// Requests of this client in the queue.
size_t requestsOf(const RequestHeader & client)
{
    size_t n = 0;
    for (size_t i = 0; i < rtuQueue.size(); i++) {
        if (sameClient(rtuQueue.at(i).header, client)) {
            n++;
        }
    }
    return n;
}

/**
 * Builds the Modbus exception response to a request.
 * @param inBuffer  received Modbus TCP/UDP or RTU over TCP/UDP request
 * @param errorCode Modbus exception code
 * @param out       response, at least 9 bytes
 * @return length of the response
 */
uint8_t buildException(const uint8_t inBuffer[], uint8_t errorCode, uint8_t out[9])
{
    uint8_t i = 0;
    if (!data.config.enableRtuOverTcp) {
        memcpy(out, inBuffer, 5);   // MBAP: transaction ID, protocol ID, length high byte
        out[5] = 0x03;              // length low byte: unit ID + function + exception code
        i = mbapSize;
    }
    const uint8_t addressPos = data.config.enableRtuOverTcp ? 0 : mbapSize;  // unit ID
    out[i++] = inBuffer[addressPos];                // address
    out[i++] = inBuffer[addressPos + 1] + 0x80;     // function + 0x80
    out[i++] = errorCode;
    if (data.config.enableRtuOverTcp) {
        ModbusCrc::append(out, i);  // RTU frame starts at out[0], i == 3
        i += 2;
    }
    return i;
}

void forgetPartial(uint8_t socket)
{
    if (socket < Net::W5500::socketCount) {
        partialFrame[socket].waiting = false;
    }
}

/// The rest of a Modbus TCP frame is missing: wait up to TCP_FRAME_TIMEOUT,
/// then close the connection (the stream cannot be resynchronised).
void waitForRest(const Net::TcpServer::Connection & c)
{
    PartialFrame & p = partialFrame[c.socket];
    const uint32_t now = net.millis();
    if (!p.waiting || p.generation != c.generation) {
        p = PartialFrame{ true, c.generation, now };
    } else if (now - p.since > TCP_FRAME_TIMEOUT) {
        data.errorCnt[ERROR_TCP]++;
        modbusTcp.close(c);
        p.waiting = false;
    }
}

/// Checks a request and answers with an exception if it is refused.
void handleTcpRequest(const Net::TcpServer::Connection & c, const uint8_t inBuffer[], uint16_t length)
{
    const uint8_t errorCode = checkRequest(inBuffer, length, modbusTcp.remoteIp(c), modbusTcp.remotePort(c), TCP_REQUEST, c);
    if (errorCode) {
        uint8_t outBuffer[9];
        modbusTcp.write(c, outBuffer, buildException(inBuffer, errorCode, outBuffer));
    }
}

/**
 * Receives one request of a TCP connection.
 *
 * Modbus TCP: TCP is a stream, a segment may carry several requests (a client
 * sending without waiting for the responses) or only part of one. The frame
 * is delimited by the MBAP length field: one complete frame is taken per
 * call, a partial one waits for its rest. A header that is not Modbus closes
 * the connection, because the frame boundaries are lost.
 *
 * Modbus RTU over TCP has no length field: everything received is one frame.
 */
void recvTcp(const Net::TcpServer::Connection & c)
{
    const uint16_t available = modbusTcp.available(c);

    if (data.config.enableRtuOverTcp) {
        uint8_t inBuffer[MODBUS_SIZE];
        const uint16_t length = modbusTcp.read(c, inBuffer, sizeof(inBuffer));
        if (available > length) {
            modbusTcp.read(c, nullptr, available - length);   // too long for an RTU frame: drop it
            data.errorCnt[ERROR_TCP]++;
            return;
        }
        handleTcpRequest(c, inBuffer, length);
        return;
    }

    if (available < mbapSize + 1) {
        waitForRest(c);
        return;
    }
    uint8_t inBuffer[mbapSize + MODBUS_SIZE - 2];   // MBAP + unit ID + PDU
    modbusTcp.peek(c, inBuffer, mbapSize);
    const uint16_t length = static_cast<uint16_t>((inBuffer[4] << 8) | inBuffer[5]);  // unit ID + PDU
    if (inBuffer[2] != 0x00 || inBuffer[3] != 0x00 || length < 2 || length > MODBUS_SIZE - 2) {
        data.errorCnt[ERROR_TCP]++;
        forgetPartial(c.socket);
        modbusTcp.close(c);
        return;
    }
    const uint16_t frameLength = static_cast<uint16_t>(mbapSize + length);
    if (available < frameLength) {
        waitForRest(c);
        return;
    }
    forgetPartial(c.socket);
    modbusTcp.read(c, inBuffer, frameLength);
    handleTcpRequest(c, inBuffer, frameLength);
}
} // namespace

/**************************************************************************/
/*!
  @brief Resets the W5500, gets an IP by DHCP (or applies the static IP),
  starts Modbus UDP and Modbus TCP. Nothing blocks except the W5500 reset.
*/
/**************************************************************************/
bool startEthernet() {
  const Net::MacAddress mac = toMac(data.mac);
  if (!net.begin(mac)) {
    return false;
  }
  net.setRetry(TCP_RETRANSMISSION_TIMEOUT, TCP_RETRANSMISSION_COUNT);

  staticFallback = false;
  if (data.config.enableDhcp) {
    dhcp.start(mac, DHCP_TIMEOUT);
  } else {
    dhcp.stop();
    net.setIpConfig(staticConfig());
  }

  modbusUdp.open(data.config.udpPort);
  modbusTcp.begin(Net::TcpServer::Config{
    data.config.tcpPort,
    MODBUS_TCP_CONNECTIONS,
    data.config.tcpTimeout * 1000UL,  // idle connections may be closed for a new client
    0,                                // no TCP keep-alive
  });
  memset(requestsInQueue, 0, sizeof(requestsInQueue));
  for (PartialFrame & p : partialFrame) {
    p.waiting = false;
  }
  return true;
}

void maintainEthernet() {
  net.poll();

  if (data.config.enableDhcp) {
    dhcp.poll();
    if (dhcp.bound()) {
      staticFallback = false;
    } else if (dhcp.failed() && !staticFallback) {
      net.setIpConfig(staticConfig());  // DHCP keeps trying, a lease replaces it
      staticFallback = true;
    }
  }

  if (!modbusUdp.isOpen()) {
    modbusUdp.open(data.config.udpPort);  // no free socket at start-up
  }

  modbusTcp.poll();
  const Net::TcpServer::Connection c = modbusTcp.nextReadable();
  if (c.valid()) {
    recvTcp(c);
  }
}

/**************************************************************************/
/*!
  @brief Receives Modbus UDP (or Modbus RTU over UDP) messages, calls @ref checkRequest()
*/
/**************************************************************************/
void recvUdp() {
  Net::UdpSocket::Datagram dg;
  if (!modbusUdp.receive(dg)) {
    return;
  }
  uint8_t inBuffer[mbapSize + MODBUS_SIZE - 2];   // Modbus TCP: MBAP + unit ID + PDU, no CRC
                                                  // Modbus RTU: unit ID + PDU + CRC (2 bytes shorter)
  memset(inBuffer, 0, sizeof(inBuffer));
  modbusUdp.read(inBuffer, sizeof(inBuffer));
  modbusUdp.discard();
  if (dg.length > sizeof(inBuffer)) {
    data.errorCnt[ERROR_TCP]++;  // longer than any Modbus frame
    return;
  }
  const uint8_t errorCode = checkRequest(inBuffer, dg.length, dg.remoteIp, dg.remotePort, UDP_REQUEST);
  if (errorCode) {
    uint8_t outBuffer[9];
    const uint8_t len = buildException(inBuffer, errorCode, outBuffer);
    if (modbusUdp.beginPacket(dg.remoteIp, dg.remotePort)) {
      modbusUdp.write(outBuffer, len);
      modbusUdp.endPacket();
    }
  }
}

/**************************************************************************/
/*!
  @brief Checks a Modbus TCP/UDP request (MBAP header, or CRC for Modbus RTU
  over TCP/UDP), the unit ID and the queue, and queues the request for the
  RTU bus. Malformed requests are dropped without an answer.
  @param inBuffer Modbus TCP/UDP request
  @param msgLength Length of the request
  @param remoteIP Remote IP
  @param remotePort Remote port
  @param requestType TCP_REQUEST or UDP_REQUEST
  @param conn TCP connection of the client (TCP requests only)
  @return Modbus exception code to be sent back, 0 if queued or dropped.
*/
/**************************************************************************/
uint8_t checkRequest(const uint8_t inBuffer[], uint16_t msgLength, const Net::Ip4 & remoteIP, uint16_t remotePort,
                     uint8_t requestType, const Net::TcpServer::Connection & conn) {
  const uint8_t addressPos = data.config.enableRtuOverTcp ? 0 : mbapSize;  // unit ID
  if (data.config.enableRtuOverTcp) {
    if (!ModbusCrc::check(inBuffer, msgLength)) {
      data.errorCnt[ERROR_TCP]++;
      return 0;
    }
    msgLength = static_cast<uint16_t>(msgLength - 2);  // the CRC is not queued
  } else {
    if (msgLength < mbapSize || inBuffer[2] != 0x00 || inBuffer[3] != 0x00
        || ((inBuffer[4] << 8) | inBuffer[5]) != msgLength - mbapSize) {
      data.errorCnt[ERROR_TCP]++;
      return 0;
    }
    msgLength = static_cast<uint16_t>(msgLength - mbapSize);
  }
  // Unit ID + PDU must fit into one RTU frame: 2 (unit ID, function code) to 254 bytes
  // (256 byte RTU frame minus CRC, Modbus over serial line 2.5.1.1).
  if (msgLength < 2 || msgLength > MODBUS_SIZE - 2) {
    data.errorCnt[ERROR_TCP]++;
    return 0;
  }
  const uint8_t unit = inBuffer[addressPos];
  if (unit > MAX_SLAVES) {
    data.errorCnt[SLAVE_ERROR_0A]++;
    return 0x0A;  // reserved address 248..255: no device on the bus (Gateway Path Unavailable)
  }

  RequestHeader header{
    { inBuffer[0], inBuffer[1] },  // tid (ignored in Modbus RTU over TCP/UDP)
    uint8_t(msgLength),            // msgLen
    remoteIP,                      // remIP
    remotePort,                    // remPort
    requestType,                   // requestType
    0,                             // atts
    conn,                          // conn
  };
  // Queue full, or this client already holds its share of it
  if (rtuQueue.full() || requestsOf(header) >= MAX_CLIENT_REQUESTS) {
    data.errorCnt[SLAVE_ERROR_0A]++;
    return 0x0A;  // Gateway Path Unavailable (overloaded)
  }
  // Only one request at a time to a slave that did not respond
  if (getSlaveStatus(unit, SLAVE_ERROR_0B_QUEUE)) {
    data.errorCnt[SLAVE_ERROR_0B]++;
    return 0x0B;  // Gateway Target Device Failed to Respond
  } else if (getSlaveStatus(unit, SLAVE_ERROR_0B)) {
    setSlaveStatus(unit, SLAVE_ERROR_0B_QUEUE, true);
  }
  if (unit == 0x00) {
    header.requestType |= BROADCAST_REQUEST;  // only one attempt, BROADCAST_DELAY, no response expected
  }

  if ((requestType & TCP_REQUEST) && conn.socket < Net::W5500::socketCount) {
    requestsInQueue[conn.socket]++;
    modbusTcp.setBusy(conn, true);
  }
  Request * r = rtuQueue.push();  // not full, checked above
  r->header = header;
  memcpy(r->frame, &inBuffer[addressPos], msgLength);
  return 0;
}

void setSlaveStatus(const uint8_t slave, uint8_t status, const bool value) {
  if (slave > MAX_SLAVES || status > SLAVE_ERROR_0B_QUEUE) return;  // reserved address (248..255) or invalid status
  if (value == 0) {
    slaveStatus[status][slave / 8] &= ~masks[slave & 7];
  } else {
    for (uint8_t i = 0; i <= SLAVE_ERROR_0B_QUEUE; i++) {
      slaveStatus[i][slave / 8] &= ~masks[slave & 7];  // set all other flags to false, SLAVE_ERROR_0B_QUEUE is the last slave status
    }
    slaveStatus[status][slave / 8] |= masks[slave & 7];
    if (status != SLAVE_ERROR_0B_QUEUE) data.errorCnt[status]++;  // there is no counter for SLAVE_ERROR_0B_QUEUE
  }
}

bool getSlaveStatus(const uint8_t slave, const uint8_t status) {
  if (slave > MAX_SLAVES || status > SLAVE_ERROR_0B_QUEUE) return false;  // reserved address (248..255) or invalid status
  return (slaveStatus[status][slave / 8] & masks[slave & 7]) > 0;
}

void sendResponse(const uint8_t MBAP[], const uint8_t PDU[], const uint16_t pduLength) {
  const RequestHeader & header = rtuQueue.front().header;

  // One buffer: TCP write() and UDP datagrams go out in one piece.
  uint8_t out[mbapSize + MODBUS_SIZE];
  uint16_t len;
  if (data.config.enableRtuOverTcp) {
    memcpy(out, PDU, pduLength);
    len = pduLength;
  } else {
    memcpy(out, MBAP, mbapSize);
    memcpy(&out[mbapSize], PDU, pduLength - 2);  // send without CRC
    len = static_cast<uint16_t>(mbapSize + pduLength - 2);
  }

  if (header.requestType & UDP_REQUEST) {
    if (modbusUdp.beginPacket(header.remIP, header.remPort)) {
      modbusUdp.write(out, len);
      modbusUdp.endPacket();
    }
  } else if (header.requestType & TCP_REQUEST) {
    modbusTcp.write(header.conn, out, len);  // false if the client has gone in the meantime
  }
  deleteRequest();
}

void deleteRequest()  // removes the oldest request from the queue
{
  const RequestHeader & header = rtuQueue.front().header;
  if ((header.requestType & TCP_REQUEST) && header.conn.socket < Net::W5500::socketCount) {
    uint8_t & pending = requestsInQueue[header.conn.socket];
    if (pending > 0 && --pending == 0) {
      modbusTcp.setBusy(header.conn, false);
    }
  }
  rtuQueue.pop();
}

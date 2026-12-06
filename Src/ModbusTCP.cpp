/*
 * ModbusTCP.cpp
 *
 *  Created on: Jun 5, 2025
 *      Author: Fki
 *
 *  Modbus TCP/UDP side of the gateway on the network library (Libs/Net).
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

// Modbus TCP requests per socket waiting in the RTU queue. While > 0 the
// connection is busy and never closed by the TCP server.
uint8_t requestsInQueue[Net::W5500::socketCount];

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
        i = 6;
    }
    uint8_t addressPos = 6 * !data.config.enableRtuOverTcp;  // position of slave address in the incoming TCP/UDP message (0 for Modbus RTU over TCP/UDP and 6 for Modbus TCP/UDP)
    out[i++] = inBuffer[addressPos];                // address
    out[i++] = inBuffer[addressPos + 1] + 0x80;     // function + 0x80
    out[i++] = errorCode;
    if (data.config.enableRtuOverTcp) {
        ModbusCrc::append(out, i);  // RTU frame starts at out[0], i == 3
        i += 2;
    }
    return i;
}

/**
 * Receives a Modbus TCP (or Modbus RTU over TCP) request and calls checkRequest().
 */
void recvTcp(const Net::TcpServer::Connection & c)
{
    uint8_t inBuffer[MODBUS_SIZE + 4];  // Modbus TCP frame is 4 bytes longer than Modbus RTU frame
                                        // Modbus TCP/UDP frame: [0][1] transaction ID, [2][3] protocol ID, [4][5] length and [6] unit ID (address).....
                                        // Modbus RTU frame: [0] address.....
    memset(inBuffer, 0, sizeof(inBuffer));
    const uint16_t received = modbusTcp.available(c);
    const uint16_t msgLength = modbusTcp.read(c, inBuffer, sizeof(inBuffer));
    if (received > msgLength) {
        modbusTcp.read(c, nullptr, received - msgLength);  // too long for a Modbus frame: drop the rest
    }
    // A truncated frame fails the MBAP length or CRC check in checkRequest().
    const uint16_t length = (received > msgLength) ? sizeof(inBuffer) : msgLength;
    uint8_t errorCode = checkRequest(inBuffer, length, modbusTcp.remoteIp(c), modbusTcp.remotePort(c), TCP_REQUEST, c);
    if (errorCode) {
        uint8_t outBuffer[9];
        modbusTcp.write(c, outBuffer, buildException(inBuffer, errorCode, outBuffer));
    }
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

void scanRequest() {
  // Insert scan request into queue, allow only one scan request in a queue
  static uint8_t scanCommand[] = { SCAN_FUNCTION_FIRST, 0x00, SCAN_DATA_ADDRESS, 0x00, 0x01 };
  if (scanCounter != 0 && queueHeaders.available() > 1 && queueData.available() > sizeof(scanCommand) + 1 && scanReqInQueue == false) {
    scanReqInQueue = true;
    // Store scan request in request queue
    queueHeaders.push(header_t{
      { 0x00, 0x00 },           // tid[2]
      sizeof(scanCommand) + 1,  // msgLen
      Net::Ip4{},               // remIP
      0,                        // remPort
      SCAN_REQUEST,             // requestType
      0,                        // atts
    });
    queueData.push(scanCounter);  // address of the scanned slave
    for (uint8_t i = 0; i < sizeof(scanCommand); i++) {
      queueData.push(scanCommand[i]);
    }
    if (scanCommand[0] == SCAN_FUNCTION_FIRST) {
      scanCommand[0] = SCAN_FUNCTION_SECOND;
    } else {
      scanCommand[0] = SCAN_FUNCTION_FIRST;
      scanCounter++;
    }
    if (scanCounter == MAX_SLAVES + 1) scanCounter = 0;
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
  uint8_t inBuffer[MODBUS_SIZE + 4];  // Modbus TCP frame is 4 bytes longer than Modbus RTU frame
                                      // Modbus TCP/UDP frame: [0][1] transaction ID, [2][3] protocol ID, [4][5] length and [6] unit ID (address)..... no CRC
                                      // Modbus RTU frame: [0] address.....[n-1][n] CRC
  memset(inBuffer, 0, sizeof(inBuffer));
  modbusUdp.read(inBuffer, sizeof(inBuffer));
  modbusUdp.discard();
  // A datagram longer than the buffer fails the MBAP length or CRC check.
  const uint16_t msgLength = (dg.length > sizeof(inBuffer)) ? sizeof(inBuffer) : dg.length;
  uint8_t errorCode = checkRequest(inBuffer, msgLength, dg.remoteIp, dg.remotePort, UDP_REQUEST);
  if (errorCode) {
    // send back message with error code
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
  @brief Checks Modbus TCP/UDP requests (correct MBAP header,
  CRC in case of Modbus RTU over TCP/UDP), checks availability of queue,
  stores requests into queue or returns an error.
  @param inBuffer Modbus TCP/UDP requests
  @param msgLength Length of the Modbus TCP/UDP requests
  @param remoteIP Remote IP
  @param remotePort Remote port
  @param requestType UDP or TCP, priority or scan request
  @param conn TCP connection of the client (TCP requests only)
  @return Modbus error code to be sent back to the recipient.
*/
/**************************************************************************/
uint8_t checkRequest(uint8_t inBuffer[], uint16_t msgLength, const Net::Ip4 & remoteIP, uint16_t remotePort,
                     uint8_t requestType, const Net::TcpServer::Connection & conn) {
  uint8_t addressPos = 6 * !data.config.enableRtuOverTcp;  // position of slave address in the incoming TCP/UDP message (0 for Modbus RTU over TCP/UDP and 6 for Modbus TCP/UDP)
  if (data.config.enableRtuOverTcp) {                   // check CRC for Modbus RTU over TCP/UDP
    if (ModbusCrc::check(inBuffer, msgLength) == false) {
      data.errorCnt[ERROR_TCP]++;
      return 0;  // drop request and do not return any error code
    }
  } else {  // check MBAP header structure for Modbus TCP/UDP
    if (inBuffer[2] != 0x00 || inBuffer[3] != 0x00 || inBuffer[4] != 0x00 || inBuffer[5] != msgLength - 6) {
      data.errorCnt[ERROR_TCP]++;
      return 0;  // drop request and do not return any error code
    }
  }
  msgLength = msgLength - addressPos - (2 * data.config.enableRtuOverTcp);  // in Modbus RTU over TCP/UDP do not store CRC
  // Unit ID + PDU must fit into one RTU frame: 2 (unit ID, function code) to 254 bytes
  // (256 byte RTU frame minus CRC, Modbus over serial line 2.5.1.1).
  if (msgLength < 2 || msgLength > MODBUS_SIZE - 2) {
    data.errorCnt[ERROR_TCP]++;
    return 0;  // drop request and do not return any error code
  }
  // check if we have space in request queue
  if (queueHeaders.available() < 1 || queueData.available() < msgLength) {
    setSlaveStatus(inBuffer[addressPos], SLAVE_ERROR_0A, true, false);
    return 0x0A;  // return Modbus error code 10 (Gateway Overloaded)
  }
  // allow only one request to non responding slaves
  if (getSlaveStatus(inBuffer[addressPos], SLAVE_ERROR_0B_QUEUE)) {
    data.errorCnt[SLAVE_ERROR_0B]++;
    return 0x0B;  // return Modbus error code 11 (Gateway Target Device Failed to Respond)
  } else if (getSlaveStatus(inBuffer[addressPos], SLAVE_ERROR_0B)) {
    setSlaveStatus(inBuffer[addressPos], SLAVE_ERROR_0B_QUEUE, true, false);
  } else {
    // Add PRIORITY_REQUEST flag to requests for responding slaves
    requestType = requestType | PRIORITY_REQUEST;
    priorityReqInQueue++;
  }
  if (inBuffer[addressPos] == 0x00) {          // Modbus Broadcast
    requestType = requestType | SCAN_REQUEST;  // Treat broadcast as scan (only one attempt, short timeout, do not expect response)
  }
  // all checkes passed OK, we can store the incoming data in request queue
  if ((requestType & TCP_REQUEST) && conn.socket < Net::W5500::socketCount) {
    requestsInQueue[conn.socket]++;
    modbusTcp.setBusy(conn, true);
  }
  // Store in request queue
  queueHeaders.push(header_t{
    { inBuffer[0], inBuffer[1] },  // tid[2] (ignored in Modbus RTU over TCP/UDP)
    uint8_t(msgLength),            // msgLen
    remoteIP,                      // remIP
    remotePort,                    // remPort
    uint8_t(requestType),          // requestType
    0,                             // atts
    conn,                          // conn
  });
  for (uint8_t i = 0; i < msgLength; i++) {
    queueData.push(inBuffer[i + addressPos]);
  }
  if (queueData.size() > queueDataSize) queueDataSize = queueData.size();
  if (queueHeaders.size() > queueHeadersSize) queueHeadersSize = queueHeaders.size();
  return 0;
}

void setSlaveStatus(const uint8_t slave, uint8_t status, const bool value, const bool isScan) {
  if (slave > MAX_SLAVES || status > SLAVE_ERROR_0B_QUEUE) return;  // reserved address (248..255) or invalid status
  if (value == 0) {
    slaveStatus[status][slave / 8] &= ~masks[slave & 7];
  } else {
    for (uint8_t i = 0; i <= SLAVE_ERROR_0B_QUEUE; i++) {
      slaveStatus[i][slave / 8] &= ~masks[slave & 7];  // set all other flags to false, SLAVE_ERROR_0B_QUEUE is the last slave status
    }
    slaveStatus[status][slave / 8] |= masks[slave & 7];
    if (status != SLAVE_ERROR_0B_QUEUE && isScan == false) data.errorCnt[status]++;  // there is no counter for SLAVE_ERROR_0B_QUEUE, ignor scans in statistics
  }
}

bool getSlaveStatus(const uint8_t slave, const uint8_t status) {
  if (slave > MAX_SLAVES || status > SLAVE_ERROR_0B_QUEUE) return false;  // reserved address (248..255) or invalid status
  return (slaveStatus[status][slave / 8] & masks[slave & 7]) > 0;
}

void sendResponse(const uint8_t MBAP[], const uint8_t PDU[], const uint16_t pduLength) {
  header_t myHeader = queueHeaders.first();
  responseLen = 0;
  while (responseLen < pduLength) {  // include CRC
    if (responseLen < MAX_RESPONSE_LEN) {
      response[responseLen] = PDU[responseLen];
    }
    responseLen++;
  }

  // One buffer: TCP write() and UDP datagrams go out in one piece.
  uint8_t out[6 + MODBUS_SIZE];
  uint16_t len;
  if (data.config.enableRtuOverTcp) {
    memcpy(out, PDU, pduLength);
    len = pduLength;
  } else {
    memcpy(out, MBAP, 6);
    memcpy(&out[6], PDU, pduLength - 2);  // send without CRC
    len = static_cast<uint16_t>(6 + pduLength - 2);
  }

  if (myHeader.requestType & UDP_REQUEST) {
    if (modbusUdp.beginPacket(myHeader.remIP, myHeader.remPort)) {
      modbusUdp.write(out, len);
      modbusUdp.endPacket();
    }
  } else if (myHeader.requestType & TCP_REQUEST) {
    modbusTcp.write(myHeader.conn, out, len);  // false if the client has gone in the meantime
  }    // else SCAN_REQUEST (no data.ethCnt[DATA_TX], but yes delete request)
  deleteRequest();
}

void deleteRequest()  // delete request from queue
{
  header_t myHeader = queueHeaders.first();
  if (myHeader.requestType & SCAN_REQUEST) scanReqInQueue = false;
  if ((myHeader.requestType & TCP_REQUEST) && myHeader.conn.socket < Net::W5500::socketCount) {
    uint8_t & pending = requestsInQueue[myHeader.conn.socket];
    if (pending > 0 && --pending == 0) {
      modbusTcp.setBusy(myHeader.conn, false);
    }
  }
  if (myHeader.requestType & PRIORITY_REQUEST) priorityReqInQueue--;
  for (size_t i = 0; i < myHeader.msgLen; i++) {
    queueData.shift();
  }
  queueHeaders.shift();
}

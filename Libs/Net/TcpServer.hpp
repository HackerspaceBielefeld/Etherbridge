/**
* @file     TcpServer.hpp
* @brief    TCP server on one port with up to maxConnections chip sockets.
*           Keeps one socket listening, closes half-closed and idle
*           connections and frees the oldest idle one when a new client needs
*           a socket. Nothing blocks: write() copies to the chip and starts
*           SEND, completion is tracked in poll().
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef NET_TCPSERVER_HPP_
#define NET_TCPSERVER_HPP_

#include <cstdint>
#include "Net/Interface.hpp"

namespace Net
{

class TcpServer
{
public:
    struct Config
    {
        uint16_t port;
        uint8_t maxConnections;     // chip sockets this server may use (incl. the listening one)
        uint32_t idleTimeoutMs;     // only connections idle longer than this may be closed to
                                    // make room for a new client, 0 = never
        uint8_t keepAlive5s;        // TCP keep-alive interval in 5 s units, 0 = off
    };

    /// Handle of one connection. The generation changes whenever the socket
    /// gets a new client, so a stale handle (e.g. of a queued Modbus request
    /// whose client has gone) is detected instead of answering the wrong peer.
    struct Connection
    {
        uint8_t socket = Interface::noSocket;
        uint8_t generation = 0;

        constexpr bool valid(void) const { return socket != Interface::noSocket; }
        constexpr bool operator==(const Connection &) const = default;
    };

    constexpr explicit TcpServer(Interface & net) : net(net) {}

    /// Starts serving with the given configuration (runtime values, e.g. from EEPROM).
    void begin(const Config & cfg);
    void stop(void);

    /// Call from the main loop: listening socket, connection states,
    /// half-closed/idle connections, SEND completion.
    void poll(void);

    /// Next connection with received data (round robin), invalid if none.
    Connection nextReadable(void);

    bool isConnected(const Connection & c) const;
    uint16_t available(const Connection & c) const;

    /// Copies up to len received bytes without releasing them (the next read()
    /// returns them again), e.g. to look at a length field first.
    uint16_t peek(const Connection & c, uint8_t * buf, uint16_t len) const;
    /// Copies up to len received bytes and releases them to the chip (RECV).
    /// buf == nullptr skips the bytes.
    uint16_t read(const Connection & c, uint8_t * buf, uint16_t len);

    /// Copies len bytes to the TX buffer and starts SEND. While a previous
    /// SEND is still running the data waits in the buffer and goes out with
    /// the next SEND after SEND_OK (poll()). All or nothing: false if the
    /// connection is gone or the TX buffer has less than len bytes free.
    bool write(const Connection & c, const uint8_t * data, uint16_t len);

    /// true when everything written has left the chip (or the client is gone),
    /// e.g. to close a connection after the last response.
    bool sendComplete(const Connection & c) const;

    /// Graceful close (DISCON), the socket is reused once the chip has closed it.
    void close(const Connection & c);

    Ip4 remoteIp(const Connection & c) const;
    uint16_t remotePort(const Connection & c) const;

    /// A busy connection (e.g. a Modbus request in the RTU queue) is never
    /// closed for idleness or to make room for a new client.
    void setBusy(const Connection & c, bool busy);

private:
    struct Slot
    {
        uint8_t socket = Interface::noSocket;
        uint8_t generation = 0;
        bool connected = false;     // Established/CloseWait seen for the current client
        bool busy = false;
        bool sending = false;       // SEND issued, SEND_OK/TIMEOUT not yet seen
        bool sendQueued = false;    // data in the TX buffer waits for the next SEND
        uint16_t queuedEnd = 0;     // TX offset after the queued data (kept in software, see W5500.hpp)
        uint16_t queuedLength = 0;  // queued bytes, not yet reflected in Sn_TX_FSR
        bool rxPending = false;     // RECV event seen, data may be waiting
        bool closing = false;       // DISCON issued
        uint32_t lastActivity = 0;  // last traffic, or time of DISCON while closing
    };

    static constexpr uint8_t maxSlots = W5500::socketCount;
    static constexpr uint32_t scanIntervalMs = 100;   // status scan without events
    static constexpr uint32_t closeTimeoutMs = 500;   // FIN handshake, then CLOSE

    uint8_t slotCount(void) const;
    Slot * slotOf(const Connection & c);
    const Slot * slotOf(const Connection & c) const;
    void openListener(Slot & slot);
    void scan(Slot & slot, uint32_t now, bool & listening, Slot * & oldestIdle);
    void startClose(Slot & slot, uint32_t now);

    Interface & net;
    Config config{};
    Slot slots[maxSlots] = {};
    uint8_t nextRead = 0;
    bool running = false;
    uint32_t lastScan = 0;
    uint8_t generationCounter = 0;  // server-wide, so a reused socket never repeats a handle soon
};

} // namespace Net

#endif /* NET_TCPSERVER_HPP_ */

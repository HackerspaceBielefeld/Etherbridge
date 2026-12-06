/**
* @file     UdpSocket.hpp
* @brief    UDP socket on one chip socket. Datagrams are received one at a
*           time; sending is non-blocking (the chip reports SEND_OK or, if
*           ARP fails, TIMEOUT later).
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef NET_UDPSOCKET_HPP_
#define NET_UDPSOCKET_HPP_

#include <cstdint>
#include "Net/Interface.hpp"

namespace Net
{

class UdpSocket
{
public:
    struct Datagram
    {
        Ip4 remoteIp;
        uint16_t remotePort = 0;
        uint16_t length = 0;      // payload bytes
    };

    constexpr explicit UdpSocket(Interface & net) : net(net) {}

    /// Allocates a chip socket and opens it on localPort. false: no free
    /// socket or the chip did not accept the command.
    bool open(uint16_t localPort, uint8_t modeFlags = 0);
    void close(void);
    bool isOpen(void) const { return socket != Interface::noSocket; }

    // ---- receive ------------------------------------------------------------

    /// Starts the next waiting datagram (drops the rest of the current one).
    /// false if none is waiting.
    bool receive(Datagram & dg);

    /// Copies up to len bytes of the current datagram, returns the number
    /// copied. buf == nullptr skips the bytes.
    uint16_t read(uint8_t * buf, uint16_t len);

    /// Drops the rest of the current datagram and releases its RX space.
    void discard(void);

    // ---- send ---------------------------------------------------------------

    /// true if the previous datagram has left the chip (SEND_OK or TIMEOUT).
    bool canSend(void);

    /// Starts a datagram. false while the previous one is still being sent.
    bool beginPacket(const Ip4 & ip, uint16_t port);

    /// Appends to the datagram. false if it does not fit the TX buffer; the
    /// datagram is then dropped at endPacket().
    bool write(const uint8_t * data, uint16_t len);

    /// Sends the datagram (SEND) and returns at once. false if it was dropped.
    bool endPacket(void);

    /// Number of datagrams the chip could not deliver (ARP timeout).
    uint32_t sendTimeouts(void) const { return timeouts; }

private:
    void updateSendState(void);

    Interface & net;
    uint8_t socket = Interface::noSocket;
    uint16_t rxRemaining = 0;       // payload bytes of the current datagram not yet read
    uint16_t rxPtr = 0;             // next RX offset (kept in software, see W5500.hpp)
    bool rxStarted = false;         // a datagram was started, RECV still due
    bool inPacket = false;          // between beginPacket() and endPacket()
    bool txOverflow = false;
    bool sending = false;           // SEND issued, SEND_OK/TIMEOUT not yet seen
    uint16_t txStart = 0;           // Sn_TX_WR at beginPacket(), the datagram is written from here
    uint16_t txSpace = 0;           // Sn_TX_FSR at beginPacket()
    uint16_t txLength = 0;          // bytes written since beginPacket()
    uint32_t timeouts = 0;
};

} // namespace Net

#endif /* NET_UDPSOCKET_HPP_ */

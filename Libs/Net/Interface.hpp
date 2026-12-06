/**
* @file     Interface.hpp
* @brief    Network interface: owns the chip, the IP configuration and the
*           socket allocation. Collects socket events from INTn for the
*           protocol objects (UdpSocket, TcpServer, Dhcp).
*
*           Nothing blocks except begin() (hardware reset, about 3 ms at boot).
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef NET_INTERFACE_HPP_
#define NET_INTERFACE_HPP_

#include <cstdint>
#include "Net/Address.hpp"
#include "Net/Hal.hpp"
#include "Net/W5500.hpp"

namespace Net
{

class Interface
{
public:
    static constexpr uint8_t noSocket = 0xFF;

    constexpr Interface(const Hal & hal, const W5500 & chip) : hal(hal), chip(chip) {}

    /// Hardware reset (RSTn), chip detection, MAC address. Returns false if no
    /// W5500 answers. Blocking (about 3 ms), call once at start-up.
    bool begin(const MacAddress & mac);

    /// Applies a static or DHCP-provided configuration to the chip.
    void setIpConfig(const IpConfig & cfg);
    const IpConfig & ipConfig(void) const { return config; }

    /// TCP/UDP retransmission: timeout in ms (100 us resolution) and count.
    void setRetry(uint16_t timeoutMs, uint8_t count);

    /// PHY link, refreshed by poll() every linkPollMs.
    bool linkUp(void) const { return link; }

    /// Call from the main loop. When INTn is low, reads SIR and the Sn_IR of
    /// the signalled sockets, clears them on the chip and keeps the bits for
    /// takeEvents(). Also polls without INTn every eventPollMs, in case an
    /// edge was missed, and checks the link every linkPollMs.
    void poll(void);

    // ---- for the protocol objects ---------------------------------------------

    /// Reserves a closed socket and enables its interrupt. noSocket if all are used.
    uint8_t allocateSocket(void);

    /// Closes the socket (CLOSE) and makes it available again.
    void releaseSocket(uint8_t s);

    /// Returns and clears the Sn_IR bits collected for socket s since the last call.
    uint8_t takeEvents(uint8_t s);

    const W5500 & device(void) const { return chip; }

    /// Millisecond time base of the stack (from the Hal).
    uint32_t millis(void) const { return hal.millis(); }

private:
    static constexpr uint32_t linkPollMs = 500;
    static constexpr uint32_t eventPollMs = 100;

    void fetchEvents(void);

    const Hal & hal;                // RSTn, INTn, time
    const W5500 & chip;

    IpConfig config{};
    bool link = false;
    uint8_t usedSockets = 0;        // bit n: socket n allocated
    uint8_t events[W5500::socketCount] = {};
    uint32_t lastLinkPoll = 0;
    uint32_t lastEventPoll = 0;
};

} // namespace Net

#endif /* NET_INTERFACE_HPP_ */

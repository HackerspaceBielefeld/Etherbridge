/**
* @file     Dhcp.hpp
* @brief    DHCP client (RFC 2131) as a non-blocking state machine on its own
*           UDP socket (port 68). Applies the lease to the Interface, renews
*           at T1, rebinds at T2 and starts over when the lease expires.
*
*           The application decides what happens without a lease: failed()
*           becomes true after the start-up timeout, the client keeps trying
*           in the background (e.g. static fallback IP meanwhile).
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef NET_DHCP_HPP_
#define NET_DHCP_HPP_

#include <cstdint>
#include "Net/Interface.hpp"
#include "Net/UdpSocket.hpp"

namespace Net
{

class Dhcp
{
public:
    enum class State : uint8_t
    {
        Stopped,
        Selecting,      // DISCOVER sent, waiting for OFFER
        Requesting,     // REQUEST sent, waiting for ACK
        Bound,
        Renewing,       // T1 passed, unicast REQUEST to the server
        Rebinding,      // T2 passed, broadcast REQUEST
    };

    constexpr explicit Dhcp(Interface & net) : net(net), udp(net) {}

    /// Starts acquiring a lease. failed() becomes true if there is none
    /// after timeoutMs, the client keeps trying.
    void start(const MacAddress & mac, uint32_t timeoutMs);
    void stop(void);

    /// Call from the main loop.
    void poll(void);

    State state(void) const { return current; }
    bool bound(void) const { return current == State::Bound || current == State::Renewing || current == State::Rebinding; }
    bool failed(void) const { return timedOut; }

    /// Configuration of the current lease (valid while bound()).
    const IpConfig & lease(void) const { return leased; }

private:
    static constexpr uint32_t firstRetryMs = 4000;     // RFC 2131 4.1: 4 s, doubled up to 64 s
    static constexpr uint32_t maxRetryMs = 64000;
    static constexpr uint32_t minRenewRetryMs = 60000; // RFC 2131 4.4.5
    static constexpr uint8_t maxRequests = 3;          // REQUEST attempts before starting over

    void restart(void);
    void enter(State s);
    bool send(uint8_t messageType);
    void handle(const UdpSocket::Datagram & dg);
    void applyLease(const IpConfig & cfg, uint32_t leaseS, uint32_t t1S, uint32_t t2S);

    Interface & net;
    UdpSocket udp;

    State current = State::Stopped;
    bool timedOut = false;
    MacAddress mac{};
    IpConfig leased{};
    Ip4 server{};
    Ip4 offered{};
    bool leaseApplied = false;      // the Interface uses our lease (cleared again when it is lost)
    uint8_t attempts = 0;
    uint32_t xid = 0;
    uint32_t startTime = 0;         // for the start-up timeout
    uint32_t timeoutMs = 0;
    uint32_t stateTime = 0;         // last transmission
    uint32_t retryMs = 0;           // wait after the last transmission, 0 = send now
    uint32_t leaseStart = 0;
    uint32_t t1Ms = 0;
    uint32_t t2Ms = 0;
    uint32_t leaseMs = 0;
};

} // namespace Net

#endif /* NET_DHCP_HPP_ */

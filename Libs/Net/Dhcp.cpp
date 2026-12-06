/**
* @file     Dhcp.cpp
* @brief    DHCP client (RFC 2131 / RFC 2132), see Dhcp.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/

#include "Net/Dhcp.hpp"

#include <cstring>

namespace Net
{

namespace
{
constexpr uint16_t serverPort = 67;
constexpr uint16_t clientPort = 68;

// RFC 2131 2: fixed part of a message, then the magic cookie and options
constexpr uint16_t fixedSize = 236;
constexpr uint16_t chaddrOffset = 28;
constexpr uint16_t sfileSize = 64 + 128;       // sname + file
constexpr uint8_t magicCookie[4] = { 99, 130, 83, 99 };
constexpr uint16_t maxOptions = 312;           // RFC 2131 2: a client must accept 312 octets
constexpr uint16_t minMessageSize = 300;       // RFC 1542 2.1: BOOTP messages are at least 300 octets

constexpr uint8_t bootRequest = 1;
constexpr uint8_t bootReply = 2;

// RFC 2132 9.6: message types
constexpr uint8_t dhcpDiscover = 1;
constexpr uint8_t dhcpOffer = 2;
constexpr uint8_t dhcpRequest = 3;
constexpr uint8_t dhcpAck = 5;
constexpr uint8_t dhcpNak = 6;

// RFC 2132: option codes
constexpr uint8_t optPad = 0;
constexpr uint8_t optSubnet = 1;
constexpr uint8_t optRouter = 3;
constexpr uint8_t optDns = 6;
constexpr uint8_t optRequestedIp = 50;
constexpr uint8_t optLeaseTime = 51;
constexpr uint8_t optMessageType = 53;
constexpr uint8_t optServerId = 54;
constexpr uint8_t optParamList = 55;
constexpr uint8_t optRenewalTime = 58;
constexpr uint8_t optRebindingTime = 59;
constexpr uint8_t optClientId = 61;
constexpr uint8_t optEnd = 255;

constexpr uint8_t zeros[64] = {};

uint32_t be32(const uint8_t * p)
{
    return (static_cast<uint32_t>(p[0]) << 24) | (static_cast<uint32_t>(p[1]) << 16)
         | (static_cast<uint32_t>(p[2]) << 8) | p[3];
}

Ip4 ip4(const uint8_t * p)
{
    return Ip4(p[0], p[1], p[2], p[3]);
}

/// Seconds to milliseconds, limited so that "now - start >= t" stays valid
/// with a wrapping 32-bit counter (about 24.8 days).
uint32_t secondsToMs(uint32_t s)
{
    constexpr uint32_t maxS = 0x7FFFFFFFu / 1000u;
    return (s > maxS) ? maxS * 1000u : s * 1000u;
}
} // namespace

void Dhcp::start(const MacAddress & address, uint32_t timeout)
{
    mac = address;
    timeoutMs = timeout;
    startTime = net.millis();
    timedOut = false;
    restart();
}

void Dhcp::stop(void)
{
    udp.close();
    current = State::Stopped;
}

void Dhcp::restart(void)
{
    if(leaseApplied)
    {
        net.setIpConfig(IpConfig{});      // the lease is gone, do not keep using its address
        leaseApplied = false;
    }
    leased = {};
    server = {};
    offered = {};

    // New transaction id per exchange: MAC tail mixed with the time.
    xid = ((static_cast<uint32_t>(mac[2]) << 24) | (mac[3] << 16) | (mac[4] << 8) | mac[5])
        ^ (net.millis() * 2654435761u);

    if(!udp.isOpen())
    {
        udp.open(clientPort);             // retried in poll() if no socket is free
    }
    enter(State::Selecting);
}

void Dhcp::enter(State s)
{
    current = s;
    attempts = 0;
    retryMs = 0;                          // transmit at the next poll()
}

void Dhcp::poll(void)
{
    if(current == State::Stopped)
    {
        return;
    }
    const uint32_t now = net.millis();

    if(current != State::Bound && !udp.isOpen() && !udp.open(clientPort))
    {
        return;                           // no free socket at the moment
    }

    UdpSocket::Datagram dg;
    for(uint8_t k = 0; k < 4 && udp.isOpen() && udp.receive(dg); k++)
    {
        handle(dg);
    }

    if(!bound() && !timedOut && now - startTime >= timeoutMs)
    {
        timedOut = true;
    }

    const uint32_t elapsed = now - leaseStart;
    switch(current)
    {
        case State::Selecting:
            if(now - stateTime >= retryMs && send(dhcpDiscover))
            {
                stateTime = now;
                retryMs = (retryMs == 0) ? firstRetryMs : (retryMs * 2 > maxRetryMs ? maxRetryMs : retryMs * 2);
            }
            break;

        case State::Requesting:
            if(now - stateTime >= retryMs)
            {
                if(attempts >= maxRequests)
                {
                    restart();
                }
                else if(send(dhcpRequest))
                {
                    attempts++;
                    stateTime = now;
                    retryMs = firstRetryMs;
                }
            }
            break;

        case State::Bound:
            if(elapsed >= t1Ms)
            {
                udp.open(clientPort);
                enter(State::Renewing);
            }
            break;

        case State::Renewing:
            if(elapsed >= t2Ms)
            {
                enter(State::Rebinding);
            }
            else if(now - stateTime >= retryMs && send(dhcpRequest))
            {
                stateTime = now;
                const uint32_t half = (t2Ms - elapsed) / 2;
                retryMs = half > minRenewRetryMs ? half : minRenewRetryMs;
            }
            break;

        case State::Rebinding:
            if(elapsed >= leaseMs)
            {
                restart();
            }
            else if(now - stateTime >= retryMs && send(dhcpRequest))
            {
                stateTime = now;
                const uint32_t half = (leaseMs - elapsed) / 2;
                retryMs = half > minRenewRetryMs ? half : minRenewRetryMs;
            }
            break;

        case State::Stopped:
            break;
    }
}

bool Dhcp::send(uint8_t messageType)
{
    // RFC 2131 4.3.2 / 4.4.5: RENEWING is unicast to the server, everything
    // else is broadcast. With a lease (RENEWING, REBINDING) ciaddr is set and
    // the server id / requested IP options are omitted.
    const bool renewing = (current == State::Renewing);
    const bool haveLease = renewing || current == State::Rebinding;

    if(!udp.beginPacket(renewing ? server : Ip4::broadcast(), serverPort))
    {
        return false;
    }

    const Ip4 ciaddr = haveLease ? leased.ip : Ip4{};
    const uint8_t header[chaddrOffset] = {
        bootRequest, 1 /* Ethernet */, 6 /* MAC length */, 0 /* hops */,
        static_cast<uint8_t>(xid >> 24), static_cast<uint8_t>(xid >> 16), static_cast<uint8_t>(xid >> 8), static_cast<uint8_t>(xid),
        0, 0,                                         // secs
        static_cast<uint8_t>(renewing ? 0x00 : 0x80), 0x00,   // flags: ask for broadcast replies
        ciaddr.octets[0], ciaddr.octets[1], ciaddr.octets[2], ciaddr.octets[3],
        0, 0, 0, 0,                                   // yiaddr
        0, 0, 0, 0,                                   // siaddr
        0, 0, 0, 0,                                   // giaddr
    };
    udp.write(header, sizeof(header));
    udp.write(mac.data(), mac.size());
    udp.write(zeros, 16 - mac.size());               // rest of chaddr
    for(uint16_t left = sfileSize; left > 0; )
    {
        const uint16_t n = left < sizeof(zeros) ? left : sizeof(zeros);
        udp.write(zeros, n);
        left -= n;
    }

    uint8_t opt[48];
    uint8_t n = 0;
    std::memcpy(&opt[n], magicCookie, sizeof(magicCookie));
    n += sizeof(magicCookie);
    opt[n++] = optMessageType;
    opt[n++] = 1;
    opt[n++] = messageType;
    opt[n++] = optClientId;                          // RFC 2132 9.14: type 1 (Ethernet) + MAC
    opt[n++] = 7;
    opt[n++] = 1;
    std::memcpy(&opt[n], mac.data(), mac.size());
    n += mac.size();
    if(messageType == dhcpRequest && current == State::Requesting)
    {
        opt[n++] = optRequestedIp;
        opt[n++] = 4;
        std::memcpy(&opt[n], offered.octets.data(), 4);
        n += 4;
        opt[n++] = optServerId;
        opt[n++] = 4;
        std::memcpy(&opt[n], server.octets.data(), 4);
        n += 4;
    }
    opt[n++] = optParamList;
    opt[n++] = 6;
    opt[n++] = optSubnet;
    opt[n++] = optRouter;
    opt[n++] = optDns;
    opt[n++] = optLeaseTime;
    opt[n++] = optRenewalTime;
    opt[n++] = optRebindingTime;
    opt[n++] = optEnd;
    udp.write(opt, n);
    if(fixedSize + n < minMessageSize)
    {
        udp.write(zeros, minMessageSize - fixedSize - n);   // pad options (0 = pad)
    }

    return udp.endPacket();
}

void Dhcp::handle(const UdpSocket::Datagram & dg)
{
    if(dg.remotePort != serverPort || dg.length < fixedSize + sizeof(magicCookie))
    {
        return;
    }

    uint8_t head[chaddrOffset + 16];
    udp.read(head, sizeof(head));
    if(head[0] != bootReply || be32(&head[4]) != xid || std::memcmp(&head[chaddrOffset], mac.data(), mac.size()) != 0)
    {
        return;                                       // not for us (receive() drops the rest)
    }
    const Ip4 yiaddr = ip4(&head[16]);

    udp.read(nullptr, sfileSize);
    uint8_t cookie[sizeof(magicCookie)];
    udp.read(cookie, sizeof(cookie));
    if(std::memcmp(cookie, magicCookie, sizeof(cookie)) != 0)
    {
        return;
    }

    uint8_t opt[maxOptions];
    const uint16_t len = udp.read(opt, sizeof(opt));

    uint8_t type = 0;
    IpConfig cfg{};
    cfg.ip = yiaddr;
    Ip4 serverId = dg.remoteIp;
    uint32_t leaseS = 0, t1S = 0, t2S = 0;

    for(uint16_t i = 0; i < len; )
    {
        const uint8_t code = opt[i++];
        if(code == optPad)
        {
            continue;
        }
        if(code == optEnd || i >= len)
        {
            break;
        }
        const uint8_t olen = opt[i++];
        if(i + olen > len)
        {
            break;
        }
        const uint8_t * v = &opt[i];
        switch(code)
        {
            case optMessageType:   if(olen >= 1) type = v[0];         break;
            case optSubnet:        if(olen >= 4) cfg.subnet = ip4(v);  break;
            case optRouter:        if(olen >= 4) cfg.gateway = ip4(v); break;  // first router
            case optDns:           if(olen >= 4) cfg.dns = ip4(v);     break;  // first server
            case optServerId:      if(olen >= 4) serverId = ip4(v);   break;
            case optLeaseTime:     if(olen >= 4) leaseS = be32(v);     break;
            case optRenewalTime:   if(olen >= 4) t1S = be32(v);        break;
            case optRebindingTime: if(olen >= 4) t2S = be32(v);        break;
            default:                                                   break;
        }
        i += olen;
    }

    switch(current)
    {
        case State::Selecting:
            if(type == dhcpOffer && !yiaddr.isZero())
            {
                offered = yiaddr;
                server = serverId;
                enter(State::Requesting);
            }
            break;

        case State::Requesting:
        case State::Renewing:
        case State::Rebinding:
            if(type == dhcpAck)
            {
                applyLease(cfg, leaseS, t1S, t2S);
                if(current != State::Renewing)
                {
                    server = serverId;
                }
            }
            else if(type == dhcpNak)
            {
                restart();
            }
            break;

        default:
            break;
    }
}

void Dhcp::applyLease(const IpConfig & cfg, uint32_t leaseS, uint32_t t1S, uint32_t t2S)
{
    if(leaseS == 0)
    {
        leaseS = 86400;                               // not sent: assume one day
    }
    leaseMs = secondsToMs(leaseS);
    // RFC 2131 4.4.5: defaults T1 = 0.5 * lease, T2 = 0.875 * lease
    t1Ms = (t1S != 0) ? secondsToMs(t1S) : leaseMs / 2;
    t2Ms = (t2S != 0) ? secondsToMs(t2S) : leaseMs / 8 * 7;
    if(t2Ms > leaseMs)
    {
        t2Ms = leaseMs;
    }
    if(t1Ms > t2Ms)
    {
        t1Ms = t2Ms;
    }

    leased = cfg;
    net.setIpConfig(leased);
    leaseApplied = true;
    leaseStart = net.millis();
    timedOut = false;
    current = State::Bound;
    udp.close();                                      // reopened at T1, the socket is free meanwhile
}

} // namespace Net

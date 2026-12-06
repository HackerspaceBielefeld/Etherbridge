/**
* @file     CanGateway.cpp
* @brief    CAN <-> Ethernet in the cannelloni format, see CanGateway.hpp.
*
* @author   Fki
* @date     07.12.2026
*
* @version  1.0 - Initial version.
*/

#include "CanGateway.hpp"

#include <cstring>
#include "Board.hpp"
#include "CanFilterStore.hpp"
#include "MsTick.hpp"
#include "main.h"
#include "Net/UdpSocket.hpp"

namespace CanGateway
{

namespace
{
constexpr uint8_t version = 2;              // cannelloni frame version
constexpr uint8_t opData = 0;
constexpr uint16_t headerSize = 5;
constexpr uint16_t frameHeaderSize = 5;     // identifier + length
constexpr uint8_t fdFlag = 0x80;            // in the length byte: CAN FD frame, a flags byte follows
constexpr uint16_t maxPayload = 1472;       // Ethernet MTU 1500 - IPv4 header - UDP header
constexpr uint16_t maxFrameSize = frameHeaderSize + 8;

constinit Net::UdpSocket udp(net);
Can::FilterSet currentFilters = CanFilterStore::defaults;
Stats counters = {};
bool active = false;

// CAN -> UDP datagram being collected
uint8_t txBuffer[maxPayload];
uint16_t txLength = headerSize;
uint16_t txFrames = 0;
uint32_t txFirstAt = 0;                     // MsTick time of the oldest frame in it
uint8_t sequence = 0;

uint8_t rxBuffer[maxPayload];

Net::Ip4 peer(void)
{
    const uint8_t * a = data.config.canRemoteIp;
    return Net::Ip4(a[0], a[1], a[2], a[3]);
}

uint32_t get32(const uint8_t * p)
{
    return (static_cast<uint32_t>(p[0]) << 24) | (static_cast<uint32_t>(p[1]) << 16)
         | (static_cast<uint32_t>(p[2]) << 8) | p[3];
}

void put32(uint8_t * p, uint32_t v)
{
    p[0] = static_cast<uint8_t>(v >> 24);
    p[1] = static_cast<uint8_t>(v >> 16);
    p[2] = static_cast<uint8_t>(v >> 8);
    p[3] = static_cast<uint8_t>(v);
}

/// Sends the collected frames. false if the socket is still busy with the
/// previous datagram (the frames stay).
bool flush(void)
{
    if(txFrames == 0)
    {
        return true;
    }
    if(!udp.beginPacket(peer(), data.config.canRemotePort))
    {
        return false;
    }
    txBuffer[0] = version;
    txBuffer[1] = opData;
    txBuffer[2] = sequence++;
    txBuffer[3] = static_cast<uint8_t>(txFrames >> 8);
    txBuffer[4] = static_cast<uint8_t>(txFrames);
    udp.write(txBuffer, txLength);
    if(udp.endPacket())
    {
        counters.datagramsOut++;
    }
    txLength = headerSize;
    txFrames = 0;
    return true;
}

void append(const Can::Frame & f)
{
    if(txLength + maxFrameSize > maxPayload && !flush())
    {
        counters.sendLost += txFrames;      // socket busy and no room: oldest datagram dropped
        txLength = headerSize;
        txFrames = 0;
    }
    if(txFrames == 0)
    {
        txFirstAt = MsTick::millis();
    }
    uint8_t * p = &txBuffer[txLength];
    put32(p, f.id);
    p[4] = f.len;
    txLength += frameHeaderSize;
    if((f.id & Can::rtrFlag) == 0)
    {
        std::memcpy(&txBuffer[txLength], f.data, f.len);
        txLength += f.len;
    }
    txFrames++;
}

/// Datagram from the peer -> CAN.
void parse(const uint8_t * buf, uint16_t length)
{
    if(length < headerSize || buf[0] != version || buf[1] != opData)
    {
        counters.invalid++;
        return;
    }
    const uint16_t count = static_cast<uint16_t>((buf[3] << 8) | buf[4]);
    uint16_t pos = headerSize;
    for(uint16_t i = 0; i < count; i++)
    {
        if(pos + frameHeaderSize > length)
        {
            counters.invalid++;             // frames before this one have been sent (as cannelloni does)
            return;
        }
        const uint32_t id = get32(&buf[pos]);
        const uint8_t lenByte = buf[pos + 4];
        pos += frameHeaderSize;
        const bool fd = (lenByte & fdFlag) != 0;
        const uint8_t len = lenByte & static_cast<uint8_t>(~fdFlag);
        if(fd)
        {
            pos++;                          // flags byte
        }
        const uint16_t dataLength = (id & Can::rtrFlag) ? 0 : len;
        if(len > 64 || pos + dataLength > length)
        {
            counters.invalid++;
            return;
        }
        if(fd || (id & Can::errFlag) || len > 8)
        {
            counters.unsupported++;
        }
        else
        {
            Can::Frame f;
            f.id = id & (Can::effFlag | Can::rtrFlag | ((id & Can::effFlag) ? Can::extMask : Can::stdMask));
            f.len = len;
            std::memset(f.data, 0, sizeof(f.data));
            std::memcpy(f.data, &buf[pos], dataLength);
            Can::send(f);                   // full ring buffer: counted by Can
        }
        pos += dataLength;
    }
    counters.datagramsIn++;
}
} // namespace

void start(void)
{
    CanFilterStore::load(currentFilters);
    const config_t & c = data.config;
    active = c.canEnable && !peer().isZero() && Can::start(c.canBitrate, c.canListenOnly, currentFilters);
    if(active)
    {
        udp.open(c.canLocalPort);
    }
}

void poll(void)
{
    if(!active)
    {
        return;
    }
    if(!udp.isOpen())
    {
        udp.open(data.config.canLocalPort);     // no free socket at start-up
        return;
    }

    // UDP -> CAN: one datagram per pass
    Net::UdpSocket::Datagram dg;
    if(udp.receive(dg))
    {
        if(!(dg.remoteIp == peer()))
        {
            counters.foreign++;
        }
        else if(dg.length > sizeof(rxBuffer))
        {
            counters.invalid++;
        }
        else
        {
            const uint16_t n = udp.read(rxBuffer, dg.length);
            parse(rxBuffer, n);
        }
        udp.discard();
    }

    // CAN -> UDP
    Can::Frame f;
    while(Can::receive(f))
    {
        append(f);
    }
    if(txFrames > 0 && MsTick::millis() - txFirstAt >= data.config.canFlushTime)
    {
        flush();                            // busy: next pass
    }
}

const Can::FilterSet & filters(void)
{
    return currentFilters;
}

bool setFilters(const Can::FilterSet & f)
{
    if(!Can::valid(f) || !CanFilterStore::save(f))
    {
        return false;
    }
    currentFilters = f;
    return Can::setFilters(f);
}

bool enabled(void)
{
    return active;
}

const Stats & stats(void)
{
    return counters;
}

void resetStats(void)
{
    counters = Stats{};
    Can::resetStats();
}

} // namespace CanGateway

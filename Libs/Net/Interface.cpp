/**
* @file     Interface.cpp
* @brief    Network interface, see Interface.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/

#include "Net/Interface.hpp"

namespace Net
{

namespace
{
constexpr uint8_t bit(uint8_t s)
{
    return static_cast<uint8_t>(1u << s);
}
}

bool Interface::begin(const MacAddress & mac)
{
    // W5500 datasheet 5.5.1: RSTn low for at least 500 us, then up to 1 ms
    // until the internal PLL is locked. The millisecond counter has a
    // granularity of 1 ms, so wait for more than 2 ms each.
    auto waitMs = [this](uint32_t ms)
    {
        const uint32_t start = hal.millis();
        while(hal.millis() - start <= ms)
        {
        }
    };

    hal.setReset(true);
    waitMs(2);
    hal.setReset(false);
    waitMs(2);

    if(!chip.detect())
    {
        return false;
    }

    chip.setMac(mac);
    chip.setSocketInterruptMask(0);
    usedSockets = 0;
    for(uint8_t & e : events)
    {
        e = 0;
    }
    config = {};
    link = chip.linkUp();
    lastLinkPoll = lastEventPoll = hal.millis();
    return true;
}

void Interface::setIpConfig(const IpConfig & cfg)
{
    config = cfg;
    chip.setIpConfig(cfg);
}

void Interface::setRetry(uint16_t timeoutMs, uint8_t count)
{
    const uint32_t units = static_cast<uint32_t>(timeoutMs) * 10;   // RTR counts 100 us
    chip.setRetry(units > 0xFFFF ? 0xFFFF : static_cast<uint16_t>(units), count);
}

void Interface::poll(void)
{
    const uint32_t now = hal.millis();

    if(hal.interruptActive() || now - lastEventPoll >= eventPollMs)
    {
        fetchEvents();
        lastEventPoll = now;
    }
    if(now - lastLinkPoll >= linkPollMs)
    {
        link = chip.linkUp();
        lastLinkPoll = now;
    }
}

void Interface::fetchEvents(void)
{
    // SIR has a bit for every socket with Sn_IR != 0. Clearing Sn_IR clears
    // the SIR bit and releases INTn (datasheet 4.1 SIR).
    const uint8_t pending = chip.socketInterrupts() & usedSockets;
    if(pending == 0)
    {
        return;
    }
    for(uint8_t s = 0; s < W5500::socketCount; s++)
    {
        if(pending & bit(s))
        {
            const uint8_t ir = chip.interrupts(s);
            if(ir != 0)
            {
                chip.clearInterrupts(s, ir);
                events[s] |= ir;
            }
        }
    }
}

uint8_t Interface::allocateSocket(void)
{
    for(uint8_t s = 0; s < W5500::socketCount; s++)
    {
        if((usedSockets & bit(s)) == 0)
        {
            if(chip.status(s) != W5500::Status::Closed)
            {
                chip.command(s, W5500::Command::Close);
            }
            chip.clearInterrupts(s, W5500::SocketIrq::All);
            events[s] = 0;
            usedSockets |= bit(s);
            chip.setSocketInterruptMask(usedSockets);
            return s;
        }
    }
    return noSocket;
}

void Interface::releaseSocket(uint8_t s)
{
    if(s >= W5500::socketCount || (usedSockets & bit(s)) == 0)
    {
        return;
    }
    chip.command(s, W5500::Command::Close);
    chip.clearInterrupts(s, W5500::SocketIrq::All);
    events[s] = 0;
    usedSockets &= static_cast<uint8_t>(~bit(s));
    chip.setSocketInterruptMask(usedSockets);
}

uint8_t Interface::takeEvents(uint8_t s)
{
    if(s >= W5500::socketCount)
    {
        return 0;
    }
    const uint8_t e = events[s];
    events[s] = 0;
    return e;
}

} // namespace Net

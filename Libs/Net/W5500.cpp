/**
* @file     W5500.cpp
* @brief    Chip layer for the WIZnet W5500, see W5500.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/

#include "Net/W5500.hpp"

#include <cstring>

namespace Net
{

namespace
{
// Common register offsets (datasheet 3.1, 4.1)
namespace Common
{
constexpr uint16_t GAR      = 0x0001;
constexpr uint16_t SUBR     = 0x0005;
constexpr uint16_t SHAR     = 0x0009;
constexpr uint16_t SIPR     = 0x000F;
constexpr uint16_t SIR      = 0x0017;
constexpr uint16_t SIMR     = 0x0018;
constexpr uint16_t RTR      = 0x0019;
constexpr uint16_t RCR      = 0x001B;
constexpr uint16_t PHYCFGR  = 0x002E;
constexpr uint16_t VERSIONR = 0x0039;

constexpr uint8_t PHYCFGR_LNK = 0x01;
}

// Socket register offsets (datasheet 3.2, 4.2)
namespace Sn
{
constexpr uint16_t MR      = 0x0000;
constexpr uint16_t CR      = 0x0001;
constexpr uint16_t IR      = 0x0002;
constexpr uint16_t SR      = 0x0003;
constexpr uint16_t PORT    = 0x0004;
constexpr uint16_t DIPR    = 0x000C;
constexpr uint16_t DPORT   = 0x0010;
constexpr uint16_t TX_FSR  = 0x0020;
constexpr uint16_t TX_WR   = 0x0024;
constexpr uint16_t RX_RSR  = 0x0026;
constexpr uint16_t RX_RD   = 0x0028;
constexpr uint16_t KPALVTR = 0x002F;
}

// Sn_CR is cleared within a few internal clocks; one register read over SPI
// takes about 1 us, so this allows far more than the chip ever needs.
constexpr uint32_t commandPollLimit = 1000;

// Header plus data up to this size go out in one SPI transfer (polled).
constexpr uint16_t maxCombinedData = 8;

constexpr uint8_t controlByte(uint8_t block, bool write)
{
    return static_cast<uint8_t>((block << 3) | (write ? 0x04 : 0x00));   // OM = 00: variable length
}
} // namespace

// ---- SPI frame (datasheet 2.2, 2.3) ----------------------------------------

void W5500::read(uint8_t block, uint16_t offset, uint8_t * buf, uint16_t len) const
{
    const uint8_t header[3] = { static_cast<uint8_t>(offset >> 8), static_cast<uint8_t>(offset), controlByte(block, false) };

    hal.spiBegin();
    hal.spiTransfer(header, nullptr, sizeof(header));
    hal.spiTransfer(nullptr, buf, len);
    hal.spiEnd();
}

void W5500::write(uint8_t block, uint16_t offset, const uint8_t * data, uint16_t len) const
{
    uint8_t frame[3 + maxCombinedData] = { static_cast<uint8_t>(offset >> 8), static_cast<uint8_t>(offset), controlByte(block, true) };

    hal.spiBegin();
    if(len <= maxCombinedData)
    {
        std::memcpy(&frame[3], data, len);
        hal.spiTransfer(frame, nullptr, 3 + len);
    }
    else
    {
        hal.spiTransfer(frame, nullptr, 3);
        hal.spiTransfer(data, nullptr, len);
    }
    hal.spiEnd();
}

uint8_t W5500::read8(uint8_t block, uint16_t offset) const
{
    uint8_t v;
    read(block, offset, &v, 1);
    return v;
}

void W5500::write8(uint8_t block, uint16_t offset, uint8_t value) const
{
    write(block, offset, &value, 1);
}

uint16_t W5500::read16(uint8_t block, uint16_t offset) const
{
    uint8_t v[2];
    read(block, offset, v, 2);
    return static_cast<uint16_t>((v[0] << 8) | v[1]);     // registers are big endian
}

void W5500::write16(uint8_t block, uint16_t offset, uint16_t value) const
{
    const uint8_t v[2] = { static_cast<uint8_t>(value >> 8), static_cast<uint8_t>(value) };
    write(block, offset, v, 2);
}

uint16_t W5500::read16Stable(uint8_t block, uint16_t offset) const
{
    uint16_t prev = read16(block, offset);
    for(;;)
    {
        const uint16_t v = read16(block, offset);
        if(v == prev)
        {
            return v;
        }
        prev = v;
    }
}

// ---- common registers --------------------------------------------------------

bool W5500::detect(void) const
{
    return read8(commonBlock, Common::VERSIONR) == versionId;
}

void W5500::setMac(const MacAddress & mac) const
{
    write(commonBlock, Common::SHAR, mac.data(), mac.size());
}

void W5500::setIpConfig(const IpConfig & cfg) const
{
    write(commonBlock, Common::GAR, cfg.gateway.octets.data(), 4);
    write(commonBlock, Common::SUBR, cfg.subnet.octets.data(), 4);
    write(commonBlock, Common::SIPR, cfg.ip.octets.data(), 4);
}

Ip4 W5500::ip(void) const
{
    Ip4 a;
    read(commonBlock, Common::SIPR, a.octets.data(), 4);
    return a;
}

void W5500::setRetry(uint16_t timeout100us, uint8_t count) const
{
    write16(commonBlock, Common::RTR, timeout100us);
    write8(commonBlock, Common::RCR, count);
}

bool W5500::linkUp(void) const
{
    return read8(commonBlock, Common::PHYCFGR) & Common::PHYCFGR_LNK;
}

uint8_t W5500::socketInterrupts(void) const
{
    return read8(commonBlock, Common::SIR);
}

void W5500::setSocketInterruptMask(uint8_t mask) const
{
    write8(commonBlock, Common::SIMR, mask);
}

// ---- socket registers ----------------------------------------------------------

void W5500::setMode(uint8_t s, Protocol protocol, uint8_t flags) const
{
    write8(socketBlock(s), Sn::MR, static_cast<uint8_t>(protocol) | flags);
}

bool W5500::openSocket(uint8_t s, Protocol protocol, uint8_t flags, uint16_t localPort) const
{
    setMode(s, protocol, flags);
    setLocalPort(s, localPort);
    if(!command(s, Command::Open))
    {
        return false;
    }
    const Status opened = (protocol == Protocol::Tcp) ? Status::Init
                        : (protocol == Protocol::Udp) ? Status::Udp
                        : Status::MacRaw;
    for(uint32_t i = 0; i < commandPollLimit; i++)
    {
        if(status(s) == opened)
        {
            return true;
        }
    }
    return false;
}

bool W5500::command(uint8_t s, Command cmd) const
{
    write8(socketBlock(s), Sn::CR, static_cast<uint8_t>(cmd));
    for(uint32_t i = 0; i < commandPollLimit; i++)
    {
        if(read8(socketBlock(s), Sn::CR) == 0)
        {
            return true;
        }
    }
    return false;
}

W5500::Status W5500::status(uint8_t s) const
{
    return static_cast<Status>(read8(socketBlock(s), Sn::SR));
}

uint8_t W5500::interrupts(uint8_t s) const
{
    return read8(socketBlock(s), Sn::IR);
}

void W5500::clearInterrupts(uint8_t s, uint8_t mask) const
{
    write8(socketBlock(s), Sn::IR, mask);
}

void W5500::setLocalPort(uint8_t s, uint16_t port) const
{
    write16(socketBlock(s), Sn::PORT, port);
}

uint16_t W5500::localPort(uint8_t s) const
{
    return read16(socketBlock(s), Sn::PORT);
}

void W5500::setDestination(uint8_t s, const Ip4 & ip, uint16_t port) const
{
    // DIPR (4) and DPORT (2) are adjacent: one transfer
    static_assert(Sn::DPORT == Sn::DIPR + 4);
    const uint8_t v[6] = { ip.octets[0], ip.octets[1], ip.octets[2], ip.octets[3],
                           static_cast<uint8_t>(port >> 8), static_cast<uint8_t>(port) };
    write(socketBlock(s), Sn::DIPR, v, sizeof(v));
}

Ip4 W5500::destinationIp(uint8_t s) const
{
    Ip4 a;
    read(socketBlock(s), Sn::DIPR, a.octets.data(), 4);
    return a;
}

uint16_t W5500::destinationPort(uint8_t s) const
{
    return read16(socketBlock(s), Sn::DPORT);
}

void W5500::setKeepAlive(uint8_t s, uint8_t units5s) const
{
    write8(socketBlock(s), Sn::KPALVTR, units5s);
}

uint16_t W5500::txFree(uint8_t s) const
{
    return read16Stable(socketBlock(s), Sn::TX_FSR);
}

uint16_t W5500::rxReceived(uint8_t s) const
{
    return read16Stable(socketBlock(s), Sn::RX_RSR);
}

uint16_t W5500::txWritePointer(uint8_t s) const
{
    return read16(socketBlock(s), Sn::TX_WR);
}

void W5500::setTxWritePointer(uint8_t s, uint16_t wr) const
{
    write16(socketBlock(s), Sn::TX_WR, wr);
}

uint16_t W5500::rxReadPointer(uint8_t s) const
{
    return read16(socketBlock(s), Sn::RX_RD);
}

void W5500::setRxReadPointer(uint8_t s, uint16_t rd) const
{
    write16(socketBlock(s), Sn::RX_RD, rd);
}

void W5500::writeTxAt(uint8_t s, uint16_t ptr, const uint8_t * data, uint16_t len) const
{
    if(len > 0)
    {
        write(txBlock(s), ptr, data, len);   // the offset wraps inside the socket buffer (3.3)
    }
}

void W5500::readRxAt(uint8_t s, uint16_t ptr, uint8_t * buf, uint16_t len) const
{
    if(len > 0)
    {
        read(rxBlock(s), ptr, buf, len);
    }
}

void W5500::writeTx(uint8_t s, const uint8_t * data, uint16_t len) const
{
    const uint16_t wr = txWritePointer(s);
    writeTxAt(s, wr, data, len);
    setTxWritePointer(s, static_cast<uint16_t>(wr + len));
}

void W5500::readRx(uint8_t s, uint8_t * buf, uint16_t len) const
{
    const uint16_t rd = rxReadPointer(s);
    if(buf != nullptr)
    {
        readRxAt(s, rd, buf, len);
    }
    setRxReadPointer(s, static_cast<uint16_t>(rd + len));
}

} // namespace Net

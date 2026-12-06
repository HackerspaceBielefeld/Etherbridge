/**
* @file     W5500.hpp
* @brief    Chip layer for the WIZnet W5500: registers, socket commands and
*           buffer access over SPI. No protocol logic, nothing blocks longer
*           than a register access (commands wait for Sn_CR = 0 with a
*           timeout, completion is reported in Sn_IR/Sn_SR).
*
*           Source: W5500 Datasheet Version 1.0.9 (Datasheets/W5500 datasheet.pdf).
*           Section numbers below refer to it. SPI frame (2.2): 16-bit offset, control byte BSB[4:0] | RWB | OM[1:0],
*           variable data length mode (OM = 00), CS frames the transfer.
*
*           Only the W5500. A W6100 chip layer (HW V2) can be placed next to it,
*           the network layer uses only the functions below.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef NET_W5500_HPP_
#define NET_W5500_HPP_

#include <cstddef>
#include <cstdint>
#include "Net/Address.hpp"
#include "Net/Hal.hpp"

namespace Net
{

class W5500
{
public:
    static constexpr uint8_t socketCount = 8;
    static constexpr uint8_t versionId = 0x04;    // VERSIONR (4.1)

    /// Sn_MR protocol P[3:0] (4.2)
    enum class Protocol : uint8_t
    {
        Closed = 0x00,
        Tcp    = 0x01,
        Udp    = 0x02,
        MacRaw = 0x04,
    };

    /// Sn_MR option bits (4.2), combined with the protocol
    struct ModeFlag
    {
        static constexpr uint8_t Multicast      = 0x80;  // UDP: multicast
        static constexpr uint8_t BroadcastBlock = 0x40;  // UDP/MACRAW: block broadcast
        static constexpr uint8_t NoDelayedAck   = 0x20;  // TCP: ACK each received segment at once
        static constexpr uint8_t UnicastBlock   = 0x10;  // UDP multicast: block unicast
    };

    /// Sn_CR commands (4.2)
    enum class Command : uint8_t
    {
        Open     = 0x01,
        Listen   = 0x02,
        Connect  = 0x04,
        Discon   = 0x08,
        Close    = 0x10,
        Send     = 0x20,
        SendMac  = 0x21,
        SendKeep = 0x22,
        Recv     = 0x40,
    };

    /// Sn_SR values (4.2)
    enum class Status : uint8_t
    {
        Closed      = 0x00,
        Init        = 0x13,
        Listen      = 0x14,
        SynSent     = 0x15,
        SynRecv     = 0x16,
        Established = 0x17,
        FinWait     = 0x18,
        Closing     = 0x1A,
        TimeWait    = 0x1B,
        CloseWait   = 0x1C,
        LastAck     = 0x1D,
        Udp         = 0x22,
        MacRaw      = 0x42,
    };

    /// Sn_IR bits (4.2), cleared by writing 1
    struct SocketIrq
    {
        static constexpr uint8_t SendOk  = 0x10;
        static constexpr uint8_t Timeout = 0x08;
        static constexpr uint8_t Recv    = 0x04;
        static constexpr uint8_t Discon  = 0x02;
        static constexpr uint8_t Con     = 0x01;
        static constexpr uint8_t All     = 0x1F;
    };

    /// UDP mode: every datagram in the RX buffer starts with this header. Not in
    /// the datasheet, layout as in WIZnet's ioLibrary_Driver (Ethernet/socket.c, recvfrom).
    static constexpr uint16_t udpHeaderSize = 8;   // IP (4), port (2), length (2)

    constexpr explicit W5500(const Hal & hal) : hal(hal) {}

    // ---- common registers (4.1) --------------------------------------------

    /// Checks VERSIONR. Call after the hardware reset (RSTn low >= 500 us,
    /// then <= 1 ms until the PLL is locked, 5.5.1).
    bool detect(void) const;

    void setMac(const MacAddress & mac) const;
    void setIpConfig(const IpConfig & cfg) const;     // SIPR, SUBR, GAR (dns is not a chip register)
    Ip4 ip(void) const;

    /// RTR in 100 us units, RCR = number of retransmissions (4.1)
    void setRetry(uint16_t timeout100us, uint8_t count) const;

    /// PHYCFGR.LNK
    bool linkUp(void) const;

    /// SIR: one bit per socket with Sn_IR != 0. INTn is low while (SIR & SIMR) != 0.
    uint8_t socketInterrupts(void) const;
    void setSocketInterruptMask(uint8_t mask) const;

    // ---- socket registers (4.2) ----------------------------------------------

    void setMode(uint8_t s, Protocol protocol, uint8_t flags = 0) const;

    /// Sets mode and local port, issues OPEN and waits (bounded) until Sn_SR
    /// shows the opened state (Init for TCP, Udp for UDP). false on timeout.
    bool openSocket(uint8_t s, Protocol protocol, uint8_t flags, uint16_t localPort) const;

    /// Writes Sn_CR and waits until the chip has accepted the command (Sn_CR = 0).
    /// Returns false if it did not within the timeout (chip not responding).
    /// The command itself completes later, see Sn_IR/Sn_SR (4.2).
    bool command(uint8_t s, Command cmd) const;

    Status status(uint8_t s) const;
    uint8_t interrupts(uint8_t s) const;
    void clearInterrupts(uint8_t s, uint8_t mask) const;

    void setLocalPort(uint8_t s, uint16_t port) const;
    uint16_t localPort(uint8_t s) const;
    void setDestination(uint8_t s, const Ip4 & ip, uint16_t port) const;
    Ip4 destinationIp(uint8_t s) const;
    uint16_t destinationPort(uint8_t s) const;

    /// Sn_KPALVTR in 5 s units, 0 = off (TCP keep-alive, 4.2)
    void setKeepAlive(uint8_t s, uint8_t units5s) const;

    /// Free space in the TX buffer (Sn_TX_FSR) / received bytes (Sn_RX_RSR)
    uint16_t txFree(uint8_t s) const;
    uint16_t rxReceived(uint8_t s) const;

    // Buffer pointers (4.2). Observed on the W5500 (and done the same way in
    // WIZnet's ioLibrary): a value written to Sn_TX_WR / Sn_RX_RD is not read
    // back before the next SEND / RECV, reading returns the pointer of the
    // last command. Several buffer accesses between two commands therefore
    // keep the pointer in software: read it once, access with writeTxAt() /
    // readRxAt(), write it once, then SEND / RECV.

    uint16_t txWritePointer(uint8_t s) const;
    void setTxWritePointer(uint8_t s, uint16_t wr) const;
    uint16_t rxReadPointer(uint8_t s) const;
    void setRxReadPointer(uint8_t s, uint16_t rd) const;

    /// Copies data to the TX buffer at offset ptr (the chip wraps the ring
    /// buffer itself, 3.3). Does not touch Sn_TX_WR.
    void writeTxAt(uint8_t s, uint16_t ptr, const uint8_t * data, uint16_t len) const;

    /// Copies len bytes from the RX buffer at offset ptr. Does not touch Sn_RX_RD.
    void readRxAt(uint8_t s, uint16_t ptr, uint8_t * buf, uint16_t len) const;

    /// One access per command: writes data at Sn_TX_WR and advances it. The
    /// caller checks txFree() before and issues Command::Send afterwards.
    void writeTx(uint8_t s, const uint8_t * data, uint16_t len) const;

    /// One access per command: reads len bytes at Sn_RX_RD and advances it.
    /// buf == nullptr skips the bytes. Issue Command::Recv afterwards.
    void readRx(uint8_t s, uint8_t * buf, uint16_t len) const;

private:
    // Block select bits (2.2.2)
    static constexpr uint8_t commonBlock = 0x00;
    static constexpr uint8_t socketBlock(uint8_t s) { return static_cast<uint8_t>((s << 2) | 0x01); }
    static constexpr uint8_t txBlock(uint8_t s)     { return static_cast<uint8_t>((s << 2) | 0x02); }
    static constexpr uint8_t rxBlock(uint8_t s)     { return static_cast<uint8_t>((s << 2) | 0x03); }

    void read(uint8_t block, uint16_t offset, uint8_t * buf, uint16_t len) const;
    void write(uint8_t block, uint16_t offset, const uint8_t * data, uint16_t len) const;

    uint8_t read8(uint8_t block, uint16_t offset) const;
    void write8(uint8_t block, uint16_t offset, uint8_t value) const;
    uint16_t read16(uint8_t block, uint16_t offset) const;
    void write16(uint8_t block, uint16_t offset, uint16_t value) const;

    /// Sn_TX_FSR and Sn_RX_RSR change while the chip works: read until two
    /// consecutive values match.
    uint16_t read16Stable(uint8_t block, uint16_t offset) const;

    const Hal & hal;
};

} // namespace Net

#endif /* NET_W5500_HPP_ */

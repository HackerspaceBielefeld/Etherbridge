/*
 * Spi.hpp
 *
 * SPI master on HwReg, blocking transfers by polling or GPDMA.
 *
 *   Spi::Bus<Spi, RxDma, TxDma>  one SPI instance (stateless, static functions)
 *   Spi::Channel<Bus>            one device on a bus: chip select + configuration
 *   Spi::Device                  interface of a channel for device drivers
 *
 * A transaction is begin() - transfer() ... - end(). begin() configures the
 * bus for the device and asserts CS, end() deasserts it. Every transfer()
 * returns only when the last frame is on the wire and the SPI is disabled
 * again, so CS can be released right after it.
 */

#ifndef SPI_HPP_
#define SPI_HPP_

#include <cstddef>
#include <cstdint>
#include <type_traits>
#include "stm32h5xx.h"   // __DMB()
#include "HwReg/stm32h533/spi.hpp"
#include "HwReg/stm32h533/gpdma.hpp"
#include "BoardPins.hpp"
#include "FastIo.hpp"

namespace Spi
{

enum class Prescaler : uint8_t
{
    Div2, Div4, Div8, Div16, Div32, Div64, Div128, Div256   // = SPI_CFG1.MBR
};

/// SPI mode: bit 1 = CPOL, bit 0 = CPHA
enum class Mode : uint8_t
{
    Mode0, Mode1, Mode2, Mode3
};

enum class BitOrder : uint8_t
{
    MsbFirst,
    LsbFirst
};

enum class CsPolarity : uint8_t
{
    ActiveLow,
    ActiveHigh
};

struct Config
{
    Prescaler prescaler;
    Mode mode;
    BitOrder bitOrder;
};

/// SCK frequency for a kernel clock and prescaler, for compile-time checks.
constexpr uint32_t sckFrequency(uint32_t kernelFrequency, Prescaler p)
{
    return kernelFrequency >> (static_cast<uint32_t>(p) + 1u);
}

/// Placeholder for "no DMA channel": the bus transfers by polling.
struct NoDma {};

/// GPDMA requests of the SPI instances (RM0481 Table 134). Only instances
/// listed here can use DMA; any other one fails to compile (incomplete type).
template<typename SpiInstance>
struct DmaRequests;

template<>
struct DmaRequests<hw::spi1>
{
    static constexpr uint8_t rx = 6;
    static constexpr uint8_t tx = 7;
};

template<>
struct DmaRequests<hw::spi2>
{
    static constexpr uint8_t rx = 8;
    static constexpr uint8_t tx = 9;
};

template<>
struct DmaRequests<hw::spi3>
{
    static constexpr uint8_t rx = 10;
    static constexpr uint8_t tx = 11;
};

[[noreturn]] inline void fatalError(void)
{
    __builtin_trap();   // GPDMA user setting or transfer error: programming error
}

/**
 * SPI master bus, 8-bit frames, full duplex, software chip select.
 *
 * \tparam SpiInst       SPI instance, e.g. hw::spi1
 * \tparam RxDma, TxDma  GPDMA channels (e.g. hw::gpdma1::C0) or NoDma for polling
 * \tparam dmaThreshold  transfers shorter than this are polled (DMA set-up costs
 *                       about as much as polling a few bytes)
 *
 * All state is in the hardware, the class has static functions only. RCC clock
 * enable/reset of the SPI and GPDMA is done by the board code.
 */
template<typename SpiInst, typename RxDma = NoDma, typename TxDma = NoDma, size_t dmaThreshold = 16>
class Bus
{
    using CR1 = typename SpiInst::CR1;
    using CR2 = typename SpiInst::CR2;
    using CFG1 = typename SpiInst::CFG1;
    using CFG2 = typename SpiInst::CFG2;
    using SR = typename SpiInst::SR;
    using IFCR = typename SpiInst::IFCR;
    using TXDR = typename SpiInst::TXDR;
    using RXDR = typename SpiInst::RXDR;

    static_assert(std::is_same_v<RxDma, NoDma> == std::is_same_v<TxDma, NoDma>,
                  "Spi::Bus: give both DMA channels or none");

public:
    static constexpr bool usesDma = !std::is_same_v<RxDma, NoDma>;

    /// Register values of a device configuration (stored by Channel).
    static constexpr auto cfg1Of(const Config & c)
    {
        return CFG1::MBR::valUnchecked(static_cast<typename CFG1::MBR::E>(c.prescaler))
             | CFG1::DSIZE::val(8)     // 8-bit frames
             | CFG1::FTHLV::val(1);    // TXP/RXP per frame
    }

    static constexpr auto cfg2Of(const Config & c)
    {
        const uint8_t mode = static_cast<uint8_t>(c.mode);
        return CFG2::MASTER::Set
             | CFG2::SSM::Set          // software slave management, CS is a GPIO
             | CFG2::AFCNTR::Set       // keep SCK/MOSI driven while SPE = 0 (between transfers)
             | CFG2::CPOL::valUnchecked((mode & 2u) != 0)
             | CFG2::CPHA::valUnchecked((mode & 1u) != 0)
             | CFG2::LSBFRST::valUnchecked(c.bitOrder == BitOrder::LsbFirst);
    }

    using Cfg1 = decltype(cfg1Of(Config{}));
    using Cfg2 = decltype(cfg2Of(Config{}));

    /// Applies a device configuration. CFG1/CFG2 are write protected while
    /// SPE = 1; the SPI is always disabled between transfers.
    static void configure(Cfg1 cfg1, Cfg2 cfg2)
    {
        hwreg::write(idle);
        hwreg::write(cfg1);
        hwreg::write(cfg2);
    }

    /**
     * Full-duplex transfer of len bytes.
     * tx == nullptr: sends 0xFF. rx == nullptr: received bytes are dropped.
     * tx == rx is allowed (in-place exchange).
     */
    static void transfer(const uint8_t * tx, uint8_t * rx, size_t len)
    {
        while(len > 0)
        {
            const uint16_t n = len > maxChunk ? maxChunk : static_cast<uint16_t>(len);
            if constexpr (usesDma)
            {
                if(n >= dmaThreshold)
                {
                    transferDma(tx, rx, n);
                }
                else
                {
                    transferPolled(tx, rx, n);
                }
            }
            else
            {
                transferPolled(tx, rx, n);
            }
            len -= n;
            tx = tx ? tx + n : nullptr;
            rx = rx ? rx + n : nullptr;
        }
    }

private:
    // TSIZE and GPDMA BNDT are 16 bit
    static constexpr uint16_t maxChunk = 0xFFFF;
    // Frames written ahead of the received ones in polled mode. Half the
    // FIFO depth (16 frames): the RX FIFO can never overflow, even if the
    // loop is interrupted.
    static constexpr uint16_t maxInFlight = 8;

    static constexpr auto idle = CR1::SSI::Set;   // SSM = 1: internal SS high, else mode fault
    static constexpr auto enabled = CR1::SSI::Set | CR1::SPE::Set;
    static constexpr auto started = CR1::SSI::Set | CR1::SPE::Set | CR1::CSTART::Set;

    static constexpr uint8_t dummyTx = 0xFF;
    inline static uint8_t dummyRx;

    static void start(void)
    {
        hwreg::write(enabled);
        hwreg::write(started);   // CSTART needs SPE = 1 before
    }

    /// Standard disable procedure (RM0481 52.4.13). With TSIZE > 0, EOT marks
    /// the end of the bus activity. The RX FIFO is empty at this point.
    static void stop(void)
    {
        hwreg::waitUntil(SR::EOT::Set);
        hwreg::write(IFCR::EOTC::Set | IFCR::TXTFC::Set);
        hwreg::write(idle);
    }

    static void transferPolled(const uint8_t * tx, uint8_t * rx, uint16_t n)
    {
        hwreg::write(CR2::TSIZE::valUnchecked(n));
        start();

        uint16_t sent = 0;
        uint16_t received = 0;
        while(received < n)
        {
            if(sent < n && (sent - received) < maxInFlight && SR::TXP::read())
            {
                // 8-bit access: a 32-bit write would push four frames
                TXDR::template refAs<uint8_t>() = tx ? tx[sent] : dummyTx;
                ++sent;
            }
            if(SR::RXP::read())
            {
                const uint8_t data = RXDR::template refAs<uint8_t>();
                if(rx)
                {
                    rx[received] = data;
                }
                ++received;
            }
        }
        stop();
    }

    static uint32_t address(const volatile void * p)
    {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    }

    static void clearFlags(void)
    {
        hwreg::write(RxDma::FCR::TCF::Set | RxDma::FCR::HTF::Set | RxDma::FCR::DTEF::Set | RxDma::FCR::ULEF::Set
                   | RxDma::FCR::USEF::Set | RxDma::FCR::SUSPF::Set | RxDma::FCR::TOF::Set);
        hwreg::write(TxDma::FCR::TCF::Set | TxDma::FCR::HTF::Set | TxDma::FCR::DTEF::Set | TxDma::FCR::ULEF::Set
                   | TxDma::FCR::USEF::Set | TxDma::FCR::SUSPF::Set | TxDma::FCR::TOF::Set);
    }

    /**
     * DMA sequence of RM0481 52.4.15: RXDMAEN, enable the DMA channels,
     * TXDMAEN, SPE. Closing: channels are done (EN cleared by hardware at
     * the end of the block), disable SPI, clear RXDMAEN/TXDMAEN.
     * Port 0 serves the peripheral, port 1 the memory (both reach SRAM,
     * flash and APB, RM0481 2.1.5).
     */
    static void transferDma(const uint8_t * tx, uint8_t * rx, uint16_t n)
    {
        using RX = RxDma;
        using TX = TxDma;
        using Req = DmaRequests<SpiInst>;

        static constexpr auto rxTr1 = RX::TR1::SDW_LOG2::Byte | RX::TR1::SINC::Clr | RX::TR1::SAP::Port0
                                    | RX::TR1::DDW_LOG2::Byte | RX::TR1::DAP::Port1;
        static constexpr auto rxTr2 = RX::TR2::REQSEL::val(Req::rx);                 // DREQ = 0: source peripheral
        static constexpr auto txTr1 = TX::TR1::SDW_LOG2::Byte | TX::TR1::SAP::Port1
                                    | TX::TR1::DDW_LOG2::Byte | TX::TR1::DINC::Clr | TX::TR1::DAP::Port0;
        static constexpr auto txTr2 = TX::TR2::REQSEL::val(Req::tx) | TX::TR2::DREQ::Set;  // destination peripheral

        hwreg::write(CR2::TSIZE::valUnchecked(n));
        hwreg::modify(CFG1::RXDMAEN::Set);
        clearFlags();

        // RX: SPI_RXDR -> rx (or a dummy byte, not incremented)
        hwreg::write(rxTr1 | RX::TR1::DINC::valUnchecked(rx != nullptr));
        hwreg::write(rxTr2);
        hwreg::write(RX::BR1::BNDT::valUnchecked(n));
        hwreg::write(RX::SAR::SA::valUnchecked(RXDR::address));
        hwreg::write(RX::DAR::DA::valUnchecked(rx ? address(rx) : address(&dummyRx)));
        RX::LLR::writeRaw(0);    // no linked list

        // TX: tx (or 0xFF, not incremented) -> SPI_TXDR
        hwreg::write(txTr1 | TX::TR1::SINC::valUnchecked(tx != nullptr));
        hwreg::write(txTr2);
        hwreg::write(TX::BR1::BNDT::valUnchecked(n));
        hwreg::write(TX::SAR::SA::valUnchecked(tx ? address(tx) : address(&dummyTx)));
        hwreg::write(TX::DAR::DA::valUnchecked(TXDR::address));
        TX::LLR::writeRaw(0);

        __DMB();                 // tx data written by the CPU is in memory before the DMA reads it
        hwreg::write(RX::CR::EN::Set);
        hwreg::write(TX::CR::EN::Set);
        hwreg::modify(CFG1::TXDMAEN::Set);
        start();

        // All bytes received means all bytes sent.
        static constexpr auto rxOk = RX::SR::DTEF::is(false) | RX::SR::ULEF::is(false) | RX::SR::USEF::is(false);
        static constexpr auto txOk = TX::SR::DTEF::is(false) | TX::SR::ULEF::is(false) | TX::SR::USEF::is(false);
        while(!hwreg::test(RX::SR::TCF::Set))
        {
            if(!hwreg::test(rxOk) || !hwreg::test(txOk))
            {
                fatalError();
            }
        }

        stop();
        hwreg::modify(CFG1::RXDMAEN::Clr | CFG1::TXDMAEN::Clr);
        __DMB();                 // rx data written by the DMA is seen by the following reads
    }
};

/**
 * Interface of an SPI device for device drivers, independent of the bus
 * type. Transactions must not be nested: end() releases CS unconditionally.
 */
class Device
{
public:
    /// Configures the bus for this device and asserts CS.
    virtual void begin(void) const = 0;

    /// Deasserts CS.
    virtual void end(void) const = 0;

    /// See Bus::transfer().
    virtual void transfer(const uint8_t * tx, uint8_t * rx, size_t len) const = 0;

    void write(const uint8_t * data, size_t len) const
    {
        transfer(data, nullptr, len);
    }

    void read(uint8_t * data, size_t len) const
    {
        transfer(nullptr, data, len);
    }

    /// In-place full-duplex transfer: buf is sent and overwritten with the received bytes.
    void exchange(uint8_t * buf, size_t len) const
    {
        transfer(buf, buf, len);
    }

protected:
    constexpr Device() = default;
    ~Device() = default;
};

/**
 * One device on a bus. The constructor is constexpr: define channels
 * constinit, then CS pin and register values are resolved at compile time.
 * Calls through the concrete type are not virtual (final class).
 */
template<typename BusT>
class Channel final : public Device
{
public:
    using Bus = BusT;

    constexpr Channel(BoardPins::Pin csPin, CsPolarity polarity, const Config & config)
    : cs(csPin), polarity(polarity), cfg1(Bus::cfg1Of(config)), cfg2(Bus::cfg2Of(config))
    {}

    void begin(void) const override
    {
        Bus::configure(cfg1, cfg2);
        if(polarity == CsPolarity::ActiveLow)
        {
            cs.clr();
        }
        else
        {
            cs.set();
        }
    }

    void end(void) const override
    {
        if(polarity == CsPolarity::ActiveLow)
        {
            cs.set();
        }
        else
        {
            cs.clr();
        }
    }

    void transfer(const uint8_t * tx, uint8_t * rx, size_t len) const override
    {
        Bus::transfer(tx, rx, len);
    }

private:
    FastIo cs;
    CsPolarity polarity;
    typename Bus::Cfg1 cfg1;
    typename Bus::Cfg2 cfg2;
};

} // namespace Spi

#endif /* SPI_HPP_ */

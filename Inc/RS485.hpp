/*
 * RS485.hpp
 *
 *  Created on: May 30, 2025
 *      Author: Fki
 */

#ifndef RS485_HPP_
#define RS485_HPP_

#include <atomic>
#include <cstddef>
#include <cstdint>
#include "stm32h5xx.h"   // ErrorStatus
#include "HwReg/HwReg.hpp"
#include "HwReg/stm32h533/gpdma.hpp"
#include "HwReg/stm32h533/usart.hpp"

/// Line settings of an RS485 port (namespace scope, so configurations can name
/// them without knowing the port type).
namespace RS485Line
{
enum class Parity : uint8_t
{
    None,
    Even,
    Odd
};

enum class StopBits : uint8_t
{
    One,
    Two
};

struct Config
{
    uint32_t baudrate;      ///< bit/s
    Parity parity;
    StopBits stopBits;
};

/// Bits on the line per transmitted byte (start + 8 data + parity + stop bits).
constexpr uint32_t bitsPerByte(Parity p, StopBits s)
{
    return 1u + 8u + (p != Parity::None ? 1u : 0u) + (s == StopBits::Two ? 2u : 1u);
}

/// Clock prescaler factors of USART_PRESC.PRESCALER 0..11 (RM0481 50.8.12).
inline constexpr uint16_t prescalers[] = { 1, 2, 4, 6, 8, 10, 12, 16, 32, 64, 128, 256 };

/// Baud rate divider: baud rate = kernel clock / (prescalers[prescIndex] * brr).
struct Divider
{
    bool ok;                ///< reachable with less than 1 % error
    uint8_t prescIndex;     ///< USART_PRESC.PRESCALER
    uint32_t brr;           ///< USART_BRR, 16..65535 (OVER8 = 0, RM0481 50.8.6)
};

/**
 * Divider for a baud rate: the smallest prescaler with BRR <= 65535 (the
 * finest resolution), BRR rounded. ok = false if BRR would be below 16 or
 * the real baud rate differs by 1 % or more from the requested one.
 * At 250 MHz: 15 Bd to 15.6 MBd.
 */
constexpr Divider divider(uint32_t kernelFrequency, uint32_t baudrate)
{
    if(baudrate == 0)
    {
        return Divider{ false, 0, 0 };
    }
    for(uint8_t i = 0; i < sizeof(prescalers) / sizeof(prescalers[0]); i++)
    {
        const uint64_t perBrr = uint64_t(prescalers[i]) * baudrate;     // kernel clock per BRR step
        const uint64_t brr = (kernelFrequency + perBrr / 2) / perBrr;
        if(brr < 16)
        {
            return Divider{ false, 0, 0 };  // a larger prescaler makes BRR only smaller
        }
        if(brr <= 0xFFFF)
        {
            const uint64_t real = brr * perBrr;                         // = kernel clock at the exact baud rate
            const uint64_t diff = real > kernelFrequency ? real - kernelFrequency : kernelFrequency - real;
            return Divider{ diff * 100u < real, i, static_cast<uint32_t>(brr) };
        }
    }
    return Divider{ false, 0, 0 };
}

/// true if the baud rate can be set with this kernel clock, see divider().
constexpr bool baudrateValid(uint32_t kernelFrequency, uint32_t baudrate)
{
    return divider(kernelFrequency, baudrate).ok;
}

static_assert(divider(250'000'000, 115200).ok && divider(250'000'000, 115200).brr == 2170);
static_assert(divider(250'000'000, 1200).ok && divider(250'000'000, 1200).prescIndex == 2);    // /4, BRR 52083
static_assert(!divider(250'000'000, 20'000'000).ok && !divider(250'000'000, 10).ok);

/// true if all settings are supported (baud rate see baudrateValid()).
constexpr bool valid(uint32_t kernelFrequency, const Config & c)
{
    return baudrateValid(kernelFrequency, c.baudrate)
        && (c.parity == Parity::None || c.parity == Parity::Even || c.parity == Parity::Odd)
        && (c.stopBits == StopBits::One || c.stopBits == StopBits::Two);
}

/**
 * Modbus RTU end of frame: silent interval of 3.5 characters, in bit times.
 * Above 19200 Bd the fixed 1750 us of the Modbus serial line specification
 * (2.5.1.1) apply. Rounded up.
 */
constexpr uint32_t modbusFrameGapBits(const Config & c)
{
    if(c.baudrate <= 19200u)
    {
        return (7u * bitsPerByte(c.parity, c.stopBits) + 1u) / 2u;
    }
    return static_cast<uint32_t>((uint64_t(c.baudrate) * 1750u + 999'999u) / 1'000'000u);
}

static_assert(modbusFrameGapBits(Config{ 9600, Parity::Even, StopBits::One }) == 39);      // 3.5 * 11 bits
static_assert(modbusFrameGapBits(Config{ 19200, Parity::None, StopBits::One }) == 35);     // 3.5 * 10 bits
static_assert(modbusFrameGapBits(Config{ 115200, Parity::None, StopBits::One }) == 202);   // 1750 us
}

/// GPDMA requests of the USART instances (RM0481 Table 134). Only instances
/// listed here can be used; any other one fails to compile (incomplete type).
template<typename Usart>
struct UsartDmaRequests;

template<>
struct UsartDmaRequests<hw::usart1>
{
    static constexpr uint8_t rx = 21;
    static constexpr uint8_t tx = 22;
};

template<>
struct UsartDmaRequests<hw::usart2>
{
    static constexpr uint8_t rx = 23;
    static constexpr uint8_t tx = 24;
};

template<>
struct UsartDmaRequests<hw::usart3>
{
    static constexpr uint8_t rx = 25;
    static constexpr uint8_t tx = 26;
};

/**
 * RS485 half-duplex port on a USART with hardware driver enable (DE),
 * reception and transmission by GPDMA.
 *
 * \tparam Usart        USART instance from HwReg/stm32h533/usart.hpp, e.g. hw::usart2
 * \tparam RxDma        GPDMA channel for reception, e.g. hw::gpdma1::C2
 * \tparam TxDma        GPDMA channel for transmission, e.g. hw::gpdma1::C3
 * \tparam RX_BUF_SIZE  receive buffer size in bytes (longest frame)
 *
 * The register addresses are part of the type: the object holds no pointer,
 * its constructor is constexpr and it can be defined constinit (no start-up
 * code, buffers in .bss).
 *
 * Reception: the RX channel writes every character into the buffer. A frame
 * ends when the line stays idle for the time given to init() (USART receiver
 * timeout, RM0481 50.5.17); the only interrupt is this timeout. The channel
 * is then stopped (RM0481 16.4.4) and the frame kept until freeRxBuffer().
 * Characters arriving meanwhile stay in the USART RX FIFO and are discarded;
 * if their frame is still going on when the buffer is released, the rest of
 * it is marked faulty.
 *
 * Transmission: send() starts the TX channel, the caller polls isTxDone().
 * The buffer must stay unchanged until then.
 *
 * Clocks of the USART and the GPDMA are enabled by the board code.
 */
template <typename Usart, typename RxDma, typename TxDma, size_t RX_BUF_SIZE>
class RS485
{
    static_assert(RX_BUF_SIZE > 0 && RX_BUF_SIZE <= 0xFFFF, "RS485: GPDMA BNDT is 16 bit");

public:
    using Parity = RS485Line::Parity;
    using StopBits = RS485Line::StopBits;
    using Config = RS485Line::Config;

    constexpr RS485() = default;

    /**
     * Configures the port at run time and starts reception. The settings are
     * checked first (RS485Line::valid()); invalid settings leave the USART
     * untouched and return false.
     * - transmitter and receiver enabled, 8 data bits, parity and stop bits
     *   from the configuration (the parity bit is the 9th bit)
     * - FIFOs enabled, DMA requests for RX and TX (DDRE = 0: a character
     *   with a parity, framing or noise error is not transferred, its flag
     *   marks the frame faulty)
     * - receiver timeout: frameGapBits bit times after the last stop bit
     * - DE active high, asserted/deasserted 1 sample time (1/16 bit) around a frame
     * - interrupt: receiver timeout only
     *
     * \param kernelFrequency  usart_ker_ck in Hz (RCC_CCIPRx.USARTxSEL)
     * \param config           baud rate, parity, stop bits
     * \param frameGapBits     idle time that ends a frame, in bit times (1..2^24-1)
     */
    bool init(uint32_t kernelFrequency, const Config & config, uint32_t frameGapBits)
    {
        using CR1 = typename Usart::CR1;
        using CR2 = typename Usart::CR2;
        using CR3 = typename Usart::CR3;

        if(!RS485Line::valid(kernelFrequency, config) || frameGapBits == 0 || frameGapBits > 0xFFFFFFu)
        {
            return false;
        }

        // Settings independent of the configuration
        static constexpr auto cr3 = CR3::DEM::Set         // driver enable signal on DE pin (DEP = 0: active high)
                                  | CR3::DMAR::Set        // RX FIFO not empty -> RX channel
                                  | CR3::DMAT::Set;       // TX FIFO not full  -> TX channel (while it is enabled)

        static constexpr auto cr2Base = CR2::RTOEN::Set   // receiver timeout (end of frame)
                                      | CR2::SWAP::Set;   // TX/RX pins swapped (board wiring)

        static constexpr auto cr1Base = CR1::FIFOEN::Set
                                      | CR1::DEAT::val(1) // driver assertion time:   1 sample time
                                      | CR1::DEDT::val(1) // driver deassertion time: 1 sample time
                                      | CR1::TE::Set
                                      | CR1::RE::Set
                                      | CR1::RTOIE::Set;  // UE stays 0, set below

        const bool withParity = config.parity != Parity::None;
        const auto cr2 = cr2Base | (config.stopBits == StopBits::Two ? CR2::STOP::Two : CR2::STOP::One);
        const auto cr1 = cr1Base
                       | (withParity ? CR1::M0::Set : CR1::M0::Clr)     // 8 data bits + parity = 9 bit word
                       | (withParity ? CR1::PCE::Set : CR1::PCE::Clr)
                       | (config.parity == Parity::Odd ? CR1::PS::Set : CR1::PS::Clr);

        // Range checked above (BRR 16..65535, PRESCALER 0..11, RTO 24 bit)
        const RS485Line::Divider div = RS485Line::divider(kernelFrequency, config.baudrate);
        const auto presc = Usart::PRESC::PRESCALER::valUnchecked(static_cast<typename Usart::PRESC::PRESCALER::E>(div.prescIndex));
        const auto brr = Usart::BRR::VALUE::valUnchecked(div.brr);
        const auto rto = Usart::RTOR::RTO::valUnchecked(frameGapBits);

        // Stop a running port (re-initialisation) before touching it.
        hwreg::modify(CR1::UE::Clr);
        stopChannel<RxDma>();
        stopChannel<TxDma>();

        // All fields written here may only be changed while UE = 0.
        hwreg::write(presc);
        hwreg::write(brr);
        hwreg::write(rto);
        hwreg::write(cr3);
        hwreg::write(cr2);
        hwreg::write(cr1);

        rxBufCnt = 0;
        rxError = false;
        rxDone = false;
        rxStartFaulty = false;

        hwreg::modify(CR1::UE::Set);
        startRx();
        return true;
    }

    /// Starts sending len bytes from data. ERROR while busy (see isBusy()).
    ErrorStatus send(const uint8_t * data, size_t len)
    {
        using TX = TxDma;

        if(isBusy() || len == 0 || len > 0xFFFF)
        {
            return ERROR;
        }

        static constexpr auto tr1 = TX::TR1::SDW_LOG2::Byte | TX::TR1::SINC::Set | TX::TR1::SAP::Port1
                                  | TX::TR1::DDW_LOG2::Byte | TX::TR1::DINC::Clr | TX::TR1::DAP::Port0;
        static constexpr auto tr2 = TX::TR2::REQSEL::val(UsartDmaRequests<Usart>::tx) | TX::TR2::DREQ::Set;  // destination peripheral

        clearFlags<TX>();
        hwreg::write(tr1);
        hwreg::write(tr2);
        hwreg::write(TX::BR1::BNDT::valUnchecked(static_cast<uint32_t>(len)));
        hwreg::write(TX::SAR::SA::valUnchecked(address(data)));
        hwreg::write(TX::DAR::DA::valUnchecked(Usart::TDR::address));
        TX::LLR::writeRaw(0);    // no linked list

        // RM0481 50.5.10, transmission using DMA: clear TC, then enable the channel.
        hwreg::write(Usart::ICR::TCCF::Set);
        __DMB();                 // data written by the CPU is in memory before the DMA reads it
        hwreg::write(TX::CR::EN::Set);
        return SUCCESS;
    }

    /// true once the frame passed to send() has left the shift register: the
    /// channel has written the last byte (EN cleared by hardware) and TC is
    /// set again (a DMA write to TDR clears it). A failed channel
    /// (programming error) also ends the wait.
    bool isTxDone(void) const
    {
        using TX = TxDma;
        static constexpr auto txOk = TX::SR::DTEF::is(false) | TX::SR::ULEF::is(false) | TX::SR::USEF::is(false);
        if(TX::CR::EN::read())
        {
            return false;
        }
        return Usart::ISR::TC::read() || !hwreg::test(txOk);
    }

    /// Length of the received frame, 0 while no frame is complete.
    size_t isRxAvail(void) const
    {
        if(rxDone)
        {
            return rxBufCnt;
        }
        return 0;
    }

    bool isRxDone(void) const
    {
        return rxDone;
    }

    /// true if the received frame had a parity, framing, noise or overrun
    /// error, was longer than the buffer or started while the previous one
    /// was still pending. Valid while isRxDone().
    bool rxFrameError(void) const
    {
        return rxError;
    }

    const uint8_t * getRxBuffer(void) const
    {
        return rxBuf;
    }

    /// Releases the received frame and restarts reception. Does not wait.
    void freeRxBuffer(void)
    {
        using ISR = typename Usart::ISR;

        const uint32_t primask = __get_PRIMASK();
        __disable_irq();
        if(rxDone)
        {
            // Characters in the FIFO belong to a frame that has not ended yet
            // (an ended one was discarded by the timeout interrupt).
            rxStartFaulty = ISR::RXFNE::read() || ISR::ORE::read();
            discardFifo();
            rxBufCnt = 0;
            rxError = false;
            rxDone = false;
            startRx();
        }
        __set_PRIMASK(primask);
    }

    /// Busy while a frame is received (BUSY) or sent (TX channel enabled or
    /// TC = 0). One read of ISR.
    bool isBusy() const
    {
        using ISR = typename Usart::ISR;
        return TxDma::CR::EN::read() || !hwreg::test(ISR::BUSY::is(false) | ISR::TC::is(true));
    }

    /// USART interrupt: receiver timeout = end of frame.
    void handler(void)
    {
        using ISR = typename Usart::ISR;
        using ICR = typename Usart::ICR;
        using RX = RxDma;

        if(!ISR::RTOF::read())
        {
            return;
        }
        hwreg::write(ICR::RTOCF::Set);

        if(rxDone)
        {
            discardFifo();      // a whole frame arrived while the previous one was pending
            return;
        }

        suspendChannel<RX>();   // BNDT is steady now; read before the reset
        const size_t count = RX_BUF_SIZE - RX::BR1::BNDT::read();
        hwreg::write(RX::CR::RESET::Set);
        __DMB();                // data written by the DMA is seen by the following reads

        // Error flags are sticky until cleared. Characters left in the FIFO
        // with a full buffer mean the frame was too long.
        const bool flags = !hwreg::test(ISR::PE::is(false) | ISR::FE::is(false) | ISR::NE::is(false) | ISR::ORE::is(false));
        const bool tooLong = ISR::RXFNE::read();
        discardFifo();

        if(count == 0)
        {
            rxStartFaulty = false;  // nothing was transferred (only faulty characters)
            startRx();
            return;
        }
        rxBufCnt = count;
        rxError = flags || tooLong || rxStartFaulty;
        rxStartFaulty = false;
        rxDone = true;
    }

private:
    static uint32_t address(const volatile void * p)
    {
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    }

    template<typename Ch>
    static void clearFlags(void)
    {
        hwreg::write(Ch::FCR::TCF::Set | Ch::FCR::HTF::Set | Ch::FCR::DTEF::Set | Ch::FCR::ULEF::Set
                   | Ch::FCR::USEF::Set | Ch::FCR::SUSPF::Set | Ch::FCR::TOF::Set);
    }

    /// Steps 1 and 2 of the abort sequence of RM0481 16.4.4: suspend and wait
    /// for SUSPF. Nothing to do for an idle channel (EN = 0).
    template<typename Ch>
    static void suspendChannel(void)
    {
        if(Ch::CR::EN::read())
        {
            hwreg::write(Ch::CR::SUSP::Set);
            for(uint32_t i = 0; i < 1000u && !Ch::SR::SUSPF::read(); i++)
            {
                // finishes the ongoing single byte transfer: a few bus cycles
            }
        }
    }

    /// Complete abort sequence (step 3: RESET clears EN and SUSP).
    template<typename Ch>
    static void stopChannel(void)
    {
        suspendChannel<Ch>();
        hwreg::write(Ch::CR::RESET::Set);
    }

    /// Flushes the USART RX FIFO and clears the error flags.
    static void discardFifo(void)
    {
        using ICR = typename Usart::ICR;
        hwreg::write(Usart::RQR::RXFRQ::Set);
        hwreg::write(ICR::PECF::Set | ICR::FECF::Set | ICR::NECF::Set | ICR::ORECF::Set);
    }

    /// Programs and enables the RX channel: USART_RDR -> rxBuf, RX_BUF_SIZE bytes.
    void startRx(void)
    {
        using RX = RxDma;

        static constexpr auto tr1 = RX::TR1::SDW_LOG2::Byte | RX::TR1::SINC::Clr | RX::TR1::SAP::Port0
                                  | RX::TR1::DDW_LOG2::Byte | RX::TR1::DINC::Set | RX::TR1::DAP::Port1;
        static constexpr auto tr2 = RX::TR2::REQSEL::val(UsartDmaRequests<Usart>::rx);   // DREQ = 0: source peripheral

        clearFlags<RX>();
        hwreg::write(tr1);
        hwreg::write(tr2);
        hwreg::write(RX::BR1::BNDT::valUnchecked(RX_BUF_SIZE));
        hwreg::write(RX::SAR::SA::valUnchecked(Usart::RDR::address));
        hwreg::write(RX::DAR::DA::valUnchecked(address(rxBuf)));
        RX::LLR::writeRaw(0);    // no linked list
        hwreg::write(RX::CR::EN::Set);
    }

    uint8_t rxBuf[RX_BUF_SIZE] = {};

    volatile size_t rxBufCnt = 0;
    volatile bool rxError = false;
    volatile bool rxDone = false;
    volatile bool rxStartFaulty = false;    // frame started while the previous one was pending
};


#endif /* RS485_HPP_ */

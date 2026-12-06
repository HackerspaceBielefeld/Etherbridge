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

/// Bits on the line per transmitted byte (start + 8 data + parity + stop bits).
constexpr uint32_t bitsPerByte(Parity p, StopBits s)
{
    return 1u + 8u + (p != Parity::None ? 1u : 0u) + (s == StopBits::Two ? 2u : 1u);
}
}

/**
 * Interrupt driven RS485 half-duplex port on a USART with hardware driver
 * enable (DE).
 *
 * \tparam Usart        USART instance from HwReg/stm32h533/usart.hpp, e.g. hw::usart2
 * \tparam RX_BUF_SIZE  receive buffer size in bytes
 *
 * The register addresses are part of the type: the object holds no pointer,
 * its constructor is constexpr and it can be defined constinit (no start-up
 * code, buffers in .bss).
 */
template <typename Usart, size_t RX_BUF_SIZE>
class RS485
{
public:
    using Parity = RS485Line::Parity;
    using StopBits = RS485Line::StopBits;

    constexpr RS485() = default;

    /**
     * General configuration, everything computed and checked at compile time:
     * - transmitter and receiver enabled, 8 data bits, parity and stop bits
     *   from the parameters (the parity bit is the 9th bit)
     * - FIFOs enabled: TX threshold: empty; RX threshold: 3/4 (6 of 8 bytes).
     *   "Full" would leave only one character time for the interrupt before
     *   an overrun (87 us at 115200 Bd); 3/4 leaves three. The rest of a frame
     *   is collected by the IDLE interrupt.
     * - DE active high, asserted/deasserted 1 sample time (1/16 bit) around a frame
     * - interrupts: RX FIFO threshold, IDLE line; TX FIFO threshold by send()
     *
     * \tparam kernelFrequency  usart_ker_ck in Hz (RCC_CCIPRx.USARTxSEL)
     * \tparam baudrate         baud rate in bit/s
     */
    template<uint32_t kernelFrequency, uint32_t baudrate, Parity parity = Parity::None, StopBits stopBits = StopBits::One>
    void init(void)
    {
        using CR1 = typename Usart::CR1;
        using CR2 = typename Usart::CR2;
        using CR3 = typename Usart::CR3;

        // OVER8 = 0, PRESC = /1: baud rate = kernel clock / BRR (rounded)
        static_assert(baudrate > 0, "RS485: baud rate must not be 0");
        constexpr uint32_t brr = (kernelFrequency + baudrate / 2) / baudrate;
        static_assert(brr >= 16 && brr <= 0xFFFF,
                      "RS485: baud rate not reachable with this kernel clock (BRR must be 16..65535)");
        // Real baud rate within 1 % of the requested one
        constexpr uint64_t realTimesBrr = uint64_t(brr) * baudrate;
        static_assert((realTimesBrr > kernelFrequency ? realTimesBrr - kernelFrequency : kernelFrequency - realTimesBrr) * 100u
                      < realTimesBrr, "RS485: baud rate error >= 1 %");

        static constexpr auto brrVal = Usart::BRR::VALUE::val(brr);

        static constexpr auto cr3 = CR3::TXFTCFG::Empty   // TX FIFO threshold: FIFO empty
                                  | CR3::RXFTCFG::ThreeQuarters  // RX FIFO threshold: 6 of 8 bytes
                                  | CR3::DEM::Set         // driver enable signal on DE pin (DEP = 0: active high)
                                  | CR3::RXFTIE::Set;     // RX FIFO threshold interrupt

        static constexpr auto cr2 = CR2::STOP::val(stopBits == StopBits::Two ? CR2::STOP::E::Two : CR2::STOP::E::One)
                                  | CR2::SWAP::Set;       // TX/RX pins swapped (board wiring)

        static constexpr auto cr1 = CR1::FIFOEN::Set
                                  | CR1::M0::val(parity != Parity::None)    // 8 data bits + parity = 9 bit word
                                  | CR1::PCE::val(parity != Parity::None)
                                  | CR1::PS::val(parity == Parity::Odd)
                                  | CR1::DEAT::val(1)     // driver assertion time:   1 sample time
                                  | CR1::DEDT::val(1)     // driver deassertion time: 1 sample time
                                  | CR1::TE::Set
                                  | CR1::RE::Set
                                  | CR1::IDLEIE::Set;     // UE stays 0, set below

        // All fields written here may only be changed while UE = 0.
        hwreg::modify(CR1::UE::Clr);
        hwreg::write(brrVal);
        hwreg::write(cr3);
        hwreg::write(cr2);
        hwreg::write(cr1);
        hwreg::modify(CR1::UE::Set);
    }

    ErrorStatus send(uint8_t * data, size_t len)
    {
        if(isBusy() || len == 0)
        {
            return ERROR;
        }

        txBuf = data;
        txBufSize = len;
        txBufCnt = 0;

        // The interrupt below reads txBuf/txBufSize: the compiler must not
        // move these stores behind the register write.
        std::atomic_signal_fence(std::memory_order_release);
        hwreg::modify(Usart::CR3::TXFTIE::Set);
        return SUCCESS;
    }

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

    uint8_t * getRxBuffer(void)
    {
        return rxBuf;
    }

    ErrorStatus freeRxBuffer(void)
    {
        if(isBusy())
        {
            return ERROR;
        }

        rxBufCnt = 0;
        rxError = false;
        rxDone = false;

        return SUCCESS;
    }

    /// Busy while a frame is received (BUSY) or the last frame is still being
    /// sent (TC = 0). One read of ISR.
    bool isBusy() const
    {
        using ISR = typename Usart::ISR;
        return !hwreg::test(ISR::BUSY::is(false) | ISR::TC::is(true));
    }

    void handler(void)
    {
        using ISR = typename Usart::ISR;
        using ICR = typename Usart::ICR;

        //Handle RX:
        while(ISR::RXFNE::read())
        {
            // In FIFO mode PE/FE/NE belong to the character at the top of the
            // RX FIFO, so they are checked before it is read.
            if(!hwreg::test(ISR::PE::is(false) | ISR::FE::is(false) | ISR::NE::is(false) | ISR::ORE::is(false)))
            {
                rxError = true;
                hwreg::write(ICR::PECF::Set | ICR::FECF::Set | ICR::NECF::Set | ICR::ORECF::Set);
            }

            const uint8_t data = static_cast<uint8_t>(Usart::RDR::VALUE::read());
            if(rxBufCnt < RX_BUF_SIZE)
            {
                rxBuf[rxBufCnt] = data;
                rxBufCnt = rxBufCnt + 1;
            }
            else
            {
                rxError = true;
            }
        }

        if(ISR::IDLE::read())
        {
            rxDone = true;
            hwreg::write(ICR::IDLECF::Set);
        }

        //Handle TX
        while((txBufCnt < txBufSize) && ISR::TXFNF::read())
        {
            // 8 data bits always fit into the 9 bit TDR field
            hwreg::write(Usart::TDR::VALUE::valUnchecked(txBuf[txBufCnt]));
            txBufCnt = txBufCnt + 1;
            if(txBufCnt == txBufSize)
            {
                hwreg::modify(Usart::CR3::TXFTIE::Clr);
                txBufSize = 0;
            }
        }
    }

private:
    uint8_t rxBuf[RX_BUF_SIZE] = {};

    volatile size_t rxBufCnt = 0;
    volatile bool rxError = false;
    volatile bool rxDone = false;

    uint8_t * txBuf = nullptr;
    size_t txBufSize = 0;
    volatile size_t txBufCnt = 0;
};


#endif /* RS485_HPP_ */

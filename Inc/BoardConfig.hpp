/*
 * BoardConfig.hpp
 *
 *  Created on: May 21, 2025
 *      Author: Fki
 */

#ifndef BOARDCONFIG_HPP_
#define BOARDCONFIG_HPP_

#include <cstddef>
#include <cstdint>
#include "HwReg/stm32h533/rcc.hpp"
#include "HwReg/stm32h533/tim2_tim5.hpp"
#include "HwReg/stm32h533/usart.hpp"
#include "stm32h5xx.h"
#include "Spi.hpp"
#include "RS485.hpp"
#include "BoardPins.hpp"

/*
 * Flash configuration parameters
 *
 * Depends on selected clock speed!
 */
namespace FlashConfig
{
constexpr uint32_t flashLatency = FLASH_ACR_LATENCY_5WS;
constexpr uint32_t flashWrFreq = FLASH_ACR_WRHIGHFREQ_1;
constexpr uint32_t flasPrefetch = FLASH_ACR_PRFTEN;
}

namespace ICacheConfig
{
constexpr uint32_t mismon = ICACHE_CR_MISSMEN;
constexpr uint32_t hitmon = ICACHE_CR_HITMEN;
constexpr uint32_t enable = ICACHE_CR_EN;
}

/*
 * Clock configuration. All values are checked at compile time: the register
 * fields by HwReg (Tools/HwReg/stm32h533.toml), the frequencies below against
 * the limits of DS14539 Rev 2.
 */
namespace HseConfig
{
using rcc = hw::rcc;

// SX2M25.000M20F30TNN: 25 MHz oscillator with CMOS output (VOH >= 0.9 VDD,
// VOL <= 0.1 VDD) -> bypass the crystal driver and use the digital input.
// Must match HSE_VALUE in system_stm32h5xx.c (used by SystemCoreClockUpdate).
constexpr uint32_t frequency = 25'000'000;
constexpr auto mode = rcc::CR::HSEBYP::Set | rcc::CR::HSEEXT::Digital;
}

// PLL1: f_ref = HSE / M, f_vco = f_ref * N, f_P = f_vco / P, f_Q = f_vco / Q
namespace PllConfig
{
using rcc = hw::rcc;

constexpr uint32_t M = 5;    // 25 MHz / 5   =   5 MHz reference
constexpr uint32_t N = 100;  //  5 MHz * 100 = 500 MHz VCO
constexpr uint32_t P = 2;    // 500 MHz / 2  = 250 MHz system clock
constexpr uint32_t Q = 4;    // 500 MHz / 4  = 125 MHz SPI1/SPI3 kernel clock (SPIxSEL = pll1_q_ck)

constexpr uint32_t refFrequency = HseConfig::frequency / M;
constexpr uint32_t vcoFrequency = refFrequency * N;
constexpr uint32_t sysFrequency = vcoFrequency / P;
constexpr uint32_t spiKernelFrequency = vcoFrequency / Q;

// DS14539 Rev 2, Table 47 (wide VCO range) and product limit (VOS0)
static_assert(HseConfig::frequency % M == 0, "PLL1 reference must be an integer frequency");
static_assert(refFrequency >= 2'000'000 && refFrequency <= 16'000'000, "PLL1 input must be 2..16 MHz in wide VCO range");
static_assert(vcoFrequency >= 128'000'000 && vcoFrequency <= 560'000'000, "PLL1 VCO must be 128..560 MHz");
static_assert(sysFrequency <= 250'000'000, "System clock exceeds 250 MHz (VOS0)");
static_assert(vcoFrequency % P == 0 && vcoFrequency % Q == 0, "PLL1 outputs must be integer frequencies");

// RM0481 PLL1RGE: input frequency range of the PLL
HWREG_CONSTEVAL rcc::PLL1CFGR::PLL1RGE::E inputRange(uint32_t hz)
{
    using E = rcc::PLL1CFGR::PLL1RGE::E;
    return hz < 2'000'000 ? E::MHz1_2 : hz < 4'000'000 ? E::MHz2_4 : hz < 8'000'000 ? E::MHz4_8 : E::MHz8_16;
}

constexpr auto cfgr = rcc::PLL1CFGR::PLL1SRC::HSE
                    | rcc::PLL1CFGR::PLL1RGE::val(inputRange(refFrequency))
                    | rcc::PLL1CFGR::PLL1VCOSEL::Wide
                    | rcc::PLL1CFGR::PLL1M::val(M)
                    | rcc::PLL1CFGR::PLL1PEN::Set   // system clock
                    | rcc::PLL1CFGR::PLL1QEN::Set;  // SPI kernel clock

constexpr auto divr = rcc::PLL1DIVR::PLL1N::val(N)
                    | rcc::PLL1DIVR::PLL1P::val(P)
                    | rcc::PLL1DIVR::PLL1Q::val(Q);  // R output stays disabled, PLL1R at reset value
}

// All bus prescalers /1: AHB and APB1..3 are capable of 250 MHz (RM0481, RCC_CFGR2)
namespace BusConfig
{
using rcc = hw::rcc;

constexpr auto ahb  = rcc::CFGR2::HPRE::E::Div1;
constexpr auto apb1 = rcc::CFGR2::PPRE1::E::Div1;
constexpr auto apb2 = rcc::CFGR2::PPRE2::E::Div1;
constexpr auto apb3 = rcc::CFGR2::PPRE3::E::Div1;

constexpr auto prescalers = rcc::CFGR2::HPRE::val(ahb)
                          | rcc::CFGR2::PPRE1::val(apb1)
                          | rcc::CFGR2::PPRE2::val(apb2)
                          | rcc::CFGR2::PPRE3::val(apb3);
}

// Free-running 32-bit microsecond counter for MicroTimer (wraps after ~71.6 min)
namespace MicroTimerConfig
{
using tim = hw::tim2;  // hw::tim2 or hw::tim5 (32-bit timers), see initMicroTimer() in Board.cpp
using rcc = hw::rcc;

constexpr uint32_t tickFrequency = 1'000'000;  // 1 tick = 1 us

// RM0481 RCC_CFGR1.TIMPRE = 0 (reset value, never changed): the timer kernel
// clock equals rcc_hclk1 if the APB1 prescaler is /1 or /2. With AHB /1 that
// is the system clock: 250 MHz, NOT 2 x APB1 = 500 MHz.
static_assert(BusConfig::ahb == rcc::CFGR2::HPRE::E::Div1
              && (BusConfig::apb1 == rcc::CFGR2::PPRE1::E::Div1 || BusConfig::apb1 == rcc::CFGR2::PPRE1::E::Div2),
              "Timer kernel clock formula below assumes AHB /1 and APB1 /1 or /2");
constexpr uint32_t kernelFrequency = PllConfig::sysFrequency;

static_assert(kernelFrequency % tickFrequency == 0, "Timer kernel clock must be a multiple of the tick frequency");
constexpr uint32_t prescaler = kernelFrequency / tickFrequency;  // 250 -> PSC register = 249
}

// MCO1 outputs the HSE undivided (measurement point for the oscillator)
namespace MCO1Config
{
using rcc = hw::rcc;

constexpr auto config = rcc::CFGR1::MCO1SEL::HSE | rcc::CFGR1::MCO1PRE::val(1);
}

// RM0481 RCC_CCIPR3.SPI1SEL/SPI3SEL = 0 (reset value, never changed): the SPI
// kernel clock is pll1_q_ck.
constexpr uint32_t spiKernelFrequency = PllConfig::spiKernelFrequency;

// W5500 on SPI1, transfers from 16 bytes on by GPDMA1 channel 0 (RX) / 1 (TX)
namespace WzIfConfig
{
using bus = Spi::Bus<hw::spi1, hw::gpdma1::C0, hw::gpdma1::C1>;
constexpr BoardPins::Pin csPin = BoardPins::Pin::W_CS_N;
constexpr Spi::Config spiConfig = { Spi::Prescaler::Div4, Spi::Mode::Mode0, Spi::BitOrder::MsbFirst };

// W5500 datasheet, SPI timing: 33.3 MHz is the tested/guaranteed SCLK (80 MHz theoretical)
static_assert(Spi::sckFrequency(spiKernelFrequency, spiConfig.prescaler) <= 33'300'000, "W5500: SCLK above 33.3 MHz");
}

// 93LC86 on SPI3, polled (2..4 byte transfers)
namespace EepIfConfig
{
using bus = Spi::Bus<hw::spi3>;
constexpr BoardPins::Pin csPin = BoardPins::Pin::EEP_CS;
constexpr Spi::Config spiConfig = { Spi::Prescaler::Div64, Spi::Mode::Mode0, Spi::BitOrder::MsbFirst };

// 93LC86 datasheet, AC characteristics: FCLK max 2 MHz at 2.5 V <= VCC < 4.5 V
static_assert(Spi::sckFrequency(spiKernelFrequency, spiConfig.prescaler) <= 2'000'000, "93LC86: clock above 2 MHz");
}

namespace ModbusConfig
{
using usart = hw::usart2;
using rcc = hw::rcc;

constexpr uint32_t baudrate = 9600;
constexpr auto parity = RS485Line::Parity::None;
constexpr auto stopBits = RS485Line::StopBits::One;
constexpr uint8_t bitsPerByte = RS485Line::bitsPerByte(parity, stopBits);  // 8N1: 10
constexpr size_t rxBufferSize = 256;

// RM0481 RCC_CCIPR1.USART2SEL = 0 (reset value, never changed): the kernel
// clock is rcc_pclk1 = HCLK / APB1 prescaler.
static_assert(BusConfig::ahb == rcc::CFGR2::HPRE::E::Div1 && BusConfig::apb1 == rcc::CFGR2::PPRE1::E::Div1,
              "USART2 kernel clock formula below assumes AHB /1 and APB1 /1");
constexpr uint32_t kernelFrequency = PllConfig::sysFrequency;
}

// CMSIS view of the same timer for MicroTimer. Derived from MicroTimerConfig::tim
// so both can never name different timers (CR1 is at offset 0 = timer base).
static_assert(offsetof(TIM_TypeDef, CR1) == 0);
TIM_TypeDef * const microTim = reinterpret_cast<TIM_TypeDef *>(MicroTimerConfig::tim::CR1::address);


#endif /* BOARDCONFIG_HPP_ */

/*
 * BoardConfig.hpp
 *
 *  Created on: May 21, 2025
 *      Author: Fki
 */

#ifndef BOARDCONFIG_HPP_
#define BOARDCONFIG_HPP_

#include <cstdint>
#include "HwReg/stm32h533/rcc.hpp"
#include "stm32h5xx.h"
#include "SPI_Master.h"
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

constexpr auto prescalers = rcc::CFGR2::HPRE::Div1
                          | rcc::CFGR2::PPRE1::Div1
                          | rcc::CFGR2::PPRE2::Div1
                          | rcc::CFGR2::PPRE3::Div1;
}

// MCO1 outputs the HSE undivided (measurement point for the oscillator)
namespace MCO1Config
{
using rcc = hw::rcc;

constexpr auto config = rcc::CFGR1::MCO1SEL::HSE | rcc::CFGR1::MCO1PRE::val(1);
}

namespace WzIfConfig
{
constexpr BoardPins::Pin csPin = BoardPins::Pin::W_CS_N;
SPI_TypeDef * const spi = SPI1;
constexpr SPI_Master::SPI_Config spiConfig = {
    SPI_Master::Prescaler::DIV_4,
    SPI_Master::SPI_Mode::MODE_0,
    SPI_Master::BitOrder::MSB_FIRST
};
}

namespace EepIfConfig
{
constexpr BoardPins::Pin csPin = BoardPins::Pin::EEP_CS;
SPI_TypeDef * const spi = SPI3;
constexpr SPI_Master::SPI_Config spiConfig = {
    SPI_Master::Prescaler::DIV_64,
    SPI_Master::SPI_Mode::MODE_0,
	SPI_Master::BitOrder::MSB_FIRST
};
}

namespace ModbusConfig
{
USART_TypeDef * const usart = USART2;
constexpr uint32_t baudrate = 9600;
constexpr uint8_t bitsPerByte = 10; //8N1: 1 Startbit + 8 Databist + 1 Stopbit
}

TIM_TypeDef * const microTim = TIM2;


#endif /* BOARDCONFIG_HPP_ */

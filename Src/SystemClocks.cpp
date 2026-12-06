/**
* @file     SystemClocks.cpp
* @brief    Sets up the different clocks in the MCU.
*
*           Offers functions to set the system clock and bus clocks to 250MHz.
*
* @author   Fki
* @date     11.03.2025
*
* @version  1.0 - Initial version.
*/


/*******************************************************************************
*     INCLUDED FILES
*******************************************************************************/

#include "SystemClocks.hpp"
#include "MyH5_Pwr.hpp"
#include "BoardConfig.hpp"
#include "HwReg/stm32h533/rcc.hpp"

#include "stm32h5xx.h"

/**
 * Enables the instruction cache and the hit and miss monitors
 */
void McuICacheEnable(void)
{
    constexpr uint32_t tmpCr = ICacheConfig::mismon | ICacheConfig::hitmon | ICacheConfig::enable;
    ICACHE->CR = tmpCr;
}

/**
 * Configure flash latency, programming delay and prefetch. See RefMan, p.251
 */
static void setFlashConfig(void)
{
    constexpr uint32_t flashAcV = FlashConfig::flashLatency | FlashConfig::flashWrFreq | FlashConfig::flasPrefetch;
    constexpr uint32_t flashAcM = FLASH_ACR_LATENCY | FLASH_ACR_WRHIGHFREQ | FLASH_ACR_PRFTEN;

    while((FLASH->ACR & flashAcM) != flashAcV)
    {
        FLASH->ACR = flashAcV;
    }
}

/**
 * Configures the system and bus clock to be on 250MHz.
 *
 * The following steps are necessary:
 * Rising the core voltage level to VOS0
 * Configure the flash latency (RefMan p. 251)
 * Set the prescalers for the busses (RefMan p. 488)
 * Enable HSE oscillator
 * Configure and enable PLL (RefMan p. 496)
 * Perform clock switch
 * Update SystemCoreClock.
 */

void SysClk_setup250MHz(void)
{
    //Set voltagelevel to VOS0
    MyH5::Pwr::setVOS(MyH5::Pwr::VoltageLevel::VOS0);

    setFlashConfig();

    using rcc = hw::rcc;

    //Bus prescalers (AHB, APB1, APB2, APB3), see BusConfig
    hwreg::write(BusConfig::prescalers);

    //Enable HSE. Bypass and digital mode must be configured while HSE is off.
    hwreg::modify(HseConfig::mode);
    hwreg::modify(rcc::CR::HSEON::Set);
    hwreg::waitUntil(rcc::CR::HSERDY::Set);

    //Configure PLL1 (only writable while PLL1 is off), see PllConfig
    hwreg::write(PllConfig::divr);
    hwreg::write(PllConfig::cfgr);

    //Switch on PLL1
    hwreg::modify(rcc::CR::PLL1ON::Set);
    hwreg::waitUntil(rcc::CR::PLL1RDY::Set);

    //Perform system clock switch
    hwreg::modify(rcc::CFGR1::SW::PLL1);
    hwreg::waitUntil(rcc::CFGR1::SWS::PLL1);

    SystemCoreClockUpdate();
    //Done
}

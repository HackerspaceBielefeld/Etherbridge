/**
* @file     MsTick.hpp
* @brief    Millisecond tick on the SysTick timer (PM0264 4.4), HwReg.
*           Replaces SysTick.c/.h. The name avoids the CMSIS macro SysTick.
*
*           Clock: processor clock (CLKSOURCE = 1), reload and priority from
*           SysTickConfig (BoardConfig.hpp). The interrupt handler
*           SysTick_Handler() is in Board.cpp and only counts.
*
*           The counter wraps after 2^32 ms (~49.7 days); compare differences
*           (now - start), never absolute values.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version (from SysTick.c, 22.02.2018).
*/
#ifndef MSTICK_HPP_
#define MSTICK_HPP_

#include <cstdint>
#include "BoardConfig.hpp"
#include "HwReg/stm32h533/scb.hpp"
#include "HwReg/stm32h533/systick.hpp"

namespace MsTick
{

/// Milliseconds since init(), incremented by SysTick_Handler() only.
inline volatile uint32_t count = 0;

/// Starts the 1 ms tick. Sequence of PM0264 4.4.5: reload value, clear the
/// current value, then the control register.
inline void init(void)
{
    using st = hw::systick;
    using scb = hw::scb;

    count = 0;
    hwreg::write(st::RVR::RELOAD::val(SysTickConfig::reload));
    hwreg::write(st::CVR::CURRENT::val(0));                 // any write clears it and COUNTFLAG
    hwreg::modify(scb::SHPR3::PRI_15::val(SysTickConfig::priority));
    hwreg::write(st::CSR::CLKSOURCE::Processor | st::CSR::TICKINT::Set | st::CSR::ENABLE::Set);
}

/// Milliseconds since init().
inline uint32_t millis(void)
{
    return count;
}

} // namespace MsTick

#endif /* MSTICK_HPP_ */

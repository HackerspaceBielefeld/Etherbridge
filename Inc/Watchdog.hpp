/**
* @file     Watchdog.hpp
* @brief    Independent watchdog (IWDG, RM0481 44): resets the device if the
*           main loop stops calling feed() for WATCHDOG_TIMEOUT.
*
*           Once started it cannot be stopped (only by a reset). It is frozen
*           while the core is halted by the debugger (DBGMCU_APB1LFZR).
*           Needed by the firmware update: a new firmware that hangs is reset
*           and, after OTA_TRIAL_BOOTS starts, replaced by the previous one.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef WATCHDOG_HPP_
#define WATCHDOG_HPP_

#include <cstdint>
#include "HwReg/stm32h533/iwdg.hpp"
#include "HwReg/stm32h533/dbgmcu.hpp"
#include "ProjectSettings.h"

namespace Watchdog
{

namespace detail
{
using iwdg = hw::iwdg;

constexpr uint32_t lsiFrequency = 32'000;   // IWDG kernel clock (RM0481 44.3)
constexpr uint32_t divider = 64;            // 500 Hz counter clock: 2 ms resolution, up to 8.19 s
constexpr uint32_t reload = WATCHDOG_TIMEOUT * (lsiFrequency / divider) / 1000;

static_assert(reload >= 2 && reload <= 0xFFF, "WATCHDOG_TIMEOUT outside 4 ms .. 8.19 s");
}

/// Starts the watchdog (RM0481 44.4.4, without window).
inline void start(void)
{
    using namespace detail;

    // Ignored without debug authentication; then the watchdog runs on while halted.
    hwreg::modify(hw::dbgmcu::APB1LFZR::DBG_IWDG_STOP::Set);

    hwreg::write(iwdg::KR::KEY::Start);
    hwreg::write(iwdg::KR::KEY::Unlock);
    hwreg::write(iwdg::PR::VALUE::Div64);
    hwreg::write(iwdg::RLR::RL::val(reload));
    hwreg::waitUntil(iwdg::SR::PVU::Clr);
    hwreg::waitUntil(iwdg::SR::RVU::Clr);
    hwreg::write(iwdg::KR::KEY::Refresh);   // reload the counter, registers locked again
}

/// Restarts the timeout. Call regularly from the main loop.
inline void feed(void)
{
    hwreg::write(detail::iwdg::KR::KEY::Refresh);
}

} // namespace Watchdog

#endif /* WATCHDOG_HPP_ */

/**
* @file     MyH5_Pwr.hpp
* @brief    Driver for power control.
*
*           Currently supports adjusting the VOSx level settings. Needed for
*           switching to higher operation frequencies.
*
* @author   Fki
* @date     16.03.2025
*
* @version  1.0 - Initial version.
* @version  1.1 - HwReg.
*/

#ifndef MYH5_PWR_HPP
#define MYH5_PWR_HPP

/*******************************************************************************
*     INCLUDED FILES
*******************************************************************************/

#include "HwReg/stm32h533/pwr.hpp"

namespace MyH5::Pwr{

using pwr = hw::pwr;

/// VOS3 (lowest power, reset value) .. VOS0 (highest frequency)
using VoltageLevel = pwr::VOSCR::VOS::E;

/**
 * Returns the voltage output scaling currently applied to VCore
 */
inline VoltageLevel getCurrentVOS(void)
{
    return static_cast<VoltageLevel>(pwr::VOSSR::ACTVOS::read());
}

namespace detail
{
/// Selects one level and waits until VCore has settled there.
template<VoltageLevel vl>
void applyVOS(bool raise)
{
    static constexpr auto applied = pwr::VOSSR::ACTVOS::is(static_cast<pwr::VOSSR::ACTVOS::E>(vl))
                                  | pwr::VOSSR::ACTVOSRDY::Set;
    hwreg::write(pwr::VOSCR::VOS::val(vl));
    if(raise)
    {
        // VOSRDY: VCore at or above the selected level (only valid when raising, RM0481 10.11.5)
        hwreg::waitUntil(pwr::VOSSR::VOSRDY::Set);
    }
    hwreg::waitUntil(applied);  // applied level is the selected one and VCore has settled
}

inline void stepTo(VoltageLevel vl, bool raise)
{
    switch(vl)
    {
        case VoltageLevel::VOS3: applyVOS<VoltageLevel::VOS3>(raise); break;
        case VoltageLevel::VOS2: applyVOS<VoltageLevel::VOS2>(raise); break;
        case VoltageLevel::VOS1: applyVOS<VoltageLevel::VOS1>(raise); break;
        case VoltageLevel::VOS0: applyVOS<VoltageLevel::VOS0>(raise); break;
    }
}
}

/**
 * Adjusts VCore to the selected VOS level. RM0481 10.4.4: intermediate levels
 * must be selected one after the other (e.g. VOS3 -> VOS2 -> VOS1 -> VOS0).
 * The order towards the system clock is up to the caller: raise VOS before
 * raising the clock, lower the clock before lowering VOS (RM0481 10.11.4).
 *
 * BLOCKING FUNCTION
 */
inline void setVOS(VoltageLevel vl)
{
    for(VoltageLevel cur = getCurrentVOS(); cur != vl; cur = getCurrentVOS())
    {
        const bool raise = vl > cur;
        const uint32_t c = static_cast<uint32_t>(cur);
        detail::stepTo(static_cast<VoltageLevel>(raise ? c + 1 : c - 1), raise);
    }
}
}

#endif //MYH5_PWR_HPP

// GENERATED FILE - DO NOT EDIT.
// Source: armv8m_core.svd (SVD version 1.0) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: SYSTICK - System timer (PM0264 4.4)

#ifndef HWREG_HW_SYSTICK_HPP_
#define HWREG_HW_SYSTICK_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Systick_enums
{
/// CSR.CLKSOURCE: Clock source: 0 = external reference clock, 1 = processor clock
enum class CSR_CLKSOURCE_E : uint32_t
{
    External = 0,
    Processor = 1,
};
} // namespace Systick_enums

template<uintptr_t Base>
struct Systick_
{
    /// SysTick control and status register (SYST_CSR)
    struct CSR : hwreg::Reg<Base + 0x000u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Counter enable
        struct ENABLE : hwreg::Field<CSR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ENABLE::val(true);
            static constexpr auto Clr = ENABLE::val(false);
        };

        /// SysTick exception request when counting down to 0
        struct TICKINT : hwreg::Field<CSR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TICKINT::val(true);
            static constexpr auto Clr = TICKINT::val(false);
        };

        /// Clock source: 0 = external reference clock, 1 = processor clock
        struct CLKSOURCE : hwreg::Field<CSR, 0x00000004u, Systick_enums::CSR_CLKSOURCE_E, hwreg::Access::ReadWrite>
        {
            using E = Systick_enums::CSR_CLKSOURCE_E;
            static constexpr auto External = CLKSOURCE::val(E::External);
            static constexpr auto Processor = CLKSOURCE::val(E::Processor);
        };

        /// 1 if the timer counted to 0 since the last read of this register (cleared by the read)
        struct COUNTFLAG : hwreg::Field<CSR, 0x00010000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = COUNTFLAG::is(true);
            static constexpr auto Clr = COUNTFLAG::is(false);
        };
    };

    /// SysTick reload value register (SYST_RVR)
    struct RVR : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Value loaded into SYST_CVR when the counter is enabled and when it reaches 0
        struct RELOAD : hwreg::Field<RVR, 0x00ffffffu, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 16777215>> {};
    };

    /// SysTick current value register (SYST_CVR)
    struct CVR : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Current counter value; a write of any value clears it and COUNTFLAG
        struct CURRENT : hwreg::Field<CVR, 0x00ffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// SysTick calibration value register (SYST_CALIB)
    struct CALIB : hwreg::Reg<Base + 0x00cu, 0xc0000000u, hwreg::Access::ReadOnly>
    {
        /// Reads as 0: calibration value not known
        struct TENMS : hwreg::Field<CALIB, 0x00ffffffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Reads as 1: 10 ms calibration value inexact
        struct SKEW : hwreg::Field<CALIB, 0x40000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SKEW::is(true);
            static constexpr auto Clr = SKEW::is(false);
        };

        /// Reads as 1: no separate reference clock indicated
        struct NOREF : hwreg::Field<CALIB, 0x80000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = NOREF::is(true);
            static constexpr auto Clr = NOREF::is(false);
        };
    };
};
} // namespace detail

/// SYSTICK: System timer (PM0264 4.4)
using systick = detail::Systick_<0xe000e010u>;

} // namespace hw

#endif /* HWREG_HW_SYSTICK_HPP_ */

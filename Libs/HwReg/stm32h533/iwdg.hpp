// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: IWDG - IWDG address block description

#ifndef HWREG_HW_IWDG_HPP_
#define HWREG_HW_IWDG_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Iwdg_enums
{
/// KR.KEY: Key value (write only, read 0x0000)
enum class KR_KEY_E : uint32_t
{
    Lock = 0,
    Unlock = 21845,
    Refresh = 43690,
    Start = 52428,
};

/// PR.PR: Prescaler divider
enum class PR_VALUE_E : uint32_t
{
    Div4 = 0,  ///< divider / 4
    Div8 = 1,  ///< divider / 8
    Div16 = 2,  ///< divider / 16
    Div32 = 3,  ///< divider / 32
    Div64 = 4,  ///< divider / 64
    Div128 = 5,  ///< divider / 128
    Div256 = 6,  ///< divider / 256
    Div512 = 7,  ///< divider / 512
    Div1024 = 8,
};
} // namespace Iwdg_enums

template<uintptr_t Base>
struct Iwdg_
{
    /// IWDG key register
    struct KR : hwreg::Reg<Base + 0x000u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// Key value (write only, read 0x0000)
        struct KEY : hwreg::Field<KR, 0x0000ffffu, Iwdg_enums::KR_KEY_E, hwreg::Access::WriteOnly>
        {
            using E = Iwdg_enums::KR_KEY_E;
            static constexpr auto Lock = KEY::val(E::Lock);
            static constexpr auto Unlock = KEY::val(E::Unlock);
            static constexpr auto Refresh = KEY::val(E::Refresh);
            static constexpr auto Start = KEY::val(E::Start);
        };
    };

    /// IWDG prescaler register
    struct PR : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Prescaler divider
        struct VALUE : hwreg::Field<PR, 0x0000000fu, Iwdg_enums::PR_VALUE_E, hwreg::Access::ReadWrite>
        {
            using E = Iwdg_enums::PR_VALUE_E;
            static constexpr auto Div4 = VALUE::val(E::Div4);
            static constexpr auto Div8 = VALUE::val(E::Div8);
            static constexpr auto Div16 = VALUE::val(E::Div16);
            static constexpr auto Div32 = VALUE::val(E::Div32);
            static constexpr auto Div64 = VALUE::val(E::Div64);
            static constexpr auto Div128 = VALUE::val(E::Div128);
            static constexpr auto Div256 = VALUE::val(E::Div256);
            static constexpr auto Div512 = VALUE::val(E::Div512);
            static constexpr auto Div1024 = VALUE::val(E::Div1024);
        };
    };

    /// IWDG reload register
    struct RLR : hwreg::Reg<Base + 0x008u, 0x00000fffu, hwreg::Access::ReadWrite>
    {
        /// Reload value of the down-counter (values below 2 are not recommended, RM0481 44.7.3)
        struct RL : hwreg::Field<RLR, 0x00000fffu, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<2, 4095>> {};
    };

    /// IWDG status register
    struct SR : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Watchdog prescaler value update
        struct PVU : hwreg::Field<SR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PVU::is(true);
            static constexpr auto Clr = PVU::is(false);
        };

        /// Watchdog counter reload value update
        struct RVU : hwreg::Field<SR, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = RVU::is(true);
            static constexpr auto Clr = RVU::is(false);
        };

        /// Watchdog counter window value update
        struct WVU : hwreg::Field<SR, 0x00000004u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WVU::is(true);
            static constexpr auto Clr = WVU::is(false);
        };

        /// Watchdog interrupt comparator value update
        struct EWU : hwreg::Field<SR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EWU::is(true);
            static constexpr auto Clr = EWU::is(false);
        };

        /// Watchdog enable status bit
        struct ONF : hwreg::Field<SR, 0x00000100u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = ONF::is(true);
            static constexpr auto Clr = ONF::is(false);
        };

        /// Watchdog early interrupt flag
        struct EWIF : hwreg::Field<SR, 0x00004000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EWIF::is(true);
            static constexpr auto Clr = EWIF::is(false);
        };
    };

    /// IWDG window register
    struct WINR : hwreg::Reg<Base + 0x010u, 0x00000fffu, hwreg::Access::ReadWrite>
    {
        /// Watchdog counter window value
        struct WIN : hwreg::Field<WINR, 0x00000fffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// IWDG early wake-up interrupt register
    struct EWCR : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Watchdog counter window value
        struct EWIT : hwreg::Field<EWCR, 0x00000fffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Watchdog early interrupt acknowledge
        struct EWIC : hwreg::Field<EWCR, 0x00004000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = EWIC::val(true);
            static constexpr auto Clr = EWIC::val(false);
        };

        /// Watchdog early interrupt enable
        struct EWIE : hwreg::Field<EWCR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EWIE::val(true);
            static constexpr auto Clr = EWIE::val(false);
        };
    };
};
} // namespace detail

/// IWDG: IWDG address block description
using iwdg = detail::Iwdg_<hwreg::secure ? 0x50003000u : 0x40003000u>;

} // namespace hw

#endif /* HWREG_HW_IWDG_HPP_ */

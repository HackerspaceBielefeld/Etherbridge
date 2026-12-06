// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: RNG - RNG address block description

#ifndef HWREG_HW_RNG_HPP_
#define HWREG_HW_RNG_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
template<uintptr_t Base>
struct Rng_
{
    /// RNG control register
    struct CR : hwreg::Reg<Base + 0x000u, 0x00800d00u, hwreg::Access::ReadWrite>
    {
        /// True random number generator enable
        struct RNGEN : hwreg::Field<CR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RNGEN::val(true);
            static constexpr auto Clr = RNGEN::val(false);
        };

        /// Interrupt enable
        struct IE : hwreg::Field<CR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IE::val(true);
            static constexpr auto Clr = IE::val(false);
        };

        /// Clock error detection
        struct CED : hwreg::Field<CR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CED::val(true);
            static constexpr auto Clr = CED::val(false);
        };

        /// Auto reset disable
        struct ARDIS : hwreg::Field<CR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ARDIS::val(true);
            static constexpr auto Clr = ARDIS::val(false);
        };

        /// RNG configuration 3
        struct RNG_CONFIG3 : hwreg::Field<CR, 0x00000f00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// NIST custom
        struct NISTC : hwreg::Field<CR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = NISTC::val(true);
            static constexpr auto Clr = NISTC::val(false);
        };

        /// RNG configuration 2
        struct RNG_CONFIG2 : hwreg::Field<CR, 0x0000e000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Clock divider factor
        ///   0x0: internal RNG clock after divider is similar to incoming RNG clock.
        ///   0x1: two RNG clock cycles per internal RNG clock.
        ///   0x2: 22 (= 4) RNG clock cycles per internal RNG clock.
        ///   0xf: 215 RNG clock cycles per internal clock (for example.
        struct CLKDIV : hwreg::Field<CR, 0x000f0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// RNG configuration 1
        struct RNG_CONFIG1 : hwreg::Field<CR, 0x03f00000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Conditioning soft reset
        struct CONDRST : hwreg::Field<CR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CONDRST::val(true);
            static constexpr auto Clr = CONDRST::val(false);
        };

        /// RNG Config lock
        struct CONFIGLOCK : hwreg::Field<CR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CONFIGLOCK::val(true);
            static constexpr auto Clr = CONFIGLOCK::val(false);
        };
    };

    /// RNG status register
    struct SR : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite, true, 0x00000060u>
    {
        /// Data ready
        struct DRDY : hwreg::Field<SR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = DRDY::is(true);
            static constexpr auto Clr = DRDY::is(false);
        };

        /// Clock error current status
        struct CECS : hwreg::Field<SR, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = CECS::is(true);
            static constexpr auto Clr = CECS::is(false);
        };

        /// Seed error current status
        struct SECS : hwreg::Field<SR, 0x00000004u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SECS::is(true);
            static constexpr auto Clr = SECS::is(false);
        };

        /// Clock error interrupt status
        struct CEIS : hwreg::Field<SR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CEIS::val(true);
            static constexpr auto Clr = CEIS::val(false);
        };

        /// Seed error interrupt status
        struct SEIS : hwreg::Field<SR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SEIS::val(true);
            static constexpr auto Clr = SEIS::val(false);
        };
    };

    /// RNG data register
    struct DR : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Random data
        struct RNDATA : hwreg::Field<DR, 0xffffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// RNG noise source control register
    struct NSCR : hwreg::Reg<Base + 0x00cu, 0x0003ffffu, hwreg::Access::ReadWrite>
    {
        /// Each bit drives one oscillator enable signal input of instance number 1, gated with the RNGEN bit in RNG_CR (set bit to enable the oscillator).
        struct EN_OSC1 : hwreg::Field<NSCR, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Each bit drives one oscillator enable signal input of instance number 2, gated with the RNGEN bit in RNG_CR (set bit to enable the oscillator).
        struct EN_OSC2 : hwreg::Field<NSCR, 0x00000038u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Each bit drives one oscillator enable signal input of instance number 3, gated with the RNGEN bit in RNG_CR (set bit to enable the oscillator).
        struct EN_OSC3 : hwreg::Field<NSCR, 0x000001c0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Each bit drives one oscillator enable signal input of instance number 4, gated with the RNGEN bit in RNG_CR (set bit to enable the oscillator).
        struct EN_OSC4 : hwreg::Field<NSCR, 0x00000e00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Each bit drives one oscillator enable signal input of instance number 5, gated with the RNGEN bit in RNG_CR (set bit to enable the oscillator).
        struct EN_OSC5 : hwreg::Field<NSCR, 0x00007000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Each bit drives one oscillator enable signal input of instance number 6, gated with the RNGEN bit in RNG_CR (set bit to enable the oscillator).
        struct EN_OSC6 : hwreg::Field<NSCR, 0x00038000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RNG health test control register
    struct HTCR : hwreg::Reg<Base + 0x010u, 0x000072acu, hwreg::Access::ReadWrite>
    {
        /// health test configuration
        struct HTCFG : hwreg::Field<HTCR, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };
};
} // namespace detail

/// RNG: RNG address block description
using rng = detail::Rng_<hwreg::secure ? 0x520c0800u : 0x420c0800u>;

} // namespace hw

#endif /* HWREG_HW_RNG_HPP_ */

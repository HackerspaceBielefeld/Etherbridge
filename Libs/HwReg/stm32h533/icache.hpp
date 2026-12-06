// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: ICACHE - ICACHE register block

#ifndef HWREG_HW_ICACHE_HPP_
#define HWREG_HW_ICACHE_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Icache_enums
{
/// CR.WAYSEL: Associativity, only writable with EN = 0 (reset: 2-way)
enum class CR_WAYSEL_E : uint32_t
{
    DirectMapped = 0,  ///< direct mapped cache (1-way cache)
    TwoWay = 1,  ///< n-way set associative cache (reset value)
};
} // namespace Icache_enums

template<uintptr_t Base>
struct Icache_
{
    /// ICACHE control register
    struct CR : hwreg::Reg<Base + 0x000u, 0x00000004u, hwreg::Access::ReadWrite>
    {
        /// enable
        struct EN : hwreg::Field<CR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EN::val(true);
            static constexpr auto Clr = EN::val(false);
        };

        /// cache invalidation
        struct CACHEINV : hwreg::Field<CR, 0x00000002u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CACHEINV::val(true);
            static constexpr auto Clr = CACHEINV::val(false);
        };

        /// Associativity, only writable with EN = 0 (reset: 2-way)
        struct WAYSEL : hwreg::Field<CR, 0x00000004u, Icache_enums::CR_WAYSEL_E, hwreg::Access::ReadWrite>
        {
            using E = Icache_enums::CR_WAYSEL_E;
            static constexpr auto DirectMapped = WAYSEL::val(E::DirectMapped);
            static constexpr auto TwoWay = WAYSEL::val(E::TwoWay);
        };

        /// hit monitor enable
        struct HITMEN : hwreg::Field<CR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HITMEN::val(true);
            static constexpr auto Clr = HITMEN::val(false);
        };

        /// miss monitor enable
        struct MISSMEN : hwreg::Field<CR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MISSMEN::val(true);
            static constexpr auto Clr = MISSMEN::val(false);
        };

        /// hit monitor reset
        struct HITMRST : hwreg::Field<CR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HITMRST::val(true);
            static constexpr auto Clr = HITMRST::val(false);
        };

        /// miss monitor reset
        struct MISSMRST : hwreg::Field<CR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MISSMRST::val(true);
            static constexpr auto Clr = MISSMRST::val(false);
        };
    };

    /// ICACHE status register
    struct SR : hwreg::Reg<Base + 0x004u, 0x00000001u, hwreg::Access::ReadOnly>
    {
        /// busy flag
        struct BUSYF : hwreg::Field<SR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BUSYF::is(true);
            static constexpr auto Clr = BUSYF::is(false);
        };

        /// busy end flag
        struct BSYENDF : hwreg::Field<SR, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BSYENDF::is(true);
            static constexpr auto Clr = BSYENDF::is(false);
        };

        /// cache error flag
        struct ERRF : hwreg::Field<SR, 0x00000004u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = ERRF::is(true);
            static constexpr auto Clr = ERRF::is(false);
        };
    };

    /// ICACHE interrupt enable register
    struct IER : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// interrupt enable on busy end
        struct BSYENDIE : hwreg::Field<IER, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BSYENDIE::val(true);
            static constexpr auto Clr = BSYENDIE::val(false);
        };

        /// interrupt enable on cache error
        struct ERRIE : hwreg::Field<IER, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ERRIE::val(true);
            static constexpr auto Clr = ERRIE::val(false);
        };
    };

    /// ICACHE flag clear register
    struct FCR : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// clear busy end flag
        struct CBSYENDF : hwreg::Field<FCR, 0x00000002u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CBSYENDF::val(true);
            static constexpr auto Clr = CBSYENDF::val(false);
        };

        /// clear cache error flag
        struct CERRF : hwreg::Field<FCR, 0x00000004u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CERRF::val(true);
            static constexpr auto Clr = CERRF::val(false);
        };
    };

    /// ICACHE hit monitor register
    struct HMONR : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// cache hit monitor counter
        struct HITMON : hwreg::Field<HMONR, 0xffffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// ICACHE miss monitor register
    struct MMONR : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// cache miss monitor counter
        struct MISSMON : hwreg::Field<MMONR, 0x0000ffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// ICACHE region 0 configuration register
    struct CRR0 : hwreg::Reg<Base + 0x020u, 0x00000200u, hwreg::Access::ReadWrite>
    {
        /// base address for region x
        struct BASEADDR : hwreg::Field<CRR0, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// size for region x
        ///   0x1: 2 Mbytes
        ///   0x2: 4 Mbytes
        ///   0x3: 8 Mbytes
        ///   0x4: 16 Mbytes
        ///   0x5: 32 Mbytes
        ///   0x6: 64 Mbytes
        ///   0x7: 128 Mbytes
        struct RSIZE : hwreg::Field<CRR0, 0x00000e00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// enable for region x
        struct REN : hwreg::Field<CRR0, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = REN::val(true);
            static constexpr auto Clr = REN::val(false);
        };

        /// remapped address for region x
        struct REMAPADDR : hwreg::Field<CRR0, 0x07ff0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// AHB cache master selection for region x
        struct MSTSEL : hwreg::Field<CRR0, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MSTSEL::val(true);
            static constexpr auto Clr = MSTSEL::val(false);
        };

        /// output burst type for region x
        struct HBURST : hwreg::Field<CRR0, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HBURST::val(true);
            static constexpr auto Clr = HBURST::val(false);
        };
    };

    /// ICACHE region 1 configuration register
    struct CRR1 : hwreg::Reg<Base + 0x024u, 0x00000200u, hwreg::Access::ReadWrite>
    {
        /// base address for region x
        struct BASEADDR : hwreg::Field<CRR1, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// size for region x
        ///   0x1: 2 Mbytes
        ///   0x2: 4 Mbytes
        ///   0x3: 8 Mbytes
        ///   0x4: 16 Mbytes
        ///   0x5: 32 Mbytes
        ///   0x6: 64 Mbytes
        ///   0x7: 128 Mbytes
        struct RSIZE : hwreg::Field<CRR1, 0x00000e00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// enable for region x
        struct REN : hwreg::Field<CRR1, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = REN::val(true);
            static constexpr auto Clr = REN::val(false);
        };

        /// remapped address for region x
        struct REMAPADDR : hwreg::Field<CRR1, 0x07ff0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// AHB cache master selection for region x
        struct MSTSEL : hwreg::Field<CRR1, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MSTSEL::val(true);
            static constexpr auto Clr = MSTSEL::val(false);
        };

        /// output burst type for region x
        struct HBURST : hwreg::Field<CRR1, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HBURST::val(true);
            static constexpr auto Clr = HBURST::val(false);
        };
    };

    /// ICACHE region 2 configuration register
    struct CRR2 : hwreg::Reg<Base + 0x028u, 0x00000200u, hwreg::Access::ReadWrite>
    {
        /// base address for region x
        struct BASEADDR : hwreg::Field<CRR2, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// size for region x
        ///   0x1: 2 Mbytes
        ///   0x2: 4 Mbytes
        ///   0x3: 8 Mbytes
        ///   0x4: 16 Mbytes
        ///   0x5: 32 Mbytes
        ///   0x6: 64 Mbytes
        ///   0x7: 128 Mbytes
        struct RSIZE : hwreg::Field<CRR2, 0x00000e00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// enable for region x
        struct REN : hwreg::Field<CRR2, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = REN::val(true);
            static constexpr auto Clr = REN::val(false);
        };

        /// remapped address for region x
        struct REMAPADDR : hwreg::Field<CRR2, 0x07ff0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// AHB cache master selection for region x
        struct MSTSEL : hwreg::Field<CRR2, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MSTSEL::val(true);
            static constexpr auto Clr = MSTSEL::val(false);
        };

        /// output burst type for region x
        struct HBURST : hwreg::Field<CRR2, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HBURST::val(true);
            static constexpr auto Clr = HBURST::val(false);
        };
    };

    /// ICACHE region 3 configuration register
    struct CRR3 : hwreg::Reg<Base + 0x02cu, 0x00000200u, hwreg::Access::ReadWrite>
    {
        /// base address for region x
        struct BASEADDR : hwreg::Field<CRR3, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// size for region x
        ///   0x1: 2 Mbytes
        ///   0x2: 4 Mbytes
        ///   0x3: 8 Mbytes
        ///   0x4: 16 Mbytes
        ///   0x5: 32 Mbytes
        ///   0x6: 64 Mbytes
        ///   0x7: 128 Mbytes
        struct RSIZE : hwreg::Field<CRR3, 0x00000e00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// enable for region x
        struct REN : hwreg::Field<CRR3, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = REN::val(true);
            static constexpr auto Clr = REN::val(false);
        };

        /// remapped address for region x
        struct REMAPADDR : hwreg::Field<CRR3, 0x07ff0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// AHB cache master selection for region x
        struct MSTSEL : hwreg::Field<CRR3, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MSTSEL::val(true);
            static constexpr auto Clr = MSTSEL::val(false);
        };

        /// output burst type for region x
        struct HBURST : hwreg::Field<CRR3, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HBURST::val(true);
            static constexpr auto Clr = HBURST::val(false);
        };
    };
};
} // namespace detail

/// ICACHE: ICACHE register block
using icache = detail::Icache_<hwreg::secure ? 0x50030400u : 0x40030400u>;

} // namespace hw

#endif /* HWREG_HW_ICACHE_HPP_ */

// GENERATED FILE - DO NOT EDIT.
// Source: armv8m_core.svd (SVD version 1.0) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: SCB - System control block (PM0264 4.3), only AIRCR and SHPR1..3

#ifndef HWREG_HW_SCB_HPP_
#define HWREG_HW_SCB_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Scb_enums
{
/// AIRCR.VECTKEY: Register key: write 0x05FA, otherwise the write is ignored; reads 0xFA05
enum class AIRCR_VECTKEY_E : uint32_t
{
    Key = 1530,
};
} // namespace Scb_enums

template<uintptr_t Base>
struct Scb_
{
    /// Application interrupt and reset control register
    struct AIRCR : hwreg::Reg<Base + 0x00cu, 0xfa050000u, hwreg::Access::ReadWrite>
    {
        /// Reserved for debug use, write 0
        struct VECTCLRACTIVE : hwreg::Field<AIRCR, 0x00000002u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = VECTCLRACTIVE::val(true);
            static constexpr auto Clr = VECTCLRACTIVE::val(false);
        };

        /// System reset request
        struct SYSRESETREQ : hwreg::Field<AIRCR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SYSRESETREQ::val(true);
            static constexpr auto Clr = SYSRESETREQ::val(false);
        };

        /// SYSRESETREQ only from the secure state
        struct SYSRESETREQS : hwreg::Field<AIRCR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SYSRESETREQS::val(true);
            static constexpr auto Clr = SYSRESETREQS::val(false);
        };

        /// Priority grouping: split of group priority and subpriority
        struct PRIGROUP : hwreg::Field<AIRCR, 0x00000700u, uint32_t, hwreg::Access::ReadWrite> {};

        /// BusFault, HardFault and NMI target the non-secure state
        struct BFHFNMINS : hwreg::Field<AIRCR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BFHFNMINS::val(true);
            static constexpr auto Clr = BFHFNMINS::val(false);
        };

        /// Prioritize secure exceptions
        struct PRIS : hwreg::Field<AIRCR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PRIS::val(true);
            static constexpr auto Clr = PRIS::val(false);
        };

        /// Data endianness, 0 = little endian
        struct ENDIANNESS : hwreg::Field<AIRCR, 0x00008000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = ENDIANNESS::is(true);
            static constexpr auto Clr = ENDIANNESS::is(false);
        };

        /// Register key: write 0x05FA, otherwise the write is ignored; reads 0xFA05
        struct VECTKEY : hwreg::Field<AIRCR, 0xffff0000u, Scb_enums::AIRCR_VECTKEY_E, hwreg::Access::ReadWrite>
        {
            using E = Scb_enums::AIRCR_VECTKEY_E;
            static constexpr auto Key = VECTKEY::val(E::Key);
        };
    };

    /// System handler priority register 1
    struct SHPR1 : hwreg::Reg<Base + 0x018u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// MemManage priority (bits [7:4])
        struct PRI_4 : hwreg::Field<SHPR1, 0x000000f0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// BusFault priority (bits [15:12])
        struct PRI_5 : hwreg::Field<SHPR1, 0x0000f000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// UsageFault priority (bits [23:20])
        struct PRI_6 : hwreg::Field<SHPR1, 0x00f00000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// SecureFault priority (bits [31:28])
        struct PRI_7 : hwreg::Field<SHPR1, 0xf0000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// System handler priority register 2
    struct SHPR2 : hwreg::Reg<Base + 0x01cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// SVCall priority (bits [31:28])
        struct PRI_11 : hwreg::Field<SHPR2, 0xf0000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// System handler priority register 3
    struct SHPR3 : hwreg::Reg<Base + 0x020u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// PendSV priority (bits [23:20])
        struct PRI_14 : hwreg::Field<SHPR3, 0x00f00000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// SysTick priority (bits [31:28])
        struct PRI_15 : hwreg::Field<SHPR3, 0xf0000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };
};
} // namespace detail

/// SCB: System control block (PM0264 4.3), only AIRCR and SHPR1..3
using scb = detail::Scb_<0xe000ed00u>;

} // namespace hw

#endif /* HWREG_HW_SCB_HPP_ */

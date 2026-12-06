// GENERATED FILE - DO NOT EDIT.
// Source: armv8m_core.svd (SVD version 1.0) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: NVIC - Nested vectored interrupt controller (PM0264 4.2)

#ifndef HWREG_HW_NVIC_HPP_
#define HWREG_HW_NVIC_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
template<uintptr_t Base>
struct Nvic_
{
    /// NVIC_ISER0: interrupts 0..31
    struct ISER0 : hwreg::Reg<Base + 0x000u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt set-enable: write 1 enables, read 1 = enabled; bit m = interrupt 0 + m
        struct SETENA : hwreg::Field<ISER0, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ISER1: interrupts 32..63
    struct ISER1 : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt set-enable: write 1 enables, read 1 = enabled; bit m = interrupt 32 + m
        struct SETENA : hwreg::Field<ISER1, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ISER2: interrupts 64..95
    struct ISER2 : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt set-enable: write 1 enables, read 1 = enabled; bit m = interrupt 64 + m
        struct SETENA : hwreg::Field<ISER2, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ISER3: interrupts 96..127
    struct ISER3 : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt set-enable: write 1 enables, read 1 = enabled; bit m = interrupt 96 + m
        struct SETENA : hwreg::Field<ISER3, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ISER4: interrupts 128..159
    struct ISER4 : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt set-enable: write 1 enables, read 1 = enabled; bit m = interrupt 128 + m
        struct SETENA : hwreg::Field<ISER4, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ICER0: interrupts 0..31
    struct ICER0 : hwreg::Reg<Base + 0x080u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt clear-enable: write 1 disables, read 1 = enabled; bit m = interrupt 0 + m
        struct CLRENA : hwreg::Field<ICER0, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ICER1: interrupts 32..63
    struct ICER1 : hwreg::Reg<Base + 0x084u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt clear-enable: write 1 disables, read 1 = enabled; bit m = interrupt 32 + m
        struct CLRENA : hwreg::Field<ICER1, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ICER2: interrupts 64..95
    struct ICER2 : hwreg::Reg<Base + 0x088u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt clear-enable: write 1 disables, read 1 = enabled; bit m = interrupt 64 + m
        struct CLRENA : hwreg::Field<ICER2, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ICER3: interrupts 96..127
    struct ICER3 : hwreg::Reg<Base + 0x08cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt clear-enable: write 1 disables, read 1 = enabled; bit m = interrupt 96 + m
        struct CLRENA : hwreg::Field<ICER3, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ICER4: interrupts 128..159
    struct ICER4 : hwreg::Reg<Base + 0x090u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt clear-enable: write 1 disables, read 1 = enabled; bit m = interrupt 128 + m
        struct CLRENA : hwreg::Field<ICER4, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ISPR0: interrupts 0..31
    struct ISPR0 : hwreg::Reg<Base + 0x100u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt set-pending: write 1 pends, read 1 = pending; bit m = interrupt 0 + m
        struct SETPEND : hwreg::Field<ISPR0, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ISPR1: interrupts 32..63
    struct ISPR1 : hwreg::Reg<Base + 0x104u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt set-pending: write 1 pends, read 1 = pending; bit m = interrupt 32 + m
        struct SETPEND : hwreg::Field<ISPR1, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ISPR2: interrupts 64..95
    struct ISPR2 : hwreg::Reg<Base + 0x108u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt set-pending: write 1 pends, read 1 = pending; bit m = interrupt 64 + m
        struct SETPEND : hwreg::Field<ISPR2, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ISPR3: interrupts 96..127
    struct ISPR3 : hwreg::Reg<Base + 0x10cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt set-pending: write 1 pends, read 1 = pending; bit m = interrupt 96 + m
        struct SETPEND : hwreg::Field<ISPR3, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ISPR4: interrupts 128..159
    struct ISPR4 : hwreg::Reg<Base + 0x110u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt set-pending: write 1 pends, read 1 = pending; bit m = interrupt 128 + m
        struct SETPEND : hwreg::Field<ISPR4, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ICPR0: interrupts 0..31
    struct ICPR0 : hwreg::Reg<Base + 0x180u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt clear-pending: write 1 clears, read 1 = pending; bit m = interrupt 0 + m
        struct CLRPEND : hwreg::Field<ICPR0, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ICPR1: interrupts 32..63
    struct ICPR1 : hwreg::Reg<Base + 0x184u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt clear-pending: write 1 clears, read 1 = pending; bit m = interrupt 32 + m
        struct CLRPEND : hwreg::Field<ICPR1, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ICPR2: interrupts 64..95
    struct ICPR2 : hwreg::Reg<Base + 0x188u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt clear-pending: write 1 clears, read 1 = pending; bit m = interrupt 64 + m
        struct CLRPEND : hwreg::Field<ICPR2, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ICPR3: interrupts 96..127
    struct ICPR3 : hwreg::Reg<Base + 0x18cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt clear-pending: write 1 clears, read 1 = pending; bit m = interrupt 96 + m
        struct CLRPEND : hwreg::Field<ICPR3, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_ICPR4: interrupts 128..159
    struct ICPR4 : hwreg::Reg<Base + 0x190u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Interrupt clear-pending: write 1 clears, read 1 = pending; bit m = interrupt 128 + m
        struct CLRPEND : hwreg::Field<ICPR4, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// NVIC_IPR0: priorities of interrupts 0..3
    struct IPR0 : hwreg::Reg<Base + 0x300u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 0 (PRI_0[7:4], bits [3:0] not implemented), 0 = highest [index 0..3]
        struct PRI : hwreg::IndexedField<IPR0, 0x000000f0u, 8, 4, 0, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR0, (0x000000f0u << (I * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 3, "IPR0.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR1: priorities of interrupts 4..7
    struct IPR1 : hwreg::Reg<Base + 0x304u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 4 (PRI_4[7:4], bits [3:0] not implemented), 0 = highest [index 4..7]
        struct PRI : hwreg::IndexedField<IPR1, 0x000000f0u, 8, 4, 4, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR1, (0x000000f0u << ((I - 4) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 4 && I <= 7, "IPR1.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR2: priorities of interrupts 8..11
    struct IPR2 : hwreg::Reg<Base + 0x308u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 8 (PRI_8[7:4], bits [3:0] not implemented), 0 = highest [index 8..11]
        struct PRI : hwreg::IndexedField<IPR2, 0x000000f0u, 8, 4, 8, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR2, (0x000000f0u << ((I - 8) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 8 && I <= 11, "IPR2.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR3: priorities of interrupts 12..15
    struct IPR3 : hwreg::Reg<Base + 0x30cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 12 (PRI_12[7:4], bits [3:0] not implemented), 0 = highest [index 12..15]
        struct PRI : hwreg::IndexedField<IPR3, 0x000000f0u, 8, 4, 12, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR3, (0x000000f0u << ((I - 12) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 12 && I <= 15, "IPR3.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR4: priorities of interrupts 16..19
    struct IPR4 : hwreg::Reg<Base + 0x310u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 16 (PRI_16[7:4], bits [3:0] not implemented), 0 = highest [index 16..19]
        struct PRI : hwreg::IndexedField<IPR4, 0x000000f0u, 8, 4, 16, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR4, (0x000000f0u << ((I - 16) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 16 && I <= 19, "IPR4.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR5: priorities of interrupts 20..23
    struct IPR5 : hwreg::Reg<Base + 0x314u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 20 (PRI_20[7:4], bits [3:0] not implemented), 0 = highest [index 20..23]
        struct PRI : hwreg::IndexedField<IPR5, 0x000000f0u, 8, 4, 20, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR5, (0x000000f0u << ((I - 20) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 20 && I <= 23, "IPR5.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR6: priorities of interrupts 24..27
    struct IPR6 : hwreg::Reg<Base + 0x318u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 24 (PRI_24[7:4], bits [3:0] not implemented), 0 = highest [index 24..27]
        struct PRI : hwreg::IndexedField<IPR6, 0x000000f0u, 8, 4, 24, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR6, (0x000000f0u << ((I - 24) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 24 && I <= 27, "IPR6.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR7: priorities of interrupts 28..31
    struct IPR7 : hwreg::Reg<Base + 0x31cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 28 (PRI_28[7:4], bits [3:0] not implemented), 0 = highest [index 28..31]
        struct PRI : hwreg::IndexedField<IPR7, 0x000000f0u, 8, 4, 28, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR7, (0x000000f0u << ((I - 28) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 28 && I <= 31, "IPR7.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR8: priorities of interrupts 32..35
    struct IPR8 : hwreg::Reg<Base + 0x320u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 32 (PRI_32[7:4], bits [3:0] not implemented), 0 = highest [index 32..35]
        struct PRI : hwreg::IndexedField<IPR8, 0x000000f0u, 8, 4, 32, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR8, (0x000000f0u << ((I - 32) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 32 && I <= 35, "IPR8.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR9: priorities of interrupts 36..39
    struct IPR9 : hwreg::Reg<Base + 0x324u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 36 (PRI_36[7:4], bits [3:0] not implemented), 0 = highest [index 36..39]
        struct PRI : hwreg::IndexedField<IPR9, 0x000000f0u, 8, 4, 36, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR9, (0x000000f0u << ((I - 36) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 36 && I <= 39, "IPR9.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR10: priorities of interrupts 40..43
    struct IPR10 : hwreg::Reg<Base + 0x328u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 40 (PRI_40[7:4], bits [3:0] not implemented), 0 = highest [index 40..43]
        struct PRI : hwreg::IndexedField<IPR10, 0x000000f0u, 8, 4, 40, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR10, (0x000000f0u << ((I - 40) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 40 && I <= 43, "IPR10.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR11: priorities of interrupts 44..47
    struct IPR11 : hwreg::Reg<Base + 0x32cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 44 (PRI_44[7:4], bits [3:0] not implemented), 0 = highest [index 44..47]
        struct PRI : hwreg::IndexedField<IPR11, 0x000000f0u, 8, 4, 44, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR11, (0x000000f0u << ((I - 44) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 44 && I <= 47, "IPR11.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR12: priorities of interrupts 48..51
    struct IPR12 : hwreg::Reg<Base + 0x330u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 48 (PRI_48[7:4], bits [3:0] not implemented), 0 = highest [index 48..51]
        struct PRI : hwreg::IndexedField<IPR12, 0x000000f0u, 8, 4, 48, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR12, (0x000000f0u << ((I - 48) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 48 && I <= 51, "IPR12.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR13: priorities of interrupts 52..55
    struct IPR13 : hwreg::Reg<Base + 0x334u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 52 (PRI_52[7:4], bits [3:0] not implemented), 0 = highest [index 52..55]
        struct PRI : hwreg::IndexedField<IPR13, 0x000000f0u, 8, 4, 52, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR13, (0x000000f0u << ((I - 52) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 52 && I <= 55, "IPR13.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR14: priorities of interrupts 56..59
    struct IPR14 : hwreg::Reg<Base + 0x338u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 56 (PRI_56[7:4], bits [3:0] not implemented), 0 = highest [index 56..59]
        struct PRI : hwreg::IndexedField<IPR14, 0x000000f0u, 8, 4, 56, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR14, (0x000000f0u << ((I - 56) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 56 && I <= 59, "IPR14.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR15: priorities of interrupts 60..63
    struct IPR15 : hwreg::Reg<Base + 0x33cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 60 (PRI_60[7:4], bits [3:0] not implemented), 0 = highest [index 60..63]
        struct PRI : hwreg::IndexedField<IPR15, 0x000000f0u, 8, 4, 60, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR15, (0x000000f0u << ((I - 60) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 60 && I <= 63, "IPR15.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR16: priorities of interrupts 64..67
    struct IPR16 : hwreg::Reg<Base + 0x340u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 64 (PRI_64[7:4], bits [3:0] not implemented), 0 = highest [index 64..67]
        struct PRI : hwreg::IndexedField<IPR16, 0x000000f0u, 8, 4, 64, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR16, (0x000000f0u << ((I - 64) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 64 && I <= 67, "IPR16.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR17: priorities of interrupts 68..71
    struct IPR17 : hwreg::Reg<Base + 0x344u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 68 (PRI_68[7:4], bits [3:0] not implemented), 0 = highest [index 68..71]
        struct PRI : hwreg::IndexedField<IPR17, 0x000000f0u, 8, 4, 68, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR17, (0x000000f0u << ((I - 68) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 68 && I <= 71, "IPR17.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR18: priorities of interrupts 72..75
    struct IPR18 : hwreg::Reg<Base + 0x348u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 72 (PRI_72[7:4], bits [3:0] not implemented), 0 = highest [index 72..75]
        struct PRI : hwreg::IndexedField<IPR18, 0x000000f0u, 8, 4, 72, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR18, (0x000000f0u << ((I - 72) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 72 && I <= 75, "IPR18.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR19: priorities of interrupts 76..79
    struct IPR19 : hwreg::Reg<Base + 0x34cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 76 (PRI_76[7:4], bits [3:0] not implemented), 0 = highest [index 76..79]
        struct PRI : hwreg::IndexedField<IPR19, 0x000000f0u, 8, 4, 76, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR19, (0x000000f0u << ((I - 76) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 76 && I <= 79, "IPR19.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR20: priorities of interrupts 80..83
    struct IPR20 : hwreg::Reg<Base + 0x350u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 80 (PRI_80[7:4], bits [3:0] not implemented), 0 = highest [index 80..83]
        struct PRI : hwreg::IndexedField<IPR20, 0x000000f0u, 8, 4, 80, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR20, (0x000000f0u << ((I - 80) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 80 && I <= 83, "IPR20.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR21: priorities of interrupts 84..87
    struct IPR21 : hwreg::Reg<Base + 0x354u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 84 (PRI_84[7:4], bits [3:0] not implemented), 0 = highest [index 84..87]
        struct PRI : hwreg::IndexedField<IPR21, 0x000000f0u, 8, 4, 84, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR21, (0x000000f0u << ((I - 84) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 84 && I <= 87, "IPR21.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR22: priorities of interrupts 88..91
    struct IPR22 : hwreg::Reg<Base + 0x358u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 88 (PRI_88[7:4], bits [3:0] not implemented), 0 = highest [index 88..91]
        struct PRI : hwreg::IndexedField<IPR22, 0x000000f0u, 8, 4, 88, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR22, (0x000000f0u << ((I - 88) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 88 && I <= 91, "IPR22.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR23: priorities of interrupts 92..95
    struct IPR23 : hwreg::Reg<Base + 0x35cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 92 (PRI_92[7:4], bits [3:0] not implemented), 0 = highest [index 92..95]
        struct PRI : hwreg::IndexedField<IPR23, 0x000000f0u, 8, 4, 92, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR23, (0x000000f0u << ((I - 92) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 92 && I <= 95, "IPR23.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR24: priorities of interrupts 96..99
    struct IPR24 : hwreg::Reg<Base + 0x360u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 96 (PRI_96[7:4], bits [3:0] not implemented), 0 = highest [index 96..99]
        struct PRI : hwreg::IndexedField<IPR24, 0x000000f0u, 8, 4, 96, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR24, (0x000000f0u << ((I - 96) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 96 && I <= 99, "IPR24.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR25: priorities of interrupts 100..103
    struct IPR25 : hwreg::Reg<Base + 0x364u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 100 (PRI_100[7:4], bits [3:0] not implemented), 0 = highest [index 100..103]
        struct PRI : hwreg::IndexedField<IPR25, 0x000000f0u, 8, 4, 100, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR25, (0x000000f0u << ((I - 100) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 100 && I <= 103, "IPR25.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR26: priorities of interrupts 104..107
    struct IPR26 : hwreg::Reg<Base + 0x368u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 104 (PRI_104[7:4], bits [3:0] not implemented), 0 = highest [index 104..107]
        struct PRI : hwreg::IndexedField<IPR26, 0x000000f0u, 8, 4, 104, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR26, (0x000000f0u << ((I - 104) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 104 && I <= 107, "IPR26.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR27: priorities of interrupts 108..111
    struct IPR27 : hwreg::Reg<Base + 0x36cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 108 (PRI_108[7:4], bits [3:0] not implemented), 0 = highest [index 108..111]
        struct PRI : hwreg::IndexedField<IPR27, 0x000000f0u, 8, 4, 108, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR27, (0x000000f0u << ((I - 108) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 108 && I <= 111, "IPR27.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR28: priorities of interrupts 112..115
    struct IPR28 : hwreg::Reg<Base + 0x370u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 112 (PRI_112[7:4], bits [3:0] not implemented), 0 = highest [index 112..115]
        struct PRI : hwreg::IndexedField<IPR28, 0x000000f0u, 8, 4, 112, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR28, (0x000000f0u << ((I - 112) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 112 && I <= 115, "IPR28.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR29: priorities of interrupts 116..119
    struct IPR29 : hwreg::Reg<Base + 0x374u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 116 (PRI_116[7:4], bits [3:0] not implemented), 0 = highest [index 116..119]
        struct PRI : hwreg::IndexedField<IPR29, 0x000000f0u, 8, 4, 116, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR29, (0x000000f0u << ((I - 116) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 116 && I <= 119, "IPR29.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR30: priorities of interrupts 120..123
    struct IPR30 : hwreg::Reg<Base + 0x378u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 120 (PRI_120[7:4], bits [3:0] not implemented), 0 = highest [index 120..123]
        struct PRI : hwreg::IndexedField<IPR30, 0x000000f0u, 8, 4, 120, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR30, (0x000000f0u << ((I - 120) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 120 && I <= 123, "IPR30.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR31: priorities of interrupts 124..127
    struct IPR31 : hwreg::Reg<Base + 0x37cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 124 (PRI_124[7:4], bits [3:0] not implemented), 0 = highest [index 124..127]
        struct PRI : hwreg::IndexedField<IPR31, 0x000000f0u, 8, 4, 124, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR31, (0x000000f0u << ((I - 124) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 124 && I <= 127, "IPR31.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR32: priorities of interrupts 128..131
    struct IPR32 : hwreg::Reg<Base + 0x380u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 128 (PRI_128[7:4], bits [3:0] not implemented), 0 = highest [index 128..131]
        struct PRI : hwreg::IndexedField<IPR32, 0x000000f0u, 8, 4, 128, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR32, (0x000000f0u << ((I - 128) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 128 && I <= 131, "IPR32.PRI: index out of range");
            };
        };
    };

    /// NVIC_IPR33: priorities of interrupts 132..135
    struct IPR33 : hwreg::Reg<Base + 0x384u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Priority of interrupt 132 (PRI_132[7:4], bits [3:0] not implemented), 0 = highest [index 132..135]
        struct PRI : hwreg::IndexedField<IPR33, 0x000000f0u, 8, 4, 132, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IPR33, (0x000000f0u << ((I - 132) * 8)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 132 && I <= 135, "IPR33.PRI: index out of range");
            };
        };
    };
};
} // namespace detail

/// NVIC: Nested vectored interrupt controller (PM0264 4.2)
using nvic = detail::Nvic_<0xe000e100u>;

} // namespace hw

#endif /* HWREG_HW_NVIC_HPP_ */

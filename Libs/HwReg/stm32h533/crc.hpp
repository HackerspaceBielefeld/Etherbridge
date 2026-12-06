// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: CRC - CRC address block description

#ifndef HWREG_HW_CRC_HPP_
#define HWREG_HW_CRC_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Crc_enums
{
/// CR.POLYSIZE: Polynomial size
enum class CR_POLYSIZE_E : uint32_t
{
    Bits32 = 0,  ///< 32 bit polynomial
    Bits16 = 1,  ///< 16 bit polynomial
    Bits8 = 2,  ///< 8 bit polynomial
    Bits7 = 3,  ///< 7 bit polynomial
};

/// CR.REV_IN: Reverse input data
enum class CR_REV_IN_E : uint32_t
{
    None = 0,  ///< Bit order not affected
    Byte = 1,  ///< Bit reversal done by byte
    HalfWord = 2,  ///< Bit reversal done by half-word
    Word = 3,  ///< Bit reversal done by word
};

/// CR.REV_OUT: Reverse output data
enum class CR_REV_OUT_E : uint32_t
{
    Normal = 0,  ///< Bit order not affected
    Reversed = 1,  ///< Bit-reversed output format
};
} // namespace Crc_enums

template<uintptr_t Base>
struct Crc_
{
    /// CRC data register
    struct DR : hwreg::Reg<Base + 0x000u, 0xffffffffu, hwreg::Access::ReadWrite>
    {
        /// Data register bits
        struct VALUE : hwreg::Field<DR, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// CRC independent data register
    struct IDR : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// General-purpose 32-bit data register bits
        struct VALUE : hwreg::Field<IDR, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// CRC control register
    struct CR : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Loads CRC_INIT into CRC_DR; set only, cleared by hardware
        struct RESET : hwreg::Field<CR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RESET::val(true);
            static constexpr auto Clr = RESET::val(false);
        };

        /// Polynomial size
        struct POLYSIZE : hwreg::Field<CR, 0x00000018u, Crc_enums::CR_POLYSIZE_E, hwreg::Access::ReadWrite>
        {
            using E = Crc_enums::CR_POLYSIZE_E;
            static constexpr auto Bits32 = POLYSIZE::val(E::Bits32);
            static constexpr auto Bits16 = POLYSIZE::val(E::Bits16);
            static constexpr auto Bits8 = POLYSIZE::val(E::Bits8);
            static constexpr auto Bits7 = POLYSIZE::val(E::Bits7);
        };

        /// Reverse input data
        struct REV_IN : hwreg::Field<CR, 0x00000060u, Crc_enums::CR_REV_IN_E, hwreg::Access::ReadWrite>
        {
            using E = Crc_enums::CR_REV_IN_E;
            static constexpr auto None = REV_IN::val(E::None);
            static constexpr auto Byte = REV_IN::val(E::Byte);
            static constexpr auto HalfWord = REV_IN::val(E::HalfWord);
            static constexpr auto Word = REV_IN::val(E::Word);
        };

        /// Reverse output data
        struct REV_OUT : hwreg::Field<CR, 0x00000080u, Crc_enums::CR_REV_OUT_E, hwreg::Access::ReadWrite>
        {
            using E = Crc_enums::CR_REV_OUT_E;
            static constexpr auto Normal = REV_OUT::val(E::Normal);
            static constexpr auto Reversed = REV_OUT::val(E::Reversed);
        };
    };

    /// CRC initial value
    struct INIT : hwreg::Reg<Base + 0x010u, 0xffffffffu, hwreg::Access::ReadWrite>
    {
        /// Programmable initial CRC value
        struct CRC_INIT : hwreg::Field<INIT, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// CRC polynomial
    struct POL : hwreg::Reg<Base + 0x014u, 0x04c11db7u, hwreg::Access::ReadWrite>
    {
        /// Programmable polynomial
        struct VALUE : hwreg::Field<POL, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };
};
} // namespace detail

/// CRC: CRC address block description
using crc = detail::Crc_<hwreg::secure ? 0x50023000u : 0x40023000u>;

} // namespace hw

#endif /* HWREG_HW_CRC_HPP_ */

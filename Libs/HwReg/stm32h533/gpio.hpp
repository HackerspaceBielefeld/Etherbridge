// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: GPIOA, GPIOB, GPIOC, GPIOD, GPIOE, GPIOF, GPIOG, GPIOH - GPIOA address block description

#ifndef HWREG_HW_GPIO_HPP_
#define HWREG_HW_GPIO_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Gpio_enums
{
/// MODER.MODE: Port x configuration I/O pin y [index 0..15]
enum class MODER_MODE_E : uint32_t
{
    Input = 0,  ///< Input mode
    Output = 1,  ///< General purpose output mode
    Alternate = 2,  ///< Alternate function mode
    Analog = 3,  ///< Analog mode (reset state)
};

/// OTYPER.OT: Port x configuration I/O pin y [index 0..15]
enum class OTYPER_OT_E : uint32_t
{
    PushPull = 0,  ///< Output push-pull (reset state)
    OpenDrain = 1,  ///< Output open-drain
};

/// OSPEEDR.OSPEED: Port x configuration I/O pin y [index 0..15]
enum class OSPEEDR_OSPEED_E : uint32_t
{
    Low = 0,  ///< Low speed
    Medium = 1,  ///< Medium speed
    High = 2,  ///< High speed
    VeryHigh = 3,  ///< Very-high speed
};

/// PUPDR.PUPD: Port x configuration I/O pin y [index 0..15]
enum class PUPDR_PUPD_E : uint32_t
{
    None = 0,  ///< No pull-up, pull-down
    PullUp = 1,  ///< Pull-up
    PullDown = 2,  ///< Pull-down
};
} // namespace Gpio_enums

template<uintptr_t Base, uint32_t ResetMODER, uint32_t ResetOSPEEDR, uint32_t ResetPUPDR>
struct Gpio_
{
    /// GPIO port mode register
    struct MODER : hwreg::Reg<Base + 0x000u, ResetMODER, hwreg::Access::ReadWrite>
    {
        /// Port x configuration I/O pin y [index 0..15]
        struct MODE : hwreg::IndexedField<MODER, 0x00000003u, 2, 16, 0, Gpio_enums::MODER_MODE_E, hwreg::Access::ReadWrite>
        {
            using E = Gpio_enums::MODER_MODE_E;
            template<uint8_t I>
            struct at : hwreg::Field<MODER, (0x00000003u << (I * 2)), Gpio_enums::MODER_MODE_E, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 15, "MODER.MODE: index out of range");
                static constexpr auto Input = at::val(E::Input);
                static constexpr auto Output = at::val(E::Output);
                static constexpr auto Alternate = at::val(E::Alternate);
                static constexpr auto Analog = at::val(E::Analog);
            };
        };
    };

    /// GPIO port output type register
    struct OTYPER : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Port x configuration I/O pin y [index 0..15]
        struct OT : hwreg::IndexedField<OTYPER, 0x00000001u, 1, 16, 0, Gpio_enums::OTYPER_OT_E, hwreg::Access::ReadWrite>
        {
            using E = Gpio_enums::OTYPER_OT_E;
            template<uint8_t I>
            struct at : hwreg::Field<OTYPER, (0x00000001u << (I * 1)), Gpio_enums::OTYPER_OT_E, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 15, "OTYPER.OT: index out of range");
                static constexpr auto PushPull = at::val(E::PushPull);
                static constexpr auto OpenDrain = at::val(E::OpenDrain);
            };
        };
    };

    /// GPIO port output speed register
    struct OSPEEDR : hwreg::Reg<Base + 0x008u, ResetOSPEEDR, hwreg::Access::ReadWrite>
    {
        /// Port x configuration I/O pin y [index 0..15]
        struct OSPEED : hwreg::IndexedField<OSPEEDR, 0x00000003u, 2, 16, 0, Gpio_enums::OSPEEDR_OSPEED_E, hwreg::Access::ReadWrite>
        {
            using E = Gpio_enums::OSPEEDR_OSPEED_E;
            template<uint8_t I>
            struct at : hwreg::Field<OSPEEDR, (0x00000003u << (I * 2)), Gpio_enums::OSPEEDR_OSPEED_E, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 15, "OSPEEDR.OSPEED: index out of range");
                static constexpr auto Low = at::val(E::Low);
                static constexpr auto Medium = at::val(E::Medium);
                static constexpr auto High = at::val(E::High);
                static constexpr auto VeryHigh = at::val(E::VeryHigh);
            };
        };
    };

    /// GPIO port pull-up/pull-down register
    struct PUPDR : hwreg::Reg<Base + 0x00cu, ResetPUPDR, hwreg::Access::ReadWrite>
    {
        /// Port x configuration I/O pin y [index 0..15]
        struct PUPD : hwreg::IndexedField<PUPDR, 0x00000003u, 2, 16, 0, Gpio_enums::PUPDR_PUPD_E, hwreg::Access::ReadWrite>
        {
            using E = Gpio_enums::PUPDR_PUPD_E;
            template<uint8_t I>
            struct at : hwreg::Field<PUPDR, (0x00000003u << (I * 2)), Gpio_enums::PUPDR_PUPD_E, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 15, "PUPDR.PUPD: index out of range");
                static constexpr auto None = at::val(E::None);
                static constexpr auto PullUp = at::val(E::PullUp);
                static constexpr auto PullDown = at::val(E::PullDown);
            };
        };
    };

    /// GPIO port input data register
    struct IDR : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Port x input data I/O pin y [index 0..15]
        struct ID : hwreg::IndexedField<IDR, 0x00000001u, 1, 16, 0, bool, hwreg::Access::ReadOnly>
        {
            template<uint8_t I>
            struct at : hwreg::Field<IDR, (0x00000001u << (I * 1)), bool, hwreg::Access::ReadOnly>
            {
                static_assert(I <= 15, "IDR.ID: index out of range");
                static constexpr auto Set = at::is(true);
                static constexpr auto Clr = at::is(false);
            };
        };
    };

    /// GPIO port output data register
    struct ODR : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Port output data I/O pin y [index 0..15]
        struct OD : hwreg::IndexedField<ODR, 0x00000001u, 1, 16, 0, bool, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<ODR, (0x00000001u << (I * 1)), bool, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 15, "ODR.OD: index out of range");
                static constexpr auto Set = at::val(true);
                static constexpr auto Clr = at::val(false);
            };
        };
    };

    /// GPIO port bit set/reset register
    struct BSRR : hwreg::Reg<Base + 0x018u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// Port x set I/O pin y [index 0..15]
        struct BS : hwreg::IndexedField<BSRR, 0x00000001u, 1, 16, 0, bool, hwreg::Access::WriteOnly>
        {
            template<uint8_t I>
            struct at : hwreg::Field<BSRR, (0x00000001u << (I * 1)), bool, hwreg::Access::WriteOnly>
            {
                static_assert(I <= 15, "BSRR.BS: index out of range");
                static constexpr auto Set = at::val(true);
                static constexpr auto Clr = at::val(false);
            };
        };

        /// Port x reset I/O pin y [index 0..15]
        struct BR : hwreg::IndexedField<BSRR, 0x00010000u, 1, 16, 0, bool, hwreg::Access::WriteOnly>
        {
            template<uint8_t I>
            struct at : hwreg::Field<BSRR, (0x00010000u << (I * 1)), bool, hwreg::Access::WriteOnly>
            {
                static_assert(I <= 15, "BSRR.BR: index out of range");
                static constexpr auto Set = at::val(true);
                static constexpr auto Clr = at::val(false);
            };
        };
    };

    /// GPIO port configuration lock register
    struct LCKR : hwreg::Reg<Base + 0x01cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Port x lock I/O pin y [index 0..15]
        struct LCK : hwreg::IndexedField<LCKR, 0x00000001u, 1, 16, 0, bool, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<LCKR, (0x00000001u << (I * 1)), bool, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 15, "LCKR.LCK: index out of range");
                static constexpr auto Set = at::val(true);
                static constexpr auto Clr = at::val(false);
            };
        };

        /// Lock key
        struct LCKK : hwreg::Field<LCKR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LCKK::val(true);
            static constexpr auto Clr = LCKK::val(false);
        };
    };

    /// GPIO alternate function low register
    struct AFRL : hwreg::Reg<Base + 0x020u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Alternate function AF0..AF15 of the pin (see datasheet, alternate function table) [index 0..7]
        struct AFSEL : hwreg::IndexedField<AFRL, 0x0000000fu, 4, 8, 0, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<AFRL, (0x0000000fu << (I * 4)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 7, "AFRL.AFSEL: index out of range");
            };
        };
    };

    /// GPIO alternate function high register
    struct AFRH : hwreg::Reg<Base + 0x024u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Alternate function AF0..AF15 of the pin (see datasheet, alternate function table) [index 8..15]
        struct AFSEL : hwreg::IndexedField<AFRH, 0x0000000fu, 4, 8, 8, uint32_t, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<AFRH, (0x0000000fu << ((I - 8) * 4)), uint32_t, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 8 && I <= 15, "AFRH.AFSEL: index out of range");
            };
        };
    };

    /// GPIO port bit reset register
    struct BRR : hwreg::Reg<Base + 0x028u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// Port x reset IO pin y [index 0..15]
        struct BR : hwreg::IndexedField<BRR, 0x00000001u, 1, 16, 0, bool, hwreg::Access::WriteOnly>
        {
            template<uint8_t I>
            struct at : hwreg::Field<BRR, (0x00000001u << (I * 1)), bool, hwreg::Access::WriteOnly>
            {
                static_assert(I <= 15, "BRR.BR: index out of range");
                static constexpr auto Set = at::val(true);
                static constexpr auto Clr = at::val(false);
            };
        };
    };

    /// GPIO high-speed low-voltage register
    struct HSLVR : hwreg::Reg<Base + 0x02cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Port x high-speed low-voltage configuration [index 0..15]
        struct HSLV : hwreg::IndexedField<HSLVR, 0x00000001u, 1, 16, 0, bool, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<HSLVR, (0x00000001u << (I * 1)), bool, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 15, "HSLVR.HSLV: index out of range");
                static constexpr auto Set = at::val(true);
                static constexpr auto Clr = at::val(false);
            };
        };
    };

    /// GPIO secure configuration register
    struct SECCFGR : hwreg::Reg<Base + 0x030u, 0x0000ffffu, hwreg::Access::ReadWrite>
    {
        /// I/O pin of Port x secure bit enable y [index 0..15]
        struct SEC : hwreg::IndexedField<SECCFGR, 0x00000001u, 1, 16, 0, bool, hwreg::Access::ReadWrite>
        {
            template<uint8_t I>
            struct at : hwreg::Field<SECCFGR, (0x00000001u << (I * 1)), bool, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 15, "SECCFGR.SEC: index out of range");
                static constexpr auto Set = at::val(true);
                static constexpr auto Clr = at::val(false);
            };
        };
    };
};
} // namespace detail

/// GPIOA: GPIOA address block description
using gpioa = detail::Gpio_<hwreg::secure ? 0x52020000u : 0x42020000u, 0xabffffffu, 0x0c000000u, 0x64000000u>;
/// GPIOB: GPIOB address block description
using gpiob = detail::Gpio_<hwreg::secure ? 0x52020400u : 0x42020400u, 0xfffffebfu, 0x000000c0u, 0x00000100u>;
/// GPIOC: GPIOC address block description
using gpioc = detail::Gpio_<hwreg::secure ? 0x52020800u : 0x42020800u, 0xffffffffu, 0x00000000u, 0x00000000u>;
/// GPIOD: GPIOD address block description
using gpiod = detail::Gpio_<hwreg::secure ? 0x52020c00u : 0x42020c00u, 0xffffffffu, 0x00000000u, 0x00000000u>;
/// GPIOE: GPIOE address block description
using gpioe = detail::Gpio_<hwreg::secure ? 0x52021000u : 0x42021000u, 0xffffffffu, 0x00000000u, 0x00000000u>;
/// GPIOF: GPIOF address block description
using gpiof = detail::Gpio_<hwreg::secure ? 0x52021400u : 0x42021400u, 0xffffffffu, 0x00000000u, 0x00000000u>;
/// GPIOG: GPIOG address block description
using gpiog = detail::Gpio_<hwreg::secure ? 0x52021800u : 0x42021800u, 0xffffffffu, 0x00000000u, 0x00000000u>;
/// GPIOH: GPIOH address block description
using gpioh = detail::Gpio_<hwreg::secure ? 0x52021c00u : 0x42021c00u, 0xffffffffu, 0x00000000u, 0x00000000u>;

} // namespace hw

#endif /* HWREG_HW_GPIO_HPP_ */

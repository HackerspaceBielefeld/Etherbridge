// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: DBGMCU - DBGMCU register block

#ifndef HWREG_HW_DBGMCU_HPP_
#define HWREG_HW_DBGMCU_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
template<uintptr_t Base>
struct Dbgmcu_
{
    /// DBGMCU identity code register
    struct IDCODE : hwreg::Reg<Base + 0x000u, 0x00006000u, hwreg::Access::ReadOnly>
    {
        /// Device identification
        ///   0x478: STM32H523/533
        ///   0x484: STM32H562/563/573
        struct DEV_ID : hwreg::Field<IDCODE, 0x00000fffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Revision
        struct REV_ID : hwreg::Field<IDCODE, 0xffff0000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// DBGMCU configuration register
    struct CR : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Allows debug in Stop mode
        struct DBG_STOP : hwreg::Field<CR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_STOP::val(true);
            static constexpr auto Clr = DBG_STOP::val(false);
        };

        /// Allows debug in Standby mode
        struct DBG_STANDBY : hwreg::Field<CR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_STANDBY::val(true);
            static constexpr auto Clr = DBG_STANDBY::val(false);
        };

        /// trace pin enable
        struct TRACE_IOEN : hwreg::Field<CR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TRACE_IOEN::val(true);
            static constexpr auto Clr = TRACE_IOEN::val(false);
        };

        /// trace port and clock enable.
        struct TRACE_EN : hwreg::Field<CR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TRACE_EN::val(true);
            static constexpr auto Clr = TRACE_EN::val(false);
        };

        /// trace pin assignment
        ///   0x0: trace pins assigned for asynchronous mode (TRACESWO)
        ///   0x1: trace pins assigned for synchronous mode with a port width of 1 (TRACECK, TRACED0)
        ///   0x2: trace pins assigned for synchronous mode with a port width of 2 ((TRACECK, TRACED0-1)
        ///   0x3: trace pins assigned for synchronous mode with a port width of 4 ((TRACECK, TRACED0-3)
        struct TRACE_MODE : hwreg::Field<CR, 0x000000c0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Debug credentials reset type
        struct DCRT : hwreg::Field<CR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DCRT::val(true);
            static constexpr auto Clr = DCRT::val(false);
        };
    };

    /// DBGMCU APB1L peripheral freeze register
    struct APB1LFZR : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// TIM2 stop in debug
        struct DBG_TIM2_STOP : hwreg::Field<APB1LFZR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM2_STOP::val(true);
            static constexpr auto Clr = DBG_TIM2_STOP::val(false);
        };

        /// TIM3 stop in debug
        struct DBG_TIM3_STOP : hwreg::Field<APB1LFZR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM3_STOP::val(true);
            static constexpr auto Clr = DBG_TIM3_STOP::val(false);
        };

        /// TIM4 stop in debug
        struct DBG_TIM4_STOP : hwreg::Field<APB1LFZR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM4_STOP::val(true);
            static constexpr auto Clr = DBG_TIM4_STOP::val(false);
        };

        /// TIM5 stop in debug
        struct DBG_TIM5_STOP : hwreg::Field<APB1LFZR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM5_STOP::val(true);
            static constexpr auto Clr = DBG_TIM5_STOP::val(false);
        };

        /// TIM6 stop in debug
        struct DBG_TIM6_STOP : hwreg::Field<APB1LFZR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM6_STOP::val(true);
            static constexpr auto Clr = DBG_TIM6_STOP::val(false);
        };

        /// TIM7 stop in debug
        struct DBG_TIM7_STOP : hwreg::Field<APB1LFZR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM7_STOP::val(true);
            static constexpr auto Clr = DBG_TIM7_STOP::val(false);
        };

        /// TIM12 stop in debug
        struct DBG_TIM12_STOP : hwreg::Field<APB1LFZR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM12_STOP::val(true);
            static constexpr auto Clr = DBG_TIM12_STOP::val(false);
        };

        /// TIM13 stop in debug
        struct DBG_TIM13_STOP : hwreg::Field<APB1LFZR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM13_STOP::val(true);
            static constexpr auto Clr = DBG_TIM13_STOP::val(false);
        };

        /// TIM14 stop in debug
        struct DBG_TIM14_STOP : hwreg::Field<APB1LFZR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM14_STOP::val(true);
            static constexpr auto Clr = DBG_TIM14_STOP::val(false);
        };

        /// WWDG stop in debug
        struct DBG_WWDG_STOP : hwreg::Field<APB1LFZR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_WWDG_STOP::val(true);
            static constexpr auto Clr = DBG_WWDG_STOP::val(false);
        };

        /// IWDG stop in debug
        struct DBG_IWDG_STOP : hwreg::Field<APB1LFZR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_IWDG_STOP::val(true);
            static constexpr auto Clr = DBG_IWDG_STOP::val(false);
        };

        /// I2C1 SMBUS timeout stop in debug
        struct DBG_I2C1_STOP : hwreg::Field<APB1LFZR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_I2C1_STOP::val(true);
            static constexpr auto Clr = DBG_I2C1_STOP::val(false);
        };

        /// I2C2 SMBUS timeout stop in debug
        struct DBG_I2C2_STOP : hwreg::Field<APB1LFZR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_I2C2_STOP::val(true);
            static constexpr auto Clr = DBG_I2C2_STOP::val(false);
        };

        /// I3C1 SCL stall counter stop in debug
        struct DBG_I3C1_STOP : hwreg::Field<APB1LFZR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_I3C1_STOP::val(true);
            static constexpr auto Clr = DBG_I3C1_STOP::val(false);
        };
    };

    /// DBGMCU APB1H peripheral freeze register
    struct APB1HFZR : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// LPTIM2 stop in debug
        struct DBG_LPTIM2_STOP : hwreg::Field<APB1HFZR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_LPTIM2_STOP::val(true);
            static constexpr auto Clr = DBG_LPTIM2_STOP::val(false);
        };
    };

    /// DBGMCU APB2 peripheral freeze register
    struct APB2FZR : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// TIM1 stop in debug
        struct DBG_TIM1_STOP : hwreg::Field<APB2FZR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM1_STOP::val(true);
            static constexpr auto Clr = DBG_TIM1_STOP::val(false);
        };

        /// TIM8 stop in debug
        struct DBG_TIM8_STOP : hwreg::Field<APB2FZR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM8_STOP::val(true);
            static constexpr auto Clr = DBG_TIM8_STOP::val(false);
        };

        /// TIM15 stop in debug
        struct DBG_TIM15_STOP : hwreg::Field<APB2FZR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM15_STOP::val(true);
            static constexpr auto Clr = DBG_TIM15_STOP::val(false);
        };

        /// TIM16 stop in debug
        struct DBG_TIM16_STOP : hwreg::Field<APB2FZR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM16_STOP::val(true);
            static constexpr auto Clr = DBG_TIM16_STOP::val(false);
        };

        /// TIM17 stop in debug
        struct DBG_TIM17_STOP : hwreg::Field<APB2FZR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_TIM17_STOP::val(true);
            static constexpr auto Clr = DBG_TIM17_STOP::val(false);
        };
    };

    /// DBGMCU APB3 peripheral freeze register
    struct APB3FZR : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// I2C3 SMBUS timeout stop in debug
        struct DBG_I2C3_STOP : hwreg::Field<APB3FZR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_I2C3_STOP::val(true);
            static constexpr auto Clr = DBG_I2C3_STOP::val(false);
        };

        /// I2C4 SMBUS timeout stop in debug
        struct DBG_I2C4_STOP : hwreg::Field<APB3FZR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_I2C4_STOP::val(true);
            static constexpr auto Clr = DBG_I2C4_STOP::val(false);
        };

        /// LPTIM1 stop in debug
        struct DBG_LPTIM1_STOP : hwreg::Field<APB3FZR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_LPTIM1_STOP::val(true);
            static constexpr auto Clr = DBG_LPTIM1_STOP::val(false);
        };

        /// LPTIM3 stop in debug
        struct DBG_LPTIM3_STOP : hwreg::Field<APB3FZR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_LPTIM3_STOP::val(true);
            static constexpr auto Clr = DBG_LPTIM3_STOP::val(false);
        };

        /// LPTIM4 stop in debug
        struct DBG_LPTIM4_STOP : hwreg::Field<APB3FZR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_LPTIM4_STOP::val(true);
            static constexpr auto Clr = DBG_LPTIM4_STOP::val(false);
        };

        /// LPTIM5 stop in debug
        struct DBG_LPTIM5_STOP : hwreg::Field<APB3FZR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_LPTIM5_STOP::val(true);
            static constexpr auto Clr = DBG_LPTIM5_STOP::val(false);
        };

        /// LPTIM6 stop in debug
        struct DBG_LPTIM6_STOP : hwreg::Field<APB3FZR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_LPTIM6_STOP::val(true);
            static constexpr auto Clr = DBG_LPTIM6_STOP::val(false);
        };

        /// RTC stop in debug
        struct DBG_RTC_STOP : hwreg::Field<APB3FZR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_RTC_STOP::val(true);
            static constexpr auto Clr = DBG_RTC_STOP::val(false);
        };
    };

    /// DBGMCU AHB1 peripheral freeze register
    struct AHB1FZR : hwreg::Reg<Base + 0x020u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// GPDMA1 channel 0 stop in debug
        struct DBG_GPDMA1_0_STOP : hwreg::Field<AHB1FZR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA1_0_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA1_0_STOP::val(false);
        };

        /// GPDMA1 channel 1 stop in debug
        struct DBG_GPDMA1_1_STOP : hwreg::Field<AHB1FZR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA1_1_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA1_1_STOP::val(false);
        };

        /// GPDMA1 channel 2 stop in debug
        struct DBG_GPDMA1_2_STOP : hwreg::Field<AHB1FZR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA1_2_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA1_2_STOP::val(false);
        };

        /// GPDMA1 channel 3 stop in debug
        struct DBG_GPDMA1_3_STOP : hwreg::Field<AHB1FZR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA1_3_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA1_3_STOP::val(false);
        };

        /// GPDMA1 channel 4 stop in debug
        struct DBG_GPDMA1_4_STOP : hwreg::Field<AHB1FZR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA1_4_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA1_4_STOP::val(false);
        };

        /// GPDMA1 channel 5 stop in debug
        struct DBG_GPDMA1_5_STOP : hwreg::Field<AHB1FZR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA1_5_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA1_5_STOP::val(false);
        };

        /// GPDMA1 channel 6 stop in debug
        struct DBG_GPDMA1_6_STOP : hwreg::Field<AHB1FZR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA1_6_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA1_6_STOP::val(false);
        };

        /// GPDMA1 channel 7 stop in debug
        struct DBG_GPDMA1_7_STOP : hwreg::Field<AHB1FZR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA1_7_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA1_7_STOP::val(false);
        };

        /// GPDMA2 channel 0 stop in debug
        struct DBG_GPDMA2_0_STOP : hwreg::Field<AHB1FZR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA2_0_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA2_0_STOP::val(false);
        };

        /// GPDMA2 channel 1 stop in debug
        struct DBG_GPDMA2_1_STOP : hwreg::Field<AHB1FZR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA2_1_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA2_1_STOP::val(false);
        };

        /// GPDMA2 channel 2 stop in debug
        struct DBG_GPDMA2_2_STOP : hwreg::Field<AHB1FZR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA2_2_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA2_2_STOP::val(false);
        };

        /// GPDMA2 channel 3 stop in debug
        struct DBG_GPDMA2_3_STOP : hwreg::Field<AHB1FZR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA2_3_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA2_3_STOP::val(false);
        };

        /// GPDMA2 channel 4 stop in debug
        struct DBG_GPDMA2_4_STOP : hwreg::Field<AHB1FZR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA2_4_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA2_4_STOP::val(false);
        };

        /// GPDMA2 channel 5 stop in debug
        struct DBG_GPDMA2_5_STOP : hwreg::Field<AHB1FZR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA2_5_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA2_5_STOP::val(false);
        };

        /// GPDMA2 channel 6 stop in debug
        struct DBG_GPDMA2_6_STOP : hwreg::Field<AHB1FZR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA2_6_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA2_6_STOP::val(false);
        };

        /// GPDMA2 channel 7 stop in debug
        struct DBG_GPDMA2_7_STOP : hwreg::Field<AHB1FZR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBG_GPDMA2_7_STOP::val(true);
            static constexpr auto Clr = DBG_GPDMA2_7_STOP::val(false);
        };
    };

    /// DBGMCU status register
    struct SR : hwreg::Reg<Base + 0x0fcu, 0x00010003u, hwreg::Access::ReadOnly>
    {
        /// Bit n identifies whether access port AP n is present in device
        struct AP_PRESENT : hwreg::Field<SR, 0x0000ffffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Bit n identifies whether access port AP n is open (can be accessed via the debug port) or locked (debug access to the AP is blocked)
        struct AP_ENABLED : hwreg::Field<SR, 0xffff0000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// DBGMCU debug authentication mailbox host register
    struct DBG_AUTH_HOST : hwreg::Reg<Base + 0x100u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Debug host to device mailbox message.
        struct MESSAGE : hwreg::Field<DBG_AUTH_HOST, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// DBGMCU debug authentication mailbox device register
    struct DBG_AUTH_DEVICE : hwreg::Reg<Base + 0x104u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Device to debug host mailbox message.
        struct MESSAGE : hwreg::Field<DBG_AUTH_DEVICE, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// DBGMCU debug authentication mailbox acknowledge register
    struct DBG_AUTH_ACK : hwreg::Reg<Base + 0x108u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Host to device acknowledge.
        struct HOST_ACK : hwreg::Field<DBG_AUTH_ACK, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HOST_ACK::is(true);
            static constexpr auto Clr = HOST_ACK::is(false);
        };

        /// Device to host acknowledge.
        struct DEV_ACK : hwreg::Field<DBG_AUTH_ACK, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = DEV_ACK::is(true);
            static constexpr auto Clr = DEV_ACK::is(false);
        };
    };

    /// DBGMCU CoreSight peripheral identity register 4
    struct PIDR4 : hwreg::Reg<Base + 0xfd0u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// JEP106 continuation code
        ///   0x0: STMicroelectronics JEDEC code
        struct JEP106CON : hwreg::Field<PIDR4, 0x0000000fu, uint32_t, hwreg::Access::ReadOnly> {};

        /// register file size
        ///   0x0: The register file occupies a single 4-Kbyte region.
        struct SIZE : hwreg::Field<PIDR4, 0x000000f0u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// DBGMCU CoreSight peripheral identity register 0
    struct PIDR0 : hwreg::Reg<Base + 0xfe0u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// part number bits [7:0]
        ///   0x0: DBGMCU part number
        struct PARTNUM : hwreg::Field<PIDR0, 0x000000ffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// DBGMCU CoreSight peripheral identity register 1
    struct PIDR1 : hwreg::Reg<Base + 0xfe4u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// part number bits [11:8]
        ///   0x0: DBGMCU part number
        struct PARTNUM : hwreg::Field<PIDR1, 0x0000000fu, uint32_t, hwreg::Access::ReadOnly> {};

        /// JEP106 identity code bits [3:0]
        ///   0x0: STMicroelectronics JEDEC code
        struct JEP106ID : hwreg::Field<PIDR1, 0x000000f0u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// DBGMCU CoreSight peripheral identity register 2
    struct PIDR2 : hwreg::Reg<Base + 0xfe8u, 0x0000000au, hwreg::Access::ReadOnly>
    {
        /// JEP106 identity code bits [6:4]
        ///   0x2: STMicroelectronics JEDEC code
        struct JEP106ID : hwreg::Field<PIDR2, 0x00000007u, uint32_t, hwreg::Access::ReadOnly> {};

        /// JEDEC assigned value
        struct JEDEC : hwreg::Field<PIDR2, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = JEDEC::is(true);
            static constexpr auto Clr = JEDEC::is(false);
        };

        /// component revision number
        ///   0x0: r0p0
        struct REVISION : hwreg::Field<PIDR2, 0x000000f0u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// DBGMCU CoreSight peripheral identity register 3
    struct PIDR3 : hwreg::Reg<Base + 0xfecu, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// customer modified
        ///   0x0: no customer modifications
        struct CMOD : hwreg::Field<PIDR3, 0x0000000fu, uint32_t, hwreg::Access::ReadOnly> {};

        /// metal fix version
        ///   0x0: no metal fix
        struct REVAND : hwreg::Field<PIDR3, 0x000000f0u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// DBGMCU CoreSight component identity register 0
    struct CIDR0 : hwreg::Reg<Base + 0xff0u, 0x0000000du, hwreg::Access::ReadOnly>
    {
        /// component identification bits [7:0]
        ///   0xd: common identification value
        struct PREAMBLE : hwreg::Field<CIDR0, 0x000000ffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// DBGMCU CoreSight component identity register 1
    struct CIDR1 : hwreg::Reg<Base + 0xff4u, 0x000000f0u, hwreg::Access::ReadOnly>
    {
        /// component identification bits [11:8]
        ///   0x0: common identification value
        struct PREAMBLE : hwreg::Field<CIDR1, 0x0000000fu, uint32_t, hwreg::Access::ReadOnly> {};

        /// component identification bits [15:12] - component class
        ///   0xf: Non-CoreSight component
        struct CLASS : hwreg::Field<CIDR1, 0x000000f0u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// DBGMCU CoreSight component identity register 2
    struct CIDR2 : hwreg::Reg<Base + 0xff8u, 0x00000005u, hwreg::Access::ReadOnly>
    {
        /// component identification bits [23:16]
        ///   0x5: common identification value
        struct PREAMBLE : hwreg::Field<CIDR2, 0x000000ffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// DBGMCU CoreSight component identity register 3
    struct CIDR3 : hwreg::Reg<Base + 0xffcu, 0x000000b1u, hwreg::Access::ReadOnly>
    {
        /// component identification bits [31:24]
        ///   0xb1: common identification value
        struct PREAMBLE : hwreg::Field<CIDR3, 0x000000ffu, uint32_t, hwreg::Access::ReadOnly> {};
    };
};
} // namespace detail

/// DBGMCU: DBGMCU register block
using dbgmcu = detail::Dbgmcu_<hwreg::secure ? 0x54024000u : 0x44024000u>;

} // namespace hw

#endif /* HWREG_HW_DBGMCU_HPP_ */

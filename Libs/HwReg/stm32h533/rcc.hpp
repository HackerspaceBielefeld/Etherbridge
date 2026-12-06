// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: RCC - RCC address block description

#ifndef HWREG_HW_RCC_HPP_
#define HWREG_HW_RCC_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Rcc_enums
{
/// CR.HSIDIV: HSI clock divider
enum class CR_HSIDIV_E : uint32_t
{
    Div1 = 0,  ///< division by 1, hsi_ck, hsi_ker_ck = 64 MHz
    Div2 = 1,  ///< division by 2, hsi_ck, hsi_ker_ck = 32 MHz (default after reset)
    Div4 = 2,  ///< division by 4, hsi_ck, hsi_ker_ck = 16 MHz
    Div8 = 3,  ///< division by 8, hsi_ck, hsi_ker_ck = 8 MHz
};

/// CR.HSEEXT: external high speed clock type in Bypass mode
enum class CR_HSEEXT_E : uint32_t
{
    Analog = 0,  ///< HSE in analog mode (default after reset)
    Digital = 1,  ///< HSE in digital mode
};

/// CFGR1.SW: system clock and trace clock switch
enum class CFGR1_SW_E : uint32_t
{
    HSI = 0,  ///< HSI selected as system clock (hsi_ck) (default after reset)
    CSI = 1,  ///< CSI selected as system clock (csi_ck)
    HSE = 2,  ///< HSE selected as system clock (hse_ck)
    PLL1 = 3,  ///< PLL1 selected as system clock (pll1_p_ck for sys_ck)
};

/// CFGR1.SWS: system clock switch status
enum class CFGR1_SWS_E : uint32_t
{
    HSI = 0,
    CSI = 1,  ///< CSI used as system clock (csi_ck)
    HSE = 2,  ///< HSE used as system clock (hse_ck)
    PLL1 = 3,  ///< PLL1 used as system clock (pll1_p_ck)
};

/// CFGR1.MCO1SEL: Microcontroller clock output 1
enum class CFGR1_MCO1SEL_E : uint32_t
{
    HSI = 0,  ///< HSI clock selected (hsi_ck) (default after reset)
    LSE = 1,  ///< LSE oscillator clock selected (lse_ck)
    HSE = 2,  ///< HSE clock selected (hse_ck)
    PLL1Q = 3,  ///< PLL1 clock selected (pll1_q_ck)
    HSI48 = 4,  ///< HSI48 clock selected (hsi48_ck)
};

/// CFGR2.HPRE: AHB prescaler
enum class CFGR2_HPRE_E : uint32_t
{
    Div1 = 0,
    Div2 = 8,  ///< rcc_hclk = sys_ck / 2
    Div4 = 9,  ///< rcc_hclk = sys_ck / 4
    Div8 = 10,  ///< rcc_hclk = sys_ck / 8
    Div16 = 11,  ///< rcc_hclk = sys_ck / 16
    Div64 = 12,  ///< rcc_hclk = sys_ck / 64
    Div128 = 13,  ///< rcc_hclk = sys_ck / 128
    Div256 = 14,  ///< rcc_hclk = sys_ck / 256
    Div512 = 15,  ///< rcc_hclk = sys_ck / 512
};

/// CFGR2.PPRE1: APB low-speed prescaler (APB1)
enum class CFGR2_PPRE1_E : uint32_t
{
    Div1 = 0,
    Div2 = 4,  ///< rcc_pclk1 = rcc_hclk1 / 2
    Div4 = 5,  ///< rcc_pclk1 = rcc_hclk1 / 4
    Div8 = 6,  ///< rcc_pclk1 = rcc_hclk1 / 8
    Div16 = 7,  ///< rcc_pclk1 = rcc_hclk1 / 16
};

/// CFGR2.PPRE2: APB high-speed prescaler (APB2)
enum class CFGR2_PPRE2_E : uint32_t
{
    Div1 = 0,
    Div2 = 4,  ///< rcc_pclk2 = rcc_hclk1 / 2
    Div4 = 5,  ///< rcc_pclk2 = rcc_hclk1 / 4
    Div8 = 6,  ///< rcc_pclk2 = rcc_hclk1 / 8
    Div16 = 7,  ///< rcc_pclk2 = rcc_hclk1 / 16
};

/// CFGR2.PPRE3: APB low-speed prescaler (APB3)
enum class CFGR2_PPRE3_E : uint32_t
{
    Div1 = 0,
    Div2 = 4,  ///< rcc_pclk3 = rcc_hclk1 / 2
    Div4 = 5,  ///< rcc_pclk3 = rcc_hclk1 / 4
    Div8 = 6,  ///< rcc_pclk3 = rcc_hclk1 / 8
    Div16 = 7,  ///< rcc_pclk3 = rcc_hclk1 / 16
};

/// PLL1CFGR.PLL1SRC: PLL1M and PLLs clock source selection
enum class PLL1CFGR_PLL1SRC_E : uint32_t
{
    None = 0,  ///< no clock send to PLL1M divider and PLLs (default after reset).
    HSI = 1,  ///< HSI selected as PLL clock (hsi_ck)
    CSI = 2,  ///< CSI selected as PLL clock (csi_ck)
    HSE = 3,  ///< HSE selected as PLL clock (hse_ck)
};

/// PLL1CFGR.PLL1RGE: PLL1 input frequency range
enum class PLL1CFGR_PLL1RGE_E : uint32_t
{
    MHz1_2 = 0,  ///< PLL1 input (ref1_ck) clock range frequency between 1 and 2 MHz (default after reset)
    MHz2_4 = 1,  ///< PLL1 input (ref1_ck) clock range frequency between 2 and 4 MHz
    MHz4_8 = 2,  ///< PLL1 input (ref1_ck) clock range frequency between 4 and 8 MHz
    MHz8_16 = 3,  ///< PLL1 input (ref1_ck) clock range frequency between 8 and 16 MHz
};

/// PLL1CFGR.PLL1VCOSEL: PLL1 VCO selection
enum class PLL1CFGR_PLL1VCOSEL_E : uint32_t
{
    Wide = 0,  ///< wide VCO range: 192 to 836 MHz (default after reset)
    Medium = 1,  ///< medium VCO range: 150 to 420 MHz
};

/// PLL2CFGR.PLL2SRC: PLL2M and PLLs clock source selection
enum class PLL2CFGR_PLL2SRC_E : uint32_t
{
    None = 0,  ///< no clock send to PLL2M divider and PLLs (default after reset)
    HSI = 1,  ///< HSI selected as PLL clock (hsi_ck)
    CSI = 2,  ///< CSI selected as PLL clock (csi_ck)
    HSE = 3,  ///< HSE selected as PLL clock (hse_ck)
};

/// PLL2CFGR.PLL2RGE: PLL2 input frequency range
enum class PLL2CFGR_PLL2RGE_E : uint32_t
{
    MHz1_2 = 0,  ///< PLL2 input (ref2_ck) clock range frequency between 1 and 2 MHz (default after reset) 01: PLL2 input (ref2_ck) clock range frequency between 2 and 4 MHz
    MHz2_4 = 1,
    MHz4_8 = 2,  ///< PLL2 input (ref2_ck) clock range frequency between 4 and 8 MHz
    MHz8_16 = 3,  ///< PLL2 input (ref2_ck) clock range frequency between 8 and 16 MHz
};

/// PLL2CFGR.PLL2VCOSEL: PLL2 VCO selection
enum class PLL2CFGR_PLL2VCOSEL_E : uint32_t
{
    Wide = 0,  ///< wide VCO range 192 to 836 MHz (default after reset)
    Medium = 1,  ///< medium VCO range 150 to 420 MHz
};

/// PLL3CFGR.PLL3SRC: PLL3M and PLLs clock source selection
enum class PLL3CFGR_PLL3SRC_E : uint32_t
{
    None = 0,  ///< no clock send to PLL3M divider and PLLs (default after reset)
    HSI = 1,  ///< HSI selected as PLL clock (hsi_ck)
    CSI = 2,  ///< CSI selected as PLL clock (csi_ck)
    HSE = 3,  ///< HSE selected as PLL clock (hse_ck)
};

/// PLL3CFGR.PLL3RGE: PLL3 input frequency range
enum class PLL3CFGR_PLL3RGE_E : uint32_t
{
    MHz1_2 = 0,  ///< PLL3 input (ref3_ck) clock range frequency between 1 and 2 MHz (default after reset)
    MHz2_4 = 1,  ///< PLL3 input (ref3_ck) clock range frequency between 2 and 4 MHz
    MHz4_8 = 2,  ///< PLL3 input (ref3_ck) clock range frequency between 4 and 8 MHz
    MHz8_16 = 3,  ///< PLL3 input (ref3_ck) clock range frequency between 8 and 16 MHz
};

/// PLL3CFGR.PLL3VCOSEL: PLL3 VCO selection
enum class PLL3CFGR_PLL3VCOSEL_E : uint32_t
{
    Wide = 0,  ///< wide VCO range 192 to 836 MHz (default after reset)
    Medium = 1,  ///< medium VCO range 150 to 420 MHz
};

/// CCIPR5.FDCANSEL: FDCAN1 and FDCAN2 kernel clock source selection
enum class CCIPR5_FDCANSEL_E : uint32_t
{
    HSE = 0,  ///< hse_ck selected as kernel clock (default after reset)
    PLL1Q = 1,  ///< pll1_q_ck selected as kernel clock
    PLL2Q = 2,  ///< pll2_q_ck selected as kernel clock
};
} // namespace Rcc_enums

template<uintptr_t Base>
struct Rcc_
{
    /// RCC clock control register
    struct CR : hwreg::Reg<Base + 0x000u, 0x0000002bu, hwreg::Access::ReadWrite>
    {
        /// HSI clock enable
        struct HSION : hwreg::Field<CR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSION::val(true);
            static constexpr auto Clr = HSION::val(false);
        };

        /// HSI clock ready flag
        struct HSIRDY : hwreg::Field<CR, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HSIRDY::is(true);
            static constexpr auto Clr = HSIRDY::is(false);
        };

        /// HSI clock enable in Stop mode
        struct HSIKERON : hwreg::Field<CR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSIKERON::val(true);
            static constexpr auto Clr = HSIKERON::val(false);
        };

        /// HSI clock divider
        struct HSIDIV : hwreg::Field<CR, 0x00000018u, Rcc_enums::CR_HSIDIV_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::CR_HSIDIV_E;
            static constexpr auto Div1 = HSIDIV::val(E::Div1);
            static constexpr auto Div2 = HSIDIV::val(E::Div2);
            static constexpr auto Div4 = HSIDIV::val(E::Div4);
            static constexpr auto Div8 = HSIDIV::val(E::Div8);
        };

        /// HSI divider flag
        struct HSIDIVF : hwreg::Field<CR, 0x00000020u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HSIDIVF::is(true);
            static constexpr auto Clr = HSIDIVF::is(false);
        };

        /// CSI clock enable
        struct CSION : hwreg::Field<CR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CSION::val(true);
            static constexpr auto Clr = CSION::val(false);
        };

        /// CSI clock ready flag
        struct CSIRDY : hwreg::Field<CR, 0x00000200u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = CSIRDY::is(true);
            static constexpr auto Clr = CSIRDY::is(false);
        };

        /// CSI clock enable in Stop mode
        struct CSIKERON : hwreg::Field<CR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CSIKERON::val(true);
            static constexpr auto Clr = CSIKERON::val(false);
        };

        /// HSI48 clock enable
        struct HSI48ON : hwreg::Field<CR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSI48ON::val(true);
            static constexpr auto Clr = HSI48ON::val(false);
        };

        /// HSI48 clock ready flag
        struct HSI48RDY : hwreg::Field<CR, 0x00002000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HSI48RDY::is(true);
            static constexpr auto Clr = HSI48RDY::is(false);
        };

        /// HSE clock enable
        struct HSEON : hwreg::Field<CR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSEON::val(true);
            static constexpr auto Clr = HSEON::val(false);
        };

        /// HSE clock ready flag
        struct HSERDY : hwreg::Field<CR, 0x00020000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HSERDY::is(true);
            static constexpr auto Clr = HSERDY::is(false);
        };

        /// HSE clock bypass
        struct HSEBYP : hwreg::Field<CR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSEBYP::val(true);
            static constexpr auto Clr = HSEBYP::val(false);
        };

        /// HSE clock security system enable
        struct HSECSSON : hwreg::Field<CR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSECSSON::val(true);
            static constexpr auto Clr = HSECSSON::val(false);
        };

        /// external high speed clock type in Bypass mode
        struct HSEEXT : hwreg::Field<CR, 0x00100000u, Rcc_enums::CR_HSEEXT_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::CR_HSEEXT_E;
            static constexpr auto Analog = HSEEXT::val(E::Analog);
            static constexpr auto Digital = HSEEXT::val(E::Digital);
        };

        /// PLL1 enable
        struct PLL1ON : hwreg::Field<CR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL1ON::val(true);
            static constexpr auto Clr = PLL1ON::val(false);
        };

        /// PLL1 clock ready flag
        struct PLL1RDY : hwreg::Field<CR, 0x02000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PLL1RDY::is(true);
            static constexpr auto Clr = PLL1RDY::is(false);
        };

        /// PLL2 enable
        struct PLL2ON : hwreg::Field<CR, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL2ON::val(true);
            static constexpr auto Clr = PLL2ON::val(false);
        };

        /// PLL2 clock ready flag
        struct PLL2RDY : hwreg::Field<CR, 0x08000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PLL2RDY::is(true);
            static constexpr auto Clr = PLL2RDY::is(false);
        };

        /// PLL3 enable
        struct PLL3ON : hwreg::Field<CR, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL3ON::val(true);
            static constexpr auto Clr = PLL3ON::val(false);
        };

        /// PLL3 clock ready flag
        struct PLL3RDY : hwreg::Field<CR, 0x20000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PLL3RDY::is(true);
            static constexpr auto Clr = PLL3RDY::is(false);
        };
    };

    /// RCC HSI calibration register
    struct HSICFGR : hwreg::Reg<Base + 0x010u, 0x00400000u, hwreg::Access::ReadWrite>
    {
        /// HSI clock calibration
        struct HSICAL : hwreg::Field<HSICFGR, 0x00000fffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// HSI clock trimming
        struct HSITRIM : hwreg::Field<HSICFGR, 0x007f0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RCC clock recovery RC register
    struct CRRCR : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Internal RC 48 MHz clock calibration
        struct HSI48CAL : hwreg::Field<CRRCR, 0x000003ffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// RCC CSI calibration register
    struct CSICFGR : hwreg::Reg<Base + 0x018u, 0x00200000u, hwreg::Access::ReadWrite>
    {
        /// CSI clock calibration
        struct CSICAL : hwreg::Field<CSICFGR, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// CSI clock trimming
        struct CSITRIM : hwreg::Field<CSICFGR, 0x003f0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RCC clock configuration register1
    struct CFGR1 : hwreg::Reg<Base + 0x01cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// system clock and trace clock switch
        struct SW : hwreg::Field<CFGR1, 0x00000003u, Rcc_enums::CFGR1_SW_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::CFGR1_SW_E;
            static constexpr auto HSI = SW::val(E::HSI);
            static constexpr auto CSI = SW::val(E::CSI);
            static constexpr auto HSE = SW::val(E::HSE);
            static constexpr auto PLL1 = SW::val(E::PLL1);
        };

        /// system clock switch status
        struct SWS : hwreg::Field<CFGR1, 0x00000018u, Rcc_enums::CFGR1_SWS_E, hwreg::Access::ReadOnly>
        {
            using E = Rcc_enums::CFGR1_SWS_E;
            static constexpr auto HSI = SWS::is(E::HSI);
            static constexpr auto CSI = SWS::is(E::CSI);
            static constexpr auto HSE = SWS::is(E::HSE);
            static constexpr auto PLL1 = SWS::is(E::PLL1);
        };

        /// system clock selection after a wakeup from system Stop
        struct STOPWUCK : hwreg::Field<CFGR1, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = STOPWUCK::val(true);
            static constexpr auto Clr = STOPWUCK::val(false);
        };

        /// kernel clock selection after a wakeup from system Stop
        struct STOPKERWUCK : hwreg::Field<CFGR1, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = STOPKERWUCK::val(true);
            static constexpr auto Clr = STOPKERWUCK::val(false);
        };

        /// HSE division factor for RTC clock
        ///   0x0: no clock (default after reset)
        ///   0x1: no clock
        ///   0x2: HSE/2
        ///   0x3: HSE/3
        ///   0x4: HSE/4
        ///   0x3e: HSE/62
        ///   0x3f: HSE/63
        struct RTCPRE : hwreg::Field<CFGR1, 0x00003f00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// timers clocks prescaler selection
        struct TIMPRE : hwreg::Field<CFGR1, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIMPRE::val(true);
            static constexpr auto Clr = TIMPRE::val(false);
        };

        /// MCO prescaler: division factor 1..15 (0 = output disabled)
        struct MCO1PRE : hwreg::Field<CFGR1, 0x003c0000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 15>> {};

        /// Microcontroller clock output 1
        struct MCO1SEL : hwreg::Field<CFGR1, 0x01c00000u, Rcc_enums::CFGR1_MCO1SEL_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::CFGR1_MCO1SEL_E;
            static constexpr auto HSI = MCO1SEL::val(E::HSI);
            static constexpr auto LSE = MCO1SEL::val(E::LSE);
            static constexpr auto HSE = MCO1SEL::val(E::HSE);
            static constexpr auto PLL1Q = MCO1SEL::val(E::PLL1Q);
            static constexpr auto HSI48 = MCO1SEL::val(E::HSI48);
        };

        /// MCO prescaler: division factor 1..15 (0 = output disabled)
        struct MCO2PRE : hwreg::Field<CFGR1, 0x1e000000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 15>> {};

        /// microcontroller clock output 2
        ///   0x0: system clock selected (sys_ck) (default after reset)
        ///   0x1: PLL2 oscillator clock selected (pll2_p_ck)
        ///   0x2: HSE clock selected (hse_ck)
        ///   0x3: PLL1 clock selected (pll1_p_ck)
        ///   0x4: CSI clock selected (csi_ck)
        ///   0x5: LSI clock selected (lsi_ck)
        struct MCO2SEL : hwreg::Field<CFGR1, 0xe0000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RCC CPU domain clock configuration register 2
    struct CFGR2 : hwreg::Reg<Base + 0x020u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// AHB prescaler
        struct HPRE : hwreg::Field<CFGR2, 0x0000000fu, Rcc_enums::CFGR2_HPRE_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::CFGR2_HPRE_E;
            static constexpr auto Div1 = HPRE::val(E::Div1);
            static constexpr auto Div2 = HPRE::val(E::Div2);
            static constexpr auto Div4 = HPRE::val(E::Div4);
            static constexpr auto Div8 = HPRE::val(E::Div8);
            static constexpr auto Div16 = HPRE::val(E::Div16);
            static constexpr auto Div64 = HPRE::val(E::Div64);
            static constexpr auto Div128 = HPRE::val(E::Div128);
            static constexpr auto Div256 = HPRE::val(E::Div256);
            static constexpr auto Div512 = HPRE::val(E::Div512);
        };

        /// APB low-speed prescaler (APB1)
        struct PPRE1 : hwreg::Field<CFGR2, 0x00000070u, Rcc_enums::CFGR2_PPRE1_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::CFGR2_PPRE1_E;
            static constexpr auto Div1 = PPRE1::val(E::Div1);
            static constexpr auto Div2 = PPRE1::val(E::Div2);
            static constexpr auto Div4 = PPRE1::val(E::Div4);
            static constexpr auto Div8 = PPRE1::val(E::Div8);
            static constexpr auto Div16 = PPRE1::val(E::Div16);
        };

        /// APB high-speed prescaler (APB2)
        struct PPRE2 : hwreg::Field<CFGR2, 0x00000700u, Rcc_enums::CFGR2_PPRE2_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::CFGR2_PPRE2_E;
            static constexpr auto Div1 = PPRE2::val(E::Div1);
            static constexpr auto Div2 = PPRE2::val(E::Div2);
            static constexpr auto Div4 = PPRE2::val(E::Div4);
            static constexpr auto Div8 = PPRE2::val(E::Div8);
            static constexpr auto Div16 = PPRE2::val(E::Div16);
        };

        /// APB low-speed prescaler (APB3)
        struct PPRE3 : hwreg::Field<CFGR2, 0x00007000u, Rcc_enums::CFGR2_PPRE3_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::CFGR2_PPRE3_E;
            static constexpr auto Div1 = PPRE3::val(E::Div1);
            static constexpr auto Div2 = PPRE3::val(E::Div2);
            static constexpr auto Div4 = PPRE3::val(E::Div4);
            static constexpr auto Div8 = PPRE3::val(E::Div8);
            static constexpr auto Div16 = PPRE3::val(E::Div16);
        };

        /// AHB1 clock disable
        struct AHB1DIS : hwreg::Field<CFGR2, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = AHB1DIS::val(true);
            static constexpr auto Clr = AHB1DIS::val(false);
        };

        /// AHB2 clock disable
        struct AHB2DIS : hwreg::Field<CFGR2, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = AHB2DIS::val(true);
            static constexpr auto Clr = AHB2DIS::val(false);
        };

        /// AHB4 clock disable
        struct AHB4DIS : hwreg::Field<CFGR2, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = AHB4DIS::val(true);
            static constexpr auto Clr = AHB4DIS::val(false);
        };

        /// APB1 clock disable value
        struct APB1DIS : hwreg::Field<CFGR2, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = APB1DIS::val(true);
            static constexpr auto Clr = APB1DIS::val(false);
        };

        /// APB2 clock disable value
        struct APB2DIS : hwreg::Field<CFGR2, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = APB2DIS::val(true);
            static constexpr auto Clr = APB2DIS::val(false);
        };

        /// APB3 clock disable value.
        struct APB3DIS : hwreg::Field<CFGR2, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = APB3DIS::val(true);
            static constexpr auto Clr = APB3DIS::val(false);
        };
    };

    /// RCC PLL clock source selection register
    struct PLL1CFGR : hwreg::Reg<Base + 0x028u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// PLL1M and PLLs clock source selection
        struct PLL1SRC : hwreg::Field<PLL1CFGR, 0x00000003u, Rcc_enums::PLL1CFGR_PLL1SRC_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::PLL1CFGR_PLL1SRC_E;
            static constexpr auto None = PLL1SRC::val(E::None);
            static constexpr auto HSI = PLL1SRC::val(E::HSI);
            static constexpr auto CSI = PLL1SRC::val(E::CSI);
            static constexpr auto HSE = PLL1SRC::val(E::HSE);
        };

        /// PLL1 input frequency range
        struct PLL1RGE : hwreg::Field<PLL1CFGR, 0x0000000cu, Rcc_enums::PLL1CFGR_PLL1RGE_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::PLL1CFGR_PLL1RGE_E;
            static constexpr auto MHz1_2 = PLL1RGE::val(E::MHz1_2);
            static constexpr auto MHz2_4 = PLL1RGE::val(E::MHz2_4);
            static constexpr auto MHz4_8 = PLL1RGE::val(E::MHz4_8);
            static constexpr auto MHz8_16 = PLL1RGE::val(E::MHz8_16);
        };

        /// PLL1 fractional latch enable
        struct PLL1FRACEN : hwreg::Field<PLL1CFGR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL1FRACEN::val(true);
            static constexpr auto Clr = PLL1FRACEN::val(false);
        };

        /// PLL1 VCO selection
        struct PLL1VCOSEL : hwreg::Field<PLL1CFGR, 0x00000020u, Rcc_enums::PLL1CFGR_PLL1VCOSEL_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::PLL1CFGR_PLL1VCOSEL_E;
            static constexpr auto Wide = PLL1VCOSEL::val(E::Wide);
            static constexpr auto Medium = PLL1VCOSEL::val(E::Medium);
        };

        /// PLL reference prescaler M: division factor 1..63 (0 = PLL off, set via reset value)
        struct PLL1M : hwreg::Field<PLL1CFGR, 0x00003f00u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 63>> {};

        /// PLL1 DIVP divider output enable
        struct PLL1PEN : hwreg::Field<PLL1CFGR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL1PEN::val(true);
            static constexpr auto Clr = PLL1PEN::val(false);
        };

        /// PLL1 DIVQ divider output enable
        struct PLL1QEN : hwreg::Field<PLL1CFGR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL1QEN::val(true);
            static constexpr auto Clr = PLL1QEN::val(false);
        };

        /// PLL1 DIVR divider output enable
        struct PLL1REN : hwreg::Field<PLL1CFGR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL1REN::val(true);
            static constexpr auto Clr = PLL1REN::val(false);
        };
    };

    /// RCC PLL clock source selection register
    struct PLL2CFGR : hwreg::Reg<Base + 0x02cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// PLL2M and PLLs clock source selection
        struct PLL2SRC : hwreg::Field<PLL2CFGR, 0x00000003u, Rcc_enums::PLL2CFGR_PLL2SRC_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::PLL2CFGR_PLL2SRC_E;
            static constexpr auto None = PLL2SRC::val(E::None);
            static constexpr auto HSI = PLL2SRC::val(E::HSI);
            static constexpr auto CSI = PLL2SRC::val(E::CSI);
            static constexpr auto HSE = PLL2SRC::val(E::HSE);
        };

        /// PLL2 input frequency range
        struct PLL2RGE : hwreg::Field<PLL2CFGR, 0x0000000cu, Rcc_enums::PLL2CFGR_PLL2RGE_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::PLL2CFGR_PLL2RGE_E;
            static constexpr auto MHz1_2 = PLL2RGE::val(E::MHz1_2);
            static constexpr auto MHz2_4 = PLL2RGE::val(E::MHz2_4);
            static constexpr auto MHz4_8 = PLL2RGE::val(E::MHz4_8);
            static constexpr auto MHz8_16 = PLL2RGE::val(E::MHz8_16);
        };

        /// PLL2 fractional latch enable
        struct PLL2FRACEN : hwreg::Field<PLL2CFGR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL2FRACEN::val(true);
            static constexpr auto Clr = PLL2FRACEN::val(false);
        };

        /// PLL2 VCO selection
        struct PLL2VCOSEL : hwreg::Field<PLL2CFGR, 0x00000020u, Rcc_enums::PLL2CFGR_PLL2VCOSEL_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::PLL2CFGR_PLL2VCOSEL_E;
            static constexpr auto Wide = PLL2VCOSEL::val(E::Wide);
            static constexpr auto Medium = PLL2VCOSEL::val(E::Medium);
        };

        /// PLL reference prescaler M: division factor 1..63 (0 = PLL off, set via reset value)
        struct PLL2M : hwreg::Field<PLL2CFGR, 0x00003f00u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 63>> {};

        /// PLL2 DIVP divider output enable
        struct PLL2PEN : hwreg::Field<PLL2CFGR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL2PEN::val(true);
            static constexpr auto Clr = PLL2PEN::val(false);
        };

        /// PLL2 DIVQ divider output enable
        struct PLL2QEN : hwreg::Field<PLL2CFGR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL2QEN::val(true);
            static constexpr auto Clr = PLL2QEN::val(false);
        };

        /// PLL2 DIVR divider output enable
        struct PLL2REN : hwreg::Field<PLL2CFGR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL2REN::val(true);
            static constexpr auto Clr = PLL2REN::val(false);
        };
    };

    /// RCC PLL clock source selection register
    struct PLL3CFGR : hwreg::Reg<Base + 0x030u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// PLL3M and PLLs clock source selection
        struct PLL3SRC : hwreg::Field<PLL3CFGR, 0x00000003u, Rcc_enums::PLL3CFGR_PLL3SRC_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::PLL3CFGR_PLL3SRC_E;
            static constexpr auto None = PLL3SRC::val(E::None);
            static constexpr auto HSI = PLL3SRC::val(E::HSI);
            static constexpr auto CSI = PLL3SRC::val(E::CSI);
            static constexpr auto HSE = PLL3SRC::val(E::HSE);
        };

        /// PLL3 input frequency range
        struct PLL3RGE : hwreg::Field<PLL3CFGR, 0x0000000cu, Rcc_enums::PLL3CFGR_PLL3RGE_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::PLL3CFGR_PLL3RGE_E;
            static constexpr auto MHz1_2 = PLL3RGE::val(E::MHz1_2);
            static constexpr auto MHz2_4 = PLL3RGE::val(E::MHz2_4);
            static constexpr auto MHz4_8 = PLL3RGE::val(E::MHz4_8);
            static constexpr auto MHz8_16 = PLL3RGE::val(E::MHz8_16);
        };

        /// PLL3 fractional latch enable
        struct PLL3FRACEN : hwreg::Field<PLL3CFGR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL3FRACEN::val(true);
            static constexpr auto Clr = PLL3FRACEN::val(false);
        };

        /// PLL3 VCO selection
        struct PLL3VCOSEL : hwreg::Field<PLL3CFGR, 0x00000020u, Rcc_enums::PLL3CFGR_PLL3VCOSEL_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::PLL3CFGR_PLL3VCOSEL_E;
            static constexpr auto Wide = PLL3VCOSEL::val(E::Wide);
            static constexpr auto Medium = PLL3VCOSEL::val(E::Medium);
        };

        /// PLL reference prescaler M: division factor 1..63 (0 = PLL off, set via reset value)
        struct PLL3M : hwreg::Field<PLL3CFGR, 0x00003f00u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 63>> {};

        /// PLL3 DIVP divider output enable
        struct PLL3PEN : hwreg::Field<PLL3CFGR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL3PEN::val(true);
            static constexpr auto Clr = PLL3PEN::val(false);
        };

        /// PLL3 DIVQ divider output enable
        struct PLL3QEN : hwreg::Field<PLL3CFGR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL3QEN::val(true);
            static constexpr auto Clr = PLL3QEN::val(false);
        };

        /// PLL3 DIVR divider output enable
        struct PLL3REN : hwreg::Field<PLL3CFGR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL3REN::val(true);
            static constexpr auto Clr = PLL3REN::val(false);
        };
    };

    /// RCC PLL1 dividers register
    struct PLL1DIVR : hwreg::Reg<Base + 0x034u, 0x01010280u, hwreg::Access::ReadWrite>
    {
        /// VCO multiplication factor N (4..512)
        struct PLL1N : hwreg::Field<PLL1DIVR, 0x000001ffu, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<4, 512>, -1> {};

        /// P output divider (2..128, even only - RM0481: odd factors not allowed)
        struct PLL1P : hwreg::Field<PLL1DIVR, 0x0000fe00u, uint32_t, hwreg::Access::ReadWrite, hwreg::EvenRange<2, 128>, -1> {};

        /// Q output divider (1..128)
        struct PLL1Q : hwreg::Field<PLL1DIVR, 0x007f0000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 128>, -1> {};

        /// R output divider (1..128)
        struct PLL1R : hwreg::Field<PLL1DIVR, 0x7f000000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 128>, -1> {};
    };

    /// RCC PLL1 fractional divider register
    struct PLL1FRACR : hwreg::Reg<Base + 0x038u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// fractional part of the multiplication factor for PLL1 VCO
        struct PLL1FRACN : hwreg::Field<PLL1FRACR, 0x0000fff8u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RCC PLL1 dividers register
    struct PLL2DIVR : hwreg::Reg<Base + 0x03cu, 0x01010280u, hwreg::Access::ReadWrite>
    {
        /// VCO multiplication factor N (4..512)
        struct PLL2N : hwreg::Field<PLL2DIVR, 0x000001ffu, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<4, 512>, -1> {};

        /// P output divider (1..128)
        struct PLL2P : hwreg::Field<PLL2DIVR, 0x0000fe00u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 128>, -1> {};

        /// Q output divider (1..128)
        struct PLL2Q : hwreg::Field<PLL2DIVR, 0x007f0000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 128>, -1> {};

        /// R output divider (1..128)
        struct PLL2R : hwreg::Field<PLL2DIVR, 0x7f000000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 128>, -1> {};
    };

    /// RCC PLL2 fractional divider register
    struct PLL2FRACR : hwreg::Reg<Base + 0x040u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// fractional part of the multiplication factor for PLL2 VCO
        struct PLL2FRACN : hwreg::Field<PLL2FRACR, 0x0000fff8u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RCC PLL3 dividers register
    struct PLL3DIVR : hwreg::Reg<Base + 0x044u, 0x01010280u, hwreg::Access::ReadWrite>
    {
        /// VCO multiplication factor N (4..512)
        struct PLL3N : hwreg::Field<PLL3DIVR, 0x000001ffu, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<4, 512>, -1> {};

        /// P output divider (1..128)
        struct PLL3P : hwreg::Field<PLL3DIVR, 0x0000fe00u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 128>, -1> {};

        /// Q output divider (1..128)
        struct PLL3Q : hwreg::Field<PLL3DIVR, 0x007f0000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 128>, -1> {};

        /// R output divider (1..128)
        struct PLL3R : hwreg::Field<PLL3DIVR, 0x7f000000u, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<1, 128>, -1> {};
    };

    /// RCC PLL3 fractional divider register
    struct PLL3FRACR : hwreg::Reg<Base + 0x048u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// fractional part of the multiplication factor for PLL3 VCO
        struct PLL3FRACN : hwreg::Field<PLL3FRACR, 0x0000fff8u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RCC clock source interrupt enable register
    struct CIER : hwreg::Reg<Base + 0x050u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// LSI ready interrupt enable
        struct LSIRDYIE : hwreg::Field<CIER, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSIRDYIE::val(true);
            static constexpr auto Clr = LSIRDYIE::val(false);
        };

        /// LSE ready interrupt enable
        struct LSERDYIE : hwreg::Field<CIER, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSERDYIE::val(true);
            static constexpr auto Clr = LSERDYIE::val(false);
        };

        /// CSI ready interrupt enable
        struct CSIRDYIE : hwreg::Field<CIER, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CSIRDYIE::val(true);
            static constexpr auto Clr = CSIRDYIE::val(false);
        };

        /// HSI ready interrupt enable
        struct HSIRDYIE : hwreg::Field<CIER, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSIRDYIE::val(true);
            static constexpr auto Clr = HSIRDYIE::val(false);
        };

        /// HSE ready interrupt enable
        struct HSERDYIE : hwreg::Field<CIER, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSERDYIE::val(true);
            static constexpr auto Clr = HSERDYIE::val(false);
        };

        /// HSI48 ready interrupt enable
        struct HSI48RDYIE : hwreg::Field<CIER, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSI48RDYIE::val(true);
            static constexpr auto Clr = HSI48RDYIE::val(false);
        };

        /// PLL1 ready interrupt enable
        struct PLL1RDYIE : hwreg::Field<CIER, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL1RDYIE::val(true);
            static constexpr auto Clr = PLL1RDYIE::val(false);
        };

        /// PLL2 ready interrupt enable
        struct PLL2RDYIE : hwreg::Field<CIER, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL2RDYIE::val(true);
            static constexpr auto Clr = PLL2RDYIE::val(false);
        };

        /// PLL3 ready interrupt enable
        struct PLL3RDYIE : hwreg::Field<CIER, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL3RDYIE::val(true);
            static constexpr auto Clr = PLL3RDYIE::val(false);
        };
    };

    /// RCC clock source interrupt flag register
    struct CIFR : hwreg::Reg<Base + 0x054u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// LSI ready interrupt flag
        struct LSIRDYF : hwreg::Field<CIFR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = LSIRDYF::is(true);
            static constexpr auto Clr = LSIRDYF::is(false);
        };

        /// LSE ready interrupt flag
        struct LSERDYF : hwreg::Field<CIFR, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = LSERDYF::is(true);
            static constexpr auto Clr = LSERDYF::is(false);
        };

        /// CSI ready interrupt flag
        struct CSIRDYF : hwreg::Field<CIFR, 0x00000004u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = CSIRDYF::is(true);
            static constexpr auto Clr = CSIRDYF::is(false);
        };

        /// HSI ready interrupt flag
        struct HSIRDYF : hwreg::Field<CIFR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HSIRDYF::is(true);
            static constexpr auto Clr = HSIRDYF::is(false);
        };

        /// HSE ready interrupt flag
        struct HSERDYF : hwreg::Field<CIFR, 0x00000010u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HSERDYF::is(true);
            static constexpr auto Clr = HSERDYF::is(false);
        };

        /// HSI48 ready interrupt flag
        struct HSI48RDYF : hwreg::Field<CIFR, 0x00000020u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HSI48RDYF::is(true);
            static constexpr auto Clr = HSI48RDYF::is(false);
        };

        /// PLL1 ready interrupt flag
        struct PLL1RDYF : hwreg::Field<CIFR, 0x00000040u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PLL1RDYF::is(true);
            static constexpr auto Clr = PLL1RDYF::is(false);
        };

        /// PLL2 ready interrupt flag
        struct PLL2RDYF : hwreg::Field<CIFR, 0x00000080u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PLL2RDYF::is(true);
            static constexpr auto Clr = PLL2RDYF::is(false);
        };

        /// PLL3 ready interrupt flag
        struct PLL3RDYF : hwreg::Field<CIFR, 0x00000100u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PLL3RDYF::is(true);
            static constexpr auto Clr = PLL3RDYF::is(false);
        };

        /// HSE clock security system interrupt flag
        struct HSECSSF : hwreg::Field<CIFR, 0x00000400u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = HSECSSF::is(true);
            static constexpr auto Clr = HSECSSF::is(false);
        };
    };

    /// RCC clock source interrupt clear register
    struct CICR : hwreg::Reg<Base + 0x058u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// LSI ready interrupt clear
        struct LSIRDYC : hwreg::Field<CICR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSIRDYC::val(true);
            static constexpr auto Clr = LSIRDYC::val(false);
        };

        /// LSE ready interrupt clear
        struct LSERDYC : hwreg::Field<CICR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSERDYC::val(true);
            static constexpr auto Clr = LSERDYC::val(false);
        };

        /// HSI ready interrupt clear
        struct CSIRDYC : hwreg::Field<CICR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CSIRDYC::val(true);
            static constexpr auto Clr = CSIRDYC::val(false);
        };

        /// HSI ready interrupt clear
        struct HSIRDYC : hwreg::Field<CICR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSIRDYC::val(true);
            static constexpr auto Clr = HSIRDYC::val(false);
        };

        /// HSE ready interrupt clear
        struct HSERDYC : hwreg::Field<CICR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSERDYC::val(true);
            static constexpr auto Clr = HSERDYC::val(false);
        };

        /// HSI48 ready interrupt clear
        struct HSI48RDYC : hwreg::Field<CICR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSI48RDYC::val(true);
            static constexpr auto Clr = HSI48RDYC::val(false);
        };

        /// PLL1 ready interrupt clear
        struct PLL1RDYC : hwreg::Field<CICR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL1RDYC::val(true);
            static constexpr auto Clr = PLL1RDYC::val(false);
        };

        /// PLL2 ready interrupt clear
        struct PLL2RDYC : hwreg::Field<CICR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL2RDYC::val(true);
            static constexpr auto Clr = PLL2RDYC::val(false);
        };

        /// PLL3 ready interrupt clear
        struct PLL3RDYC : hwreg::Field<CICR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL3RDYC::val(true);
            static constexpr auto Clr = PLL3RDYC::val(false);
        };

        /// HSE clock security system interrupt clear
        struct HSECSSC : hwreg::Field<CICR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSECSSC::val(true);
            static constexpr auto Clr = HSECSSC::val(false);
        };
    };

    /// RCC AHB1 reset register
    struct AHB1RSTR : hwreg::Reg<Base + 0x060u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// GPDMA1 block reset
        struct GPDMA1RST : hwreg::Field<AHB1RSTR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPDMA1RST::val(true);
            static constexpr auto Clr = GPDMA1RST::val(false);
        };

        /// GPDMA2 block reset
        struct GPDMA2RST : hwreg::Field<AHB1RSTR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPDMA2RST::val(true);
            static constexpr auto Clr = GPDMA2RST::val(false);
        };

        /// CRC block reset Set and reset by software.
        struct CRCRST : hwreg::Field<AHB1RSTR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CRCRST::val(true);
            static constexpr auto Clr = CRCRST::val(false);
        };

        /// CORDIC block reset
        struct CORDICRST : hwreg::Field<AHB1RSTR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CORDICRST::val(true);
            static constexpr auto Clr = CORDICRST::val(false);
        };

        /// FMAC block reset
        struct FMACRST : hwreg::Field<AHB1RSTR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FMACRST::val(true);
            static constexpr auto Clr = FMACRST::val(false);
        };

        /// RAMCFG block reset
        struct RAMCFGRST : hwreg::Field<AHB1RSTR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RAMCFGRST::val(true);
            static constexpr auto Clr = RAMCFGRST::val(false);
        };

        /// ETHRST block reset
        struct ETHRST : hwreg::Field<AHB1RSTR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ETHRST::val(true);
            static constexpr auto Clr = ETHRST::val(false);
        };
    };

    /// RCC AHB2 peripheral reset register
    struct AHB2RSTR : hwreg::Reg<Base + 0x064u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// GPIOA block reset
        struct GPIOARST : hwreg::Field<AHB2RSTR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOARST::val(true);
            static constexpr auto Clr = GPIOARST::val(false);
        };

        /// GPIOB block reset
        struct GPIOBRST : hwreg::Field<AHB2RSTR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOBRST::val(true);
            static constexpr auto Clr = GPIOBRST::val(false);
        };

        /// GPIOC block reset
        struct GPIOCRST : hwreg::Field<AHB2RSTR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOCRST::val(true);
            static constexpr auto Clr = GPIOCRST::val(false);
        };

        /// GPIOD block reset
        struct GPIODRST : hwreg::Field<AHB2RSTR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIODRST::val(true);
            static constexpr auto Clr = GPIODRST::val(false);
        };

        /// GPIOE block reset
        struct GPIOERST : hwreg::Field<AHB2RSTR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOERST::val(true);
            static constexpr auto Clr = GPIOERST::val(false);
        };

        /// GPIOF block reset
        struct GPIOFRST : hwreg::Field<AHB2RSTR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOFRST::val(true);
            static constexpr auto Clr = GPIOFRST::val(false);
        };

        /// GPIOG block reset
        struct GPIOGRST : hwreg::Field<AHB2RSTR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOGRST::val(true);
            static constexpr auto Clr = GPIOGRST::val(false);
        };

        /// GPIOH block reset
        struct GPIOHRST : hwreg::Field<AHB2RSTR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOHRST::val(true);
            static constexpr auto Clr = GPIOHRST::val(false);
        };

        /// GPIOI block reset
        struct GPIOIRST : hwreg::Field<AHB2RSTR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOIRST::val(true);
            static constexpr auto Clr = GPIOIRST::val(false);
        };

        /// ADC1 and 2 blocks reset
        struct ADCRST : hwreg::Field<AHB2RSTR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ADCRST::val(true);
            static constexpr auto Clr = ADCRST::val(false);
        };

        /// DAC block reset
        struct DAC1RST : hwreg::Field<AHB2RSTR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DAC1RST::val(true);
            static constexpr auto Clr = DAC1RST::val(false);
        };

        /// digital camera interface block reset (DCMI or PSSI depending which interface is active)
        struct DCMI_PSSIRST : hwreg::Field<AHB2RSTR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DCMI_PSSIRST::val(true);
            static constexpr auto Clr = DCMI_PSSIRST::val(false);
        };

        /// AES block reset
        struct AESRST : hwreg::Field<AHB2RSTR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = AESRST::val(true);
            static constexpr auto Clr = AESRST::val(false);
        };

        /// HASH block reset
        struct HASHRST : hwreg::Field<AHB2RSTR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HASHRST::val(true);
            static constexpr auto Clr = HASHRST::val(false);
        };

        /// RNG block reset
        struct RNGRST : hwreg::Field<AHB2RSTR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RNGRST::val(true);
            static constexpr auto Clr = RNGRST::val(false);
        };

        /// PKA block reset
        struct PKARST : hwreg::Field<AHB2RSTR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PKARST::val(true);
            static constexpr auto Clr = PKARST::val(false);
        };

        /// SAES block reset
        struct SAESRST : hwreg::Field<AHB2RSTR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SAESRST::val(true);
            static constexpr auto Clr = SAESRST::val(false);
        };
    };

    /// RCC AHB4 peripheral reset register
    struct AHB4RSTR : hwreg::Reg<Base + 0x06cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// OTFDEC1 block reset
        struct OTFDEC1RST : hwreg::Field<AHB4RSTR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OTFDEC1RST::val(true);
            static constexpr auto Clr = OTFDEC1RST::val(false);
        };

        /// SDMMC1 and SDMMC1 delay blocks reset
        struct SDMMC1RST : hwreg::Field<AHB4RSTR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SDMMC1RST::val(true);
            static constexpr auto Clr = SDMMC1RST::val(false);
        };

        /// FMC block reset
        struct FMCRST : hwreg::Field<AHB4RSTR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FMCRST::val(true);
            static constexpr auto Clr = FMCRST::val(false);
        };

        /// OCTOSPI1 block reset
        struct OCTOSPI1RST : hwreg::Field<AHB4RSTR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OCTOSPI1RST::val(true);
            static constexpr auto Clr = OCTOSPI1RST::val(false);
        };
    };

    /// RCC APB1 peripheral low reset register
    struct APB1LRSTR : hwreg::Reg<Base + 0x074u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// TIM2 block reset
        struct TIM2RST : hwreg::Field<APB1LRSTR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM2RST::val(true);
            static constexpr auto Clr = TIM2RST::val(false);
        };

        /// TIM3 block reset
        struct TIM3RST : hwreg::Field<APB1LRSTR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM3RST::val(true);
            static constexpr auto Clr = TIM3RST::val(false);
        };

        /// TIM4 block reset
        struct TIM4RST : hwreg::Field<APB1LRSTR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM4RST::val(true);
            static constexpr auto Clr = TIM4RST::val(false);
        };

        /// TIM5 block reset
        struct TIM5RST : hwreg::Field<APB1LRSTR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM5RST::val(true);
            static constexpr auto Clr = TIM5RST::val(false);
        };

        /// TIM6 block reset
        struct TIM6RST : hwreg::Field<APB1LRSTR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM6RST::val(true);
            static constexpr auto Clr = TIM6RST::val(false);
        };

        /// TIM7 block reset
        struct TIM7RST : hwreg::Field<APB1LRSTR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM7RST::val(true);
            static constexpr auto Clr = TIM7RST::val(false);
        };

        /// TIM12 block reset
        struct TIM12RST : hwreg::Field<APB1LRSTR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM12RST::val(true);
            static constexpr auto Clr = TIM12RST::val(false);
        };

        /// SPI2 block reset
        struct SPI2RST : hwreg::Field<APB1LRSTR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI2RST::val(true);
            static constexpr auto Clr = SPI2RST::val(false);
        };

        /// SPI3 block reset
        struct SPI3RST : hwreg::Field<APB1LRSTR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI3RST::val(true);
            static constexpr auto Clr = SPI3RST::val(false);
        };

        /// USART2 block reset
        struct USART2RST : hwreg::Field<APB1LRSTR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART2RST::val(true);
            static constexpr auto Clr = USART2RST::val(false);
        };

        /// USART3 block reset
        struct USART3RST : hwreg::Field<APB1LRSTR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART3RST::val(true);
            static constexpr auto Clr = USART3RST::val(false);
        };

        /// UART4 block reset
        struct UART4RST : hwreg::Field<APB1LRSTR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART4RST::val(true);
            static constexpr auto Clr = UART4RST::val(false);
        };

        /// UART5 block reset
        struct UART5RST : hwreg::Field<APB1LRSTR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART5RST::val(true);
            static constexpr auto Clr = UART5RST::val(false);
        };

        /// I2C1 block reset
        struct I2C1RST : hwreg::Field<APB1LRSTR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I2C1RST::val(true);
            static constexpr auto Clr = I2C1RST::val(false);
        };

        /// I2C2 block reset
        struct I2C2RST : hwreg::Field<APB1LRSTR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I2C2RST::val(true);
            static constexpr auto Clr = I2C2RST::val(false);
        };

        /// I3C1 block reset
        struct I3C1RST : hwreg::Field<APB1LRSTR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I3C1RST::val(true);
            static constexpr auto Clr = I3C1RST::val(false);
        };

        /// CRS block reset
        struct CRSRST : hwreg::Field<APB1LRSTR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CRSRST::val(true);
            static constexpr auto Clr = CRSRST::val(false);
        };

        /// USART6 block reset
        struct USART6RST : hwreg::Field<APB1LRSTR, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART6RST::val(true);
            static constexpr auto Clr = USART6RST::val(false);
        };

        /// USART10 block reset
        struct USART10RST : hwreg::Field<APB1LRSTR, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART10RST::val(true);
            static constexpr auto Clr = USART10RST::val(false);
        };

        /// USART11 block reset
        struct USART11RST : hwreg::Field<APB1LRSTR, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART11RST::val(true);
            static constexpr auto Clr = USART11RST::val(false);
        };

        /// HDMI-CEC block reset
        struct CECRST : hwreg::Field<APB1LRSTR, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CECRST::val(true);
            static constexpr auto Clr = CECRST::val(false);
        };

        /// UART7 block reset
        struct UART7RST : hwreg::Field<APB1LRSTR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART7RST::val(true);
            static constexpr auto Clr = UART7RST::val(false);
        };

        /// UART8 block reset
        struct UART8RST : hwreg::Field<APB1LRSTR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART8RST::val(true);
            static constexpr auto Clr = UART8RST::val(false);
        };
    };

    /// RCC APB1 peripheral high reset register
    struct APB1HRSTR : hwreg::Reg<Base + 0x078u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// UART9 block reset
        struct UART9RST : hwreg::Field<APB1HRSTR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART9RST::val(true);
            static constexpr auto Clr = UART9RST::val(false);
        };

        /// UART12 block reset
        struct UART12RST : hwreg::Field<APB1HRSTR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART12RST::val(true);
            static constexpr auto Clr = UART12RST::val(false);
        };

        /// DTS block reset
        struct DTSRST : hwreg::Field<APB1HRSTR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DTSRST::val(true);
            static constexpr auto Clr = DTSRST::val(false);
        };

        /// LPTIM2 block reset
        struct LPTIM2RST : hwreg::Field<APB1HRSTR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM2RST::val(true);
            static constexpr auto Clr = LPTIM2RST::val(false);
        };

        /// FDCAN1 and FDCAN2 blocks reset
        struct FDCANRST : hwreg::Field<APB1HRSTR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FDCANRST::val(true);
            static constexpr auto Clr = FDCANRST::val(false);
        };

        /// UCPD1 block reset
        struct UCPD1RST : hwreg::Field<APB1HRSTR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UCPD1RST::val(true);
            static constexpr auto Clr = UCPD1RST::val(false);
        };
    };

    /// RCC APB2 peripheral reset register
    struct APB2RSTR : hwreg::Reg<Base + 0x07cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// TIM1 block reset
        struct TIM1RST : hwreg::Field<APB2RSTR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM1RST::val(true);
            static constexpr auto Clr = TIM1RST::val(false);
        };

        /// SPI1 block reset
        struct SPI1RST : hwreg::Field<APB2RSTR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI1RST::val(true);
            static constexpr auto Clr = SPI1RST::val(false);
        };

        /// TIM8 block reset
        struct TIM8RST : hwreg::Field<APB2RSTR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM8RST::val(true);
            static constexpr auto Clr = TIM8RST::val(false);
        };

        /// USART1 block reset
        struct USART1RST : hwreg::Field<APB2RSTR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART1RST::val(true);
            static constexpr auto Clr = USART1RST::val(false);
        };

        /// TIM15 block reset
        struct TIM15RST : hwreg::Field<APB2RSTR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM15RST::val(true);
            static constexpr auto Clr = TIM15RST::val(false);
        };

        /// SPI4 block reset
        struct SPI4RST : hwreg::Field<APB2RSTR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI4RST::val(true);
            static constexpr auto Clr = SPI4RST::val(false);
        };

        /// SPI6 block reset
        struct SPI6RST : hwreg::Field<APB2RSTR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI6RST::val(true);
            static constexpr auto Clr = SPI6RST::val(false);
        };

        /// SAI1 block reset
        struct SAI1RST : hwreg::Field<APB2RSTR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SAI1RST::val(true);
            static constexpr auto Clr = SAI1RST::val(false);
        };

        /// SAI2 block reset
        struct SAI2RST : hwreg::Field<APB2RSTR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SAI2RST::val(true);
            static constexpr auto Clr = SAI2RST::val(false);
        };

        /// USB block reset
        struct USBRST : hwreg::Field<APB2RSTR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USBRST::val(true);
            static constexpr auto Clr = USBRST::val(false);
        };
    };

    /// RCC APB3 peripheral reset register
    struct APB3RSTR : hwreg::Reg<Base + 0x080u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// LPUART1 block reset
        struct LPUART1RST : hwreg::Field<APB3RSTR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPUART1RST::val(true);
            static constexpr auto Clr = LPUART1RST::val(false);
        };

        /// I2C3 block reset
        struct I2C3RST : hwreg::Field<APB3RSTR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I2C3RST::val(true);
            static constexpr auto Clr = I2C3RST::val(false);
        };

        /// I3C2 block reset
        struct I3C2RST : hwreg::Field<APB3RSTR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I3C2RST::val(true);
            static constexpr auto Clr = I3C2RST::val(false);
        };

        /// LPTIM1 block reset
        struct LPTIM1RST : hwreg::Field<APB3RSTR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM1RST::val(true);
            static constexpr auto Clr = LPTIM1RST::val(false);
        };

        /// LPTIM3 block reset
        struct LPTIM3RST : hwreg::Field<APB3RSTR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM3RST::val(true);
            static constexpr auto Clr = LPTIM3RST::val(false);
        };

        /// LPTIM4 block reset
        struct LPTIM4RST : hwreg::Field<APB3RSTR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM4RST::val(true);
            static constexpr auto Clr = LPTIM4RST::val(false);
        };

        /// LPTIM5 block reset
        struct LPTIM5RST : hwreg::Field<APB3RSTR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM5RST::val(true);
            static constexpr auto Clr = LPTIM5RST::val(false);
        };

        /// LPTIM6 block reset
        struct LPTIM6RST : hwreg::Field<APB3RSTR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM6RST::val(true);
            static constexpr auto Clr = LPTIM6RST::val(false);
        };

        /// VREFBUF block reset
        struct VREFRST : hwreg::Field<APB3RSTR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = VREFRST::val(true);
            static constexpr auto Clr = VREFRST::val(false);
        };
    };

    /// RCC AHB1 peripherals clock register
    struct AHB1ENR : hwreg::Reg<Base + 0x088u, 0xd0000100u, hwreg::Access::ReadWrite>
    {
        /// GPDMA1 clock enable
        struct GPDMA1EN : hwreg::Field<AHB1ENR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPDMA1EN::val(true);
            static constexpr auto Clr = GPDMA1EN::val(false);
        };

        /// GPDMA2 clock enable
        struct GPDMA2EN : hwreg::Field<AHB1ENR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPDMA2EN::val(true);
            static constexpr auto Clr = GPDMA2EN::val(false);
        };

        /// Flash interface clock enable
        struct FLITFEN : hwreg::Field<AHB1ENR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FLITFEN::val(true);
            static constexpr auto Clr = FLITFEN::val(false);
        };

        /// CRC clock enable
        struct CRCEN : hwreg::Field<AHB1ENR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CRCEN::val(true);
            static constexpr auto Clr = CRCEN::val(false);
        };

        /// CORDIC clock enable
        struct CORDICEN : hwreg::Field<AHB1ENR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CORDICEN::val(true);
            static constexpr auto Clr = CORDICEN::val(false);
        };

        /// FMAC clock enable
        struct FMACEN : hwreg::Field<AHB1ENR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FMACEN::val(true);
            static constexpr auto Clr = FMACEN::val(false);
        };

        /// RAMCFG clock enable
        struct RAMCFGEN : hwreg::Field<AHB1ENR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RAMCFGEN::val(true);
            static constexpr auto Clr = RAMCFGEN::val(false);
        };

        /// ETH clock enable
        struct ETHEN : hwreg::Field<AHB1ENR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ETHEN::val(true);
            static constexpr auto Clr = ETHEN::val(false);
        };

        /// ETHTX clock enable
        struct ETHTXEN : hwreg::Field<AHB1ENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ETHTXEN::val(true);
            static constexpr auto Clr = ETHTXEN::val(false);
        };

        /// ETHRX clock enable
        struct ETHRXEN : hwreg::Field<AHB1ENR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ETHRXEN::val(true);
            static constexpr auto Clr = ETHRXEN::val(false);
        };

        /// TZSC1 clock enable
        struct TZSC1EN : hwreg::Field<AHB1ENR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TZSC1EN::val(true);
            static constexpr auto Clr = TZSC1EN::val(false);
        };

        /// BKPRAM clock enable
        struct BKPRAMEN : hwreg::Field<AHB1ENR, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BKPRAMEN::val(true);
            static constexpr auto Clr = BKPRAMEN::val(false);
        };

        /// DCACHE clock enable
        struct DCACHEEN : hwreg::Field<AHB1ENR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DCACHEEN::val(true);
            static constexpr auto Clr = DCACHEEN::val(false);
        };

        /// SRAM1 clock enable
        struct SRAM1EN : hwreg::Field<AHB1ENR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM1EN::val(true);
            static constexpr auto Clr = SRAM1EN::val(false);
        };
    };

    /// RCC AHB2 peripheral clock register
    struct AHB2ENR : hwreg::Reg<Base + 0x08cu, 0xc0000000u, hwreg::Access::ReadWrite>
    {
        /// GPIOA clock enable
        struct GPIOAEN : hwreg::Field<AHB2ENR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOAEN::val(true);
            static constexpr auto Clr = GPIOAEN::val(false);
        };

        /// GPIOB clock enable
        struct GPIOBEN : hwreg::Field<AHB2ENR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOBEN::val(true);
            static constexpr auto Clr = GPIOBEN::val(false);
        };

        /// GPIOC clock enable
        struct GPIOCEN : hwreg::Field<AHB2ENR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOCEN::val(true);
            static constexpr auto Clr = GPIOCEN::val(false);
        };

        /// GPIOD clock enable
        struct GPIODEN : hwreg::Field<AHB2ENR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIODEN::val(true);
            static constexpr auto Clr = GPIODEN::val(false);
        };

        /// GPIOE clock enable
        struct GPIOEEN : hwreg::Field<AHB2ENR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOEEN::val(true);
            static constexpr auto Clr = GPIOEEN::val(false);
        };

        /// GPIOF clock enable
        struct GPIOFEN : hwreg::Field<AHB2ENR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOFEN::val(true);
            static constexpr auto Clr = GPIOFEN::val(false);
        };

        /// GPIOG clock enable
        struct GPIOGEN : hwreg::Field<AHB2ENR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOGEN::val(true);
            static constexpr auto Clr = GPIOGEN::val(false);
        };

        /// GPIOH clock enable
        struct GPIOHEN : hwreg::Field<AHB2ENR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOHEN::val(true);
            static constexpr auto Clr = GPIOHEN::val(false);
        };

        /// GPIOI clock enable
        struct GPIOIEN : hwreg::Field<AHB2ENR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOIEN::val(true);
            static constexpr auto Clr = GPIOIEN::val(false);
        };

        /// ADC1 and 2 peripherals clock enable
        struct ADCEN : hwreg::Field<AHB2ENR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ADCEN::val(true);
            static constexpr auto Clr = ADCEN::val(false);
        };

        /// DAC clock enable
        struct DAC1EN : hwreg::Field<AHB2ENR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DAC1EN::val(true);
            static constexpr auto Clr = DAC1EN::val(false);
        };

        /// digital camera interface clock enable (DCMI or PSSI depending which interface is active)
        struct DCMI_PSSIEN : hwreg::Field<AHB2ENR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DCMI_PSSIEN::val(true);
            static constexpr auto Clr = DCMI_PSSIEN::val(false);
        };

        /// AES clock enable
        struct AESEN : hwreg::Field<AHB2ENR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = AESEN::val(true);
            static constexpr auto Clr = AESEN::val(false);
        };

        /// HASH clock enable
        struct HASHEN : hwreg::Field<AHB2ENR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HASHEN::val(true);
            static constexpr auto Clr = HASHEN::val(false);
        };

        /// RNG clock enable
        struct RNGEN : hwreg::Field<AHB2ENR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RNGEN::val(true);
            static constexpr auto Clr = RNGEN::val(false);
        };

        /// PKA clock enable
        struct PKAEN : hwreg::Field<AHB2ENR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PKAEN::val(true);
            static constexpr auto Clr = PKAEN::val(false);
        };

        /// SAES clock enable
        struct SAESEN : hwreg::Field<AHB2ENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SAESEN::val(true);
            static constexpr auto Clr = SAESEN::val(false);
        };

        /// SRAM2 clock enable
        struct SRAM2EN : hwreg::Field<AHB2ENR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM2EN::val(true);
            static constexpr auto Clr = SRAM2EN::val(false);
        };

        /// SRAM3 clock enable
        struct SRAM3EN : hwreg::Field<AHB2ENR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM3EN::val(true);
            static constexpr auto Clr = SRAM3EN::val(false);
        };
    };

    /// RCC AHB4 peripheral clock register
    struct AHB4ENR : hwreg::Reg<Base + 0x094u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// OTFDEC1 clock enable
        struct OTFDEC1EN : hwreg::Field<AHB4ENR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OTFDEC1EN::val(true);
            static constexpr auto Clr = OTFDEC1EN::val(false);
        };

        /// SDMMC1 and SDMMC1 delay peripheral clock enable reset
        struct SDMMC1EN : hwreg::Field<AHB4ENR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SDMMC1EN::val(true);
            static constexpr auto Clr = SDMMC1EN::val(false);
        };

        /// FMC clock enable
        struct FMCEN : hwreg::Field<AHB4ENR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FMCEN::val(true);
            static constexpr auto Clr = FMCEN::val(false);
        };

        /// OCTOSPI1 clock enable
        struct OCTOSPI1EN : hwreg::Field<AHB4ENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OCTOSPI1EN::val(true);
            static constexpr auto Clr = OCTOSPI1EN::val(false);
        };
    };

    /// RCC APB1 peripheral clock register
    struct APB1LENR : hwreg::Reg<Base + 0x09cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// TIM2 clock enable
        struct TIM2EN : hwreg::Field<APB1LENR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM2EN::val(true);
            static constexpr auto Clr = TIM2EN::val(false);
        };

        /// TIM3 clock enable
        struct TIM3EN : hwreg::Field<APB1LENR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM3EN::val(true);
            static constexpr auto Clr = TIM3EN::val(false);
        };

        /// TIM4 clock enable
        struct TIM4EN : hwreg::Field<APB1LENR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM4EN::val(true);
            static constexpr auto Clr = TIM4EN::val(false);
        };

        /// TIM5 clock enable
        struct TIM5EN : hwreg::Field<APB1LENR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM5EN::val(true);
            static constexpr auto Clr = TIM5EN::val(false);
        };

        /// TIM6 clock enable
        struct TIM6EN : hwreg::Field<APB1LENR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM6EN::val(true);
            static constexpr auto Clr = TIM6EN::val(false);
        };

        /// TIM7 clock enable
        struct TIM7EN : hwreg::Field<APB1LENR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM7EN::val(true);
            static constexpr auto Clr = TIM7EN::val(false);
        };

        /// TIM12 clock enable
        struct TIM12EN : hwreg::Field<APB1LENR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM12EN::val(true);
            static constexpr auto Clr = TIM12EN::val(false);
        };

        /// WWDG clock enable
        struct WWDGEN : hwreg::Field<APB1LENR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WWDGEN::val(true);
            static constexpr auto Clr = WWDGEN::val(false);
        };

        /// SPI2 clock enable
        struct SPI2EN : hwreg::Field<APB1LENR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI2EN::val(true);
            static constexpr auto Clr = SPI2EN::val(false);
        };

        /// SPI3 clock enable
        struct SPI3EN : hwreg::Field<APB1LENR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI3EN::val(true);
            static constexpr auto Clr = SPI3EN::val(false);
        };

        /// USART2 clock enable
        struct USART2EN : hwreg::Field<APB1LENR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART2EN::val(true);
            static constexpr auto Clr = USART2EN::val(false);
        };

        /// USART3 clock enable
        struct USART3EN : hwreg::Field<APB1LENR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART3EN::val(true);
            static constexpr auto Clr = USART3EN::val(false);
        };

        /// UART4 clock enable
        struct UART4EN : hwreg::Field<APB1LENR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART4EN::val(true);
            static constexpr auto Clr = UART4EN::val(false);
        };

        /// UART5 clock enable
        struct UART5EN : hwreg::Field<APB1LENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART5EN::val(true);
            static constexpr auto Clr = UART5EN::val(false);
        };

        /// I2C1 clock enable
        struct I2C1EN : hwreg::Field<APB1LENR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I2C1EN::val(true);
            static constexpr auto Clr = I2C1EN::val(false);
        };

        /// I2C2 clock enable
        struct I2C2EN : hwreg::Field<APB1LENR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I2C2EN::val(true);
            static constexpr auto Clr = I2C2EN::val(false);
        };

        /// I3C1 clock enable
        struct I3C1EN : hwreg::Field<APB1LENR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I3C1EN::val(true);
            static constexpr auto Clr = I3C1EN::val(false);
        };

        /// CRS clock enable
        struct CRSEN : hwreg::Field<APB1LENR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CRSEN::val(true);
            static constexpr auto Clr = CRSEN::val(false);
        };

        /// USART6 clock enable
        struct USART6EN : hwreg::Field<APB1LENR, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART6EN::val(true);
            static constexpr auto Clr = USART6EN::val(false);
        };

        /// USART10 clock enable
        struct USART10EN : hwreg::Field<APB1LENR, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART10EN::val(true);
            static constexpr auto Clr = USART10EN::val(false);
        };

        /// USART11 clock enable
        struct USART11EN : hwreg::Field<APB1LENR, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART11EN::val(true);
            static constexpr auto Clr = USART11EN::val(false);
        };

        /// HDMI-CEC clock enable
        struct CECEN : hwreg::Field<APB1LENR, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CECEN::val(true);
            static constexpr auto Clr = CECEN::val(false);
        };

        /// UART7 clock enable
        struct UART7EN : hwreg::Field<APB1LENR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART7EN::val(true);
            static constexpr auto Clr = UART7EN::val(false);
        };

        /// UART8 clock enable
        struct UART8EN : hwreg::Field<APB1LENR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART8EN::val(true);
            static constexpr auto Clr = UART8EN::val(false);
        };
    };

    /// RCC APB1 peripheral clock register
    struct APB1HENR : hwreg::Reg<Base + 0x0a0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// UART9 clock enable
        struct UART9EN : hwreg::Field<APB1HENR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART9EN::val(true);
            static constexpr auto Clr = UART9EN::val(false);
        };

        /// UART12 clock enable
        struct UART12EN : hwreg::Field<APB1HENR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART12EN::val(true);
            static constexpr auto Clr = UART12EN::val(false);
        };

        /// DTS clock enable
        struct DTSEN : hwreg::Field<APB1HENR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DTSEN::val(true);
            static constexpr auto Clr = DTSEN::val(false);
        };

        /// LPTIM2 clock enable
        struct LPTIM2EN : hwreg::Field<APB1HENR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM2EN::val(true);
            static constexpr auto Clr = LPTIM2EN::val(false);
        };

        /// FDCAN1 and FDCAN2 peripheral clock enable
        struct FDCANEN : hwreg::Field<APB1HENR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FDCANEN::val(true);
            static constexpr auto Clr = FDCANEN::val(false);
        };

        /// UCPD1 clock enable
        struct UCPD1EN : hwreg::Field<APB1HENR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UCPD1EN::val(true);
            static constexpr auto Clr = UCPD1EN::val(false);
        };
    };

    /// RCC APB2 peripheral clock register
    struct APB2ENR : hwreg::Reg<Base + 0x0a4u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// TIM1 clock enable
        struct TIM1EN : hwreg::Field<APB2ENR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM1EN::val(true);
            static constexpr auto Clr = TIM1EN::val(false);
        };

        /// SPI1 clock enable
        struct SPI1EN : hwreg::Field<APB2ENR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI1EN::val(true);
            static constexpr auto Clr = SPI1EN::val(false);
        };

        /// TIM8 clock enable
        struct TIM8EN : hwreg::Field<APB2ENR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM8EN::val(true);
            static constexpr auto Clr = TIM8EN::val(false);
        };

        /// USART1 clock enable
        struct USART1EN : hwreg::Field<APB2ENR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART1EN::val(true);
            static constexpr auto Clr = USART1EN::val(false);
        };

        /// TIM15 clock enable
        struct TIM15EN : hwreg::Field<APB2ENR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM15EN::val(true);
            static constexpr auto Clr = TIM15EN::val(false);
        };

        /// SPI4 clock enable
        struct SPI4EN : hwreg::Field<APB2ENR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI4EN::val(true);
            static constexpr auto Clr = SPI4EN::val(false);
        };

        /// SPI6 clock enable
        struct SPI6EN : hwreg::Field<APB2ENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI6EN::val(true);
            static constexpr auto Clr = SPI6EN::val(false);
        };

        /// SAI1 clock enable
        struct SAI1EN : hwreg::Field<APB2ENR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SAI1EN::val(true);
            static constexpr auto Clr = SAI1EN::val(false);
        };

        /// SAI2 clock enable
        struct SAI2EN : hwreg::Field<APB2ENR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SAI2EN::val(true);
            static constexpr auto Clr = SAI2EN::val(false);
        };

        /// USB clock enable
        struct USBEN : hwreg::Field<APB2ENR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USBEN::val(true);
            static constexpr auto Clr = USBEN::val(false);
        };
    };

    /// RCC APB3 peripheral clock register
    struct APB3ENR : hwreg::Reg<Base + 0x0a8u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// SBS clock enable
        struct SBSEN : hwreg::Field<APB3ENR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SBSEN::val(true);
            static constexpr auto Clr = SBSEN::val(false);
        };

        /// LPUART1 clock enable
        struct LPUART1EN : hwreg::Field<APB3ENR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPUART1EN::val(true);
            static constexpr auto Clr = LPUART1EN::val(false);
        };

        /// I2C3 clock enable
        struct I2C3EN : hwreg::Field<APB3ENR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I2C3EN::val(true);
            static constexpr auto Clr = I2C3EN::val(false);
        };

        /// I3C2 clock enable
        struct I3C2EN : hwreg::Field<APB3ENR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I3C2EN::val(true);
            static constexpr auto Clr = I3C2EN::val(false);
        };

        /// LPTIM1 clock enable
        struct LPTIM1EN : hwreg::Field<APB3ENR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM1EN::val(true);
            static constexpr auto Clr = LPTIM1EN::val(false);
        };

        /// LPTIM3 clock enable
        struct LPTIM3EN : hwreg::Field<APB3ENR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM3EN::val(true);
            static constexpr auto Clr = LPTIM3EN::val(false);
        };

        /// LPTIM4 clock enable
        struct LPTIM4EN : hwreg::Field<APB3ENR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM4EN::val(true);
            static constexpr auto Clr = LPTIM4EN::val(false);
        };

        /// LPTIM5 clock enable
        struct LPTIM5EN : hwreg::Field<APB3ENR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM5EN::val(true);
            static constexpr auto Clr = LPTIM5EN::val(false);
        };

        /// LPTIM6 clock enable
        struct LPTIM6EN : hwreg::Field<APB3ENR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM6EN::val(true);
            static constexpr auto Clr = LPTIM6EN::val(false);
        };

        /// VREFBUF clock enable
        struct VREFBUFEN : hwreg::Field<APB3ENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = VREFBUFEN::val(true);
            static constexpr auto Clr = VREFBUFEN::val(false);
        };

        /// RTC APB interface clock enable
        struct RTCAPBEN : hwreg::Field<APB3ENR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RTCAPBEN::val(true);
            static constexpr auto Clr = RTCAPBEN::val(false);
        };
    };

    /// RCC AHB1 sleep clock register
    struct AHB1LPENR : hwreg::Reg<Base + 0x0b0u, 0xf1021103u, hwreg::Access::ReadWrite>
    {
        /// GPDMA1 clock enable during Sleep mode
        struct GPDMA1LPEN : hwreg::Field<AHB1LPENR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPDMA1LPEN::val(true);
            static constexpr auto Clr = GPDMA1LPEN::val(false);
        };

        /// GPDMA2 clock enable during Sleep mode
        struct GPDMA2LPEN : hwreg::Field<AHB1LPENR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPDMA2LPEN::val(true);
            static constexpr auto Clr = GPDMA2LPEN::val(false);
        };

        /// Flash interface (FLITF) clock enable during Sleep mode
        struct FLITFLPEN : hwreg::Field<AHB1LPENR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FLITFLPEN::val(true);
            static constexpr auto Clr = FLITFLPEN::val(false);
        };

        /// CRC clock enable during Sleep mode
        struct CRCLPEN : hwreg::Field<AHB1LPENR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CRCLPEN::val(true);
            static constexpr auto Clr = CRCLPEN::val(false);
        };

        /// CORDIC clock enable during Sleep mode
        struct CORDICLPEN : hwreg::Field<AHB1LPENR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CORDICLPEN::val(true);
            static constexpr auto Clr = CORDICLPEN::val(false);
        };

        /// FMAC clock enable during Sleep mode
        struct FMACLPEN : hwreg::Field<AHB1LPENR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FMACLPEN::val(true);
            static constexpr auto Clr = FMACLPEN::val(false);
        };

        /// RAMCFG clock enable during Sleep mode
        struct RAMCFGLPEN : hwreg::Field<AHB1LPENR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RAMCFGLPEN::val(true);
            static constexpr auto Clr = RAMCFGLPEN::val(false);
        };

        /// ETH clock enable during Sleep mode
        struct ETHLPEN : hwreg::Field<AHB1LPENR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ETHLPEN::val(true);
            static constexpr auto Clr = ETHLPEN::val(false);
        };

        /// ETHTX clock enable during Sleep mode
        struct ETHTXLPEN : hwreg::Field<AHB1LPENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ETHTXLPEN::val(true);
            static constexpr auto Clr = ETHTXLPEN::val(false);
        };

        /// ETHRX clock enable during Sleep mode
        struct ETHRXLPEN : hwreg::Field<AHB1LPENR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ETHRXLPEN::val(true);
            static constexpr auto Clr = ETHRXLPEN::val(false);
        };

        /// TZSC1 clock enable during Sleep mode
        struct TZSC1LPEN : hwreg::Field<AHB1LPENR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TZSC1LPEN::val(true);
            static constexpr auto Clr = TZSC1LPEN::val(false);
        };

        /// BKPRAM clock enable during Sleep mode
        struct BKPRAMLPEN : hwreg::Field<AHB1LPENR, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BKPRAMLPEN::val(true);
            static constexpr auto Clr = BKPRAMLPEN::val(false);
        };

        /// ICACHE clock enable during Sleep mode
        struct ICACHELPEN : hwreg::Field<AHB1LPENR, 0x20000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ICACHELPEN::val(true);
            static constexpr auto Clr = ICACHELPEN::val(false);
        };

        /// DCACHE clock enable during Sleep mode
        struct DCACHELPEN : hwreg::Field<AHB1LPENR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DCACHELPEN::val(true);
            static constexpr auto Clr = DCACHELPEN::val(false);
        };

        /// SRAM1 clock enable during Sleep mode
        struct SRAM1LPEN : hwreg::Field<AHB1LPENR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM1LPEN::val(true);
            static constexpr auto Clr = SRAM1LPEN::val(false);
        };
    };

    /// RCC AHB2 sleep clock register
    struct AHB2LPENR : hwreg::Reg<Base + 0x0b4u, 0xc01f1cffu, hwreg::Access::ReadWrite>
    {
        /// GPIOA clock enable during Sleep mode
        struct GPIOALPEN : hwreg::Field<AHB2LPENR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOALPEN::val(true);
            static constexpr auto Clr = GPIOALPEN::val(false);
        };

        /// GPIOB clock enable during Sleep mode
        struct GPIOBLPEN : hwreg::Field<AHB2LPENR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOBLPEN::val(true);
            static constexpr auto Clr = GPIOBLPEN::val(false);
        };

        /// GPIOC clock enable during Sleep mode
        struct GPIOCLPEN : hwreg::Field<AHB2LPENR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOCLPEN::val(true);
            static constexpr auto Clr = GPIOCLPEN::val(false);
        };

        /// GPIOD clock enable during Sleep mode
        struct GPIODLPEN : hwreg::Field<AHB2LPENR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIODLPEN::val(true);
            static constexpr auto Clr = GPIODLPEN::val(false);
        };

        /// GPIOE clock enable during Sleep mode
        struct GPIOELPEN : hwreg::Field<AHB2LPENR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOELPEN::val(true);
            static constexpr auto Clr = GPIOELPEN::val(false);
        };

        /// GPIOF clock enable during Sleep mode
        struct GPIOFLPEN : hwreg::Field<AHB2LPENR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOFLPEN::val(true);
            static constexpr auto Clr = GPIOFLPEN::val(false);
        };

        /// GPIOG clock enable during Sleep mode
        struct GPIOGLPEN : hwreg::Field<AHB2LPENR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOGLPEN::val(true);
            static constexpr auto Clr = GPIOGLPEN::val(false);
        };

        /// GPIOH clock enable during Sleep mode
        struct GPIOHLPEN : hwreg::Field<AHB2LPENR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOHLPEN::val(true);
            static constexpr auto Clr = GPIOHLPEN::val(false);
        };

        /// GPIOI clock enable during Sleep mode
        struct GPIOILPEN : hwreg::Field<AHB2LPENR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = GPIOILPEN::val(true);
            static constexpr auto Clr = GPIOILPEN::val(false);
        };

        /// ADC1 and 2 peripherals clock enable during Sleep mode
        struct ADCLPEN : hwreg::Field<AHB2LPENR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ADCLPEN::val(true);
            static constexpr auto Clr = ADCLPEN::val(false);
        };

        /// DAC clock enable during Sleep mode
        struct DAC1LPEN : hwreg::Field<AHB2LPENR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DAC1LPEN::val(true);
            static constexpr auto Clr = DAC1LPEN::val(false);
        };

        /// digital camera interface clock enable during Sleep mode (DCMI or PSSI depending which interface is active)
        struct DCMI_PSSILPEN : hwreg::Field<AHB2LPENR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DCMI_PSSILPEN::val(true);
            static constexpr auto Clr = DCMI_PSSILPEN::val(false);
        };

        /// AES clock enable during Sleep mode
        struct AESLPEN : hwreg::Field<AHB2LPENR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = AESLPEN::val(true);
            static constexpr auto Clr = AESLPEN::val(false);
        };

        /// HASH clock enable during Sleep mode
        struct HASHLPEN : hwreg::Field<AHB2LPENR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HASHLPEN::val(true);
            static constexpr auto Clr = HASHLPEN::val(false);
        };

        /// RNG clock enable during Sleep mode
        struct RNGLPEN : hwreg::Field<AHB2LPENR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RNGLPEN::val(true);
            static constexpr auto Clr = RNGLPEN::val(false);
        };

        /// PKA clock enable during Sleep mode
        struct PKALPEN : hwreg::Field<AHB2LPENR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PKALPEN::val(true);
            static constexpr auto Clr = PKALPEN::val(false);
        };

        /// SAES clock enable during Sleep mode
        struct SAESLPEN : hwreg::Field<AHB2LPENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SAESLPEN::val(true);
            static constexpr auto Clr = SAESLPEN::val(false);
        };

        /// SRAM2 clock enable during Sleep mode
        struct SRAM2LPEN : hwreg::Field<AHB2LPENR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM2LPEN::val(true);
            static constexpr auto Clr = SRAM2LPEN::val(false);
        };

        /// SRAM3 clock enable during Sleep mode
        struct SRAM3LPEN : hwreg::Field<AHB2LPENR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM3LPEN::val(true);
            static constexpr auto Clr = SRAM3LPEN::val(false);
        };
    };

    /// RCC AHB4 sleep clock register
    struct AHB4LPENR : hwreg::Reg<Base + 0x0bcu, 0x00110880u, hwreg::Access::ReadWrite>
    {
        /// OTFDEC1 clock enable during Sleep mode
        struct OTFDEC1LPEN : hwreg::Field<AHB4LPENR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OTFDEC1LPEN::val(true);
            static constexpr auto Clr = OTFDEC1LPEN::val(false);
        };

        /// SDMMC1 and SDMMC1 delay peripheral clock enable during Sleep mode
        struct SDMMC1LPEN : hwreg::Field<AHB4LPENR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SDMMC1LPEN::val(true);
            static constexpr auto Clr = SDMMC1LPEN::val(false);
        };

        /// FMC clock enable during Sleep mode
        struct FMCLPEN : hwreg::Field<AHB4LPENR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FMCLPEN::val(true);
            static constexpr auto Clr = FMCLPEN::val(false);
        };

        /// OCTOSPI1 clock enable during Sleep mode
        struct OCTOSPI1LPEN : hwreg::Field<AHB4LPENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OCTOSPI1LPEN::val(true);
            static constexpr auto Clr = OCTOSPI1LPEN::val(false);
        };
    };

    /// RCC APB1 sleep clock register
    struct APB1LLPENR : hwreg::Reg<Base + 0x0c4u, 0x13fec87fu, hwreg::Access::ReadWrite>
    {
        /// TIM2 clock enable during Sleep mode
        struct TIM2LPEN : hwreg::Field<APB1LLPENR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM2LPEN::val(true);
            static constexpr auto Clr = TIM2LPEN::val(false);
        };

        /// TIM3 clock enable during Sleep mode
        struct TIM3LPEN : hwreg::Field<APB1LLPENR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM3LPEN::val(true);
            static constexpr auto Clr = TIM3LPEN::val(false);
        };

        /// TIM4 clock enable during Sleep mode
        struct TIM4LPEN : hwreg::Field<APB1LLPENR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM4LPEN::val(true);
            static constexpr auto Clr = TIM4LPEN::val(false);
        };

        /// TIM5 clock enable during Sleep mode
        struct TIM5LPEN : hwreg::Field<APB1LLPENR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM5LPEN::val(true);
            static constexpr auto Clr = TIM5LPEN::val(false);
        };

        /// TIM6 clock enable during Sleep mode
        struct TIM6LPEN : hwreg::Field<APB1LLPENR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM6LPEN::val(true);
            static constexpr auto Clr = TIM6LPEN::val(false);
        };

        /// TIM7 clock enable during Sleep mode
        struct TIM7LPEN : hwreg::Field<APB1LLPENR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM7LPEN::val(true);
            static constexpr auto Clr = TIM7LPEN::val(false);
        };

        /// TIM12 clock enable during Sleep mode
        struct TIM12LPEN : hwreg::Field<APB1LLPENR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM12LPEN::val(true);
            static constexpr auto Clr = TIM12LPEN::val(false);
        };

        /// WWDG clock enable during Sleep mode
        struct WWDGLPEN : hwreg::Field<APB1LLPENR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WWDGLPEN::val(true);
            static constexpr auto Clr = WWDGLPEN::val(false);
        };

        /// SPI2 clock enable during Sleep mode
        struct SPI2LPEN : hwreg::Field<APB1LLPENR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI2LPEN::val(true);
            static constexpr auto Clr = SPI2LPEN::val(false);
        };

        /// SPI3 clock enable during Sleep mode
        struct SPI3LPEN : hwreg::Field<APB1LLPENR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI3LPEN::val(true);
            static constexpr auto Clr = SPI3LPEN::val(false);
        };

        /// USART2 clock enable during Sleep mode
        struct USART2LPEN : hwreg::Field<APB1LLPENR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART2LPEN::val(true);
            static constexpr auto Clr = USART2LPEN::val(false);
        };

        /// USART3 clock enable during Sleep mode
        struct USART3LPEN : hwreg::Field<APB1LLPENR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART3LPEN::val(true);
            static constexpr auto Clr = USART3LPEN::val(false);
        };

        /// UART4 clock enable during Sleep mode
        struct UART4LPEN : hwreg::Field<APB1LLPENR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART4LPEN::val(true);
            static constexpr auto Clr = UART4LPEN::val(false);
        };

        /// UART5 clock enable during Sleep mode
        struct UART5LPEN : hwreg::Field<APB1LLPENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART5LPEN::val(true);
            static constexpr auto Clr = UART5LPEN::val(false);
        };

        /// I2C1 clock enable during Sleep mode
        struct I2C1LPEN : hwreg::Field<APB1LLPENR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I2C1LPEN::val(true);
            static constexpr auto Clr = I2C1LPEN::val(false);
        };

        /// I2C2 clock enable during Sleep mode
        struct I2C2LPEN : hwreg::Field<APB1LLPENR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I2C2LPEN::val(true);
            static constexpr auto Clr = I2C2LPEN::val(false);
        };

        /// I3C1 clock enable during Sleep mode
        struct I3C1LPEN : hwreg::Field<APB1LLPENR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I3C1LPEN::val(true);
            static constexpr auto Clr = I3C1LPEN::val(false);
        };

        /// CRS clock enable during Sleep mode
        struct CRSLPEN : hwreg::Field<APB1LLPENR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CRSLPEN::val(true);
            static constexpr auto Clr = CRSLPEN::val(false);
        };

        /// USART6 clock enable during Sleep mode
        struct USART6LPEN : hwreg::Field<APB1LLPENR, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART6LPEN::val(true);
            static constexpr auto Clr = USART6LPEN::val(false);
        };

        /// USART10 clock enable during Sleep mode
        struct USART10LPEN : hwreg::Field<APB1LLPENR, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART10LPEN::val(true);
            static constexpr auto Clr = USART10LPEN::val(false);
        };

        /// USART11 clock enable during Sleep mode
        struct USART11LPEN : hwreg::Field<APB1LLPENR, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART11LPEN::val(true);
            static constexpr auto Clr = USART11LPEN::val(false);
        };

        /// HDMI-CEC clock enable during Sleep mode
        struct CECLPEN : hwreg::Field<APB1LLPENR, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CECLPEN::val(true);
            static constexpr auto Clr = CECLPEN::val(false);
        };

        /// UART7 clock enable during Sleep mode
        struct UART7LPEN : hwreg::Field<APB1LLPENR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART7LPEN::val(true);
            static constexpr auto Clr = UART7LPEN::val(false);
        };

        /// UART8 clock enable during Sleep mode
        struct UART8LPEN : hwreg::Field<APB1LLPENR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART8LPEN::val(true);
            static constexpr auto Clr = UART8LPEN::val(false);
        };
    };

    /// RCC APB1 sleep clock register
    struct APB1HLPENR : hwreg::Reg<Base + 0x0c8u, 0x40800228u, hwreg::Access::ReadWrite>
    {
        /// UART9 clock enable during Sleep mode
        struct UART9LPEN : hwreg::Field<APB1HLPENR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART9LPEN::val(true);
            static constexpr auto Clr = UART9LPEN::val(false);
        };

        /// UART12 clock enable during Sleep mode
        struct UART12LPEN : hwreg::Field<APB1HLPENR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UART12LPEN::val(true);
            static constexpr auto Clr = UART12LPEN::val(false);
        };

        /// DTS clock enable during Sleep mode
        struct DTSLPEN : hwreg::Field<APB1HLPENR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DTSLPEN::val(true);
            static constexpr auto Clr = DTSLPEN::val(false);
        };

        /// LPTIM2 clock enable during Sleep mode
        struct LPTIM2LPEN : hwreg::Field<APB1HLPENR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM2LPEN::val(true);
            static constexpr auto Clr = LPTIM2LPEN::val(false);
        };

        /// FDCAN1 and FDCAN2 peripheral clock enable during Sleep mode
        struct FDCANLPEN : hwreg::Field<APB1HLPENR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FDCANLPEN::val(true);
            static constexpr auto Clr = FDCANLPEN::val(false);
        };

        /// UCPD1 clock enable during Sleep mode
        struct UCPD1LPEN : hwreg::Field<APB1HLPENR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UCPD1LPEN::val(true);
            static constexpr auto Clr = UCPD1LPEN::val(false);
        };
    };

    /// RCC APB2 sleep clock register
    struct APB2LPENR : hwreg::Reg<Base + 0x0ccu, 0x01097800u, hwreg::Access::ReadWrite>
    {
        /// TIM1 clock enable during Sleep mode
        struct TIM1LPEN : hwreg::Field<APB2LPENR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM1LPEN::val(true);
            static constexpr auto Clr = TIM1LPEN::val(false);
        };

        /// SPI1 clock enable during Sleep mode
        struct SPI1LPEN : hwreg::Field<APB2LPENR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI1LPEN::val(true);
            static constexpr auto Clr = SPI1LPEN::val(false);
        };

        /// TIM8 clock enable during Sleep mode
        struct TIM8LPEN : hwreg::Field<APB2LPENR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM8LPEN::val(true);
            static constexpr auto Clr = TIM8LPEN::val(false);
        };

        /// USART1 clock enable during Sleep mode
        struct USART1LPEN : hwreg::Field<APB2LPENR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USART1LPEN::val(true);
            static constexpr auto Clr = USART1LPEN::val(false);
        };

        /// TIM15 clock enable during Sleep mode
        struct TIM15LPEN : hwreg::Field<APB2LPENR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIM15LPEN::val(true);
            static constexpr auto Clr = TIM15LPEN::val(false);
        };

        /// SPI4 clock enable during Sleep mode
        struct SPI4LPEN : hwreg::Field<APB2LPENR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI4LPEN::val(true);
            static constexpr auto Clr = SPI4LPEN::val(false);
        };

        /// SPI6 clock enable during Sleep mode
        struct SPI6LPEN : hwreg::Field<APB2LPENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPI6LPEN::val(true);
            static constexpr auto Clr = SPI6LPEN::val(false);
        };

        /// SAI1 clock enable during Sleep mode
        struct SAI1LPEN : hwreg::Field<APB2LPENR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SAI1LPEN::val(true);
            static constexpr auto Clr = SAI1LPEN::val(false);
        };

        /// SAI2 clock enable during Sleep mode
        struct SAI2LPEN : hwreg::Field<APB2LPENR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SAI2LPEN::val(true);
            static constexpr auto Clr = SAI2LPEN::val(false);
        };

        /// USB clock enable during Sleep mode
        struct USBLPEN : hwreg::Field<APB2LPENR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USBLPEN::val(true);
            static constexpr auto Clr = USBLPEN::val(false);
        };
    };

    /// RCC APB3 sleep clock register
    struct APB3LPENR : hwreg::Reg<Base + 0x0d0u, 0x0030fae2u, hwreg::Access::ReadWrite>
    {
        /// SBS clock enable during Sleep mode
        struct SBSLPEN : hwreg::Field<APB3LPENR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SBSLPEN::val(true);
            static constexpr auto Clr = SBSLPEN::val(false);
        };

        /// LPUART1 clock enable during Sleep mode
        struct LPUART1LPEN : hwreg::Field<APB3LPENR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPUART1LPEN::val(true);
            static constexpr auto Clr = LPUART1LPEN::val(false);
        };

        /// I2C3 clock enable during Sleep mode
        struct I2C3LPEN : hwreg::Field<APB3LPENR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I2C3LPEN::val(true);
            static constexpr auto Clr = I2C3LPEN::val(false);
        };

        /// I3C2 clock enable during Sleep mode
        struct I3C2LPEN : hwreg::Field<APB3LPENR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = I3C2LPEN::val(true);
            static constexpr auto Clr = I3C2LPEN::val(false);
        };

        /// LPTIM1 clock enable during Sleep mode
        struct LPTIM1LPEN : hwreg::Field<APB3LPENR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM1LPEN::val(true);
            static constexpr auto Clr = LPTIM1LPEN::val(false);
        };

        /// LPTIM3 clock enable during Sleep mode
        struct LPTIM3LPEN : hwreg::Field<APB3LPENR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM3LPEN::val(true);
            static constexpr auto Clr = LPTIM3LPEN::val(false);
        };

        /// LPTIM4 clock enable during Sleep mode
        struct LPTIM4LPEN : hwreg::Field<APB3LPENR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM4LPEN::val(true);
            static constexpr auto Clr = LPTIM4LPEN::val(false);
        };

        /// LPTIM5 clock enable during Sleep mode
        struct LPTIM5LPEN : hwreg::Field<APB3LPENR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM5LPEN::val(true);
            static constexpr auto Clr = LPTIM5LPEN::val(false);
        };

        /// LPTIM6 clock enable during Sleep mode
        struct LPTIM6LPEN : hwreg::Field<APB3LPENR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPTIM6LPEN::val(true);
            static constexpr auto Clr = LPTIM6LPEN::val(false);
        };

        /// VREFBUF clock enable during Sleep mode
        struct VREFLPEN : hwreg::Field<APB3LPENR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = VREFLPEN::val(true);
            static constexpr auto Clr = VREFLPEN::val(false);
        };

        /// RTC APB interface clock enable during Sleep mode
        struct RTCAPBLPEN : hwreg::Field<APB3LPENR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RTCAPBLPEN::val(true);
            static constexpr auto Clr = RTCAPBLPEN::val(false);
        };
    };

    /// RCC kernel clock configuration register
    struct CCIPR1 : hwreg::Reg<Base + 0x0d8u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// USART1 kernel clock source selection
        ///   0x0: rcc_pclk2 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct USART1SEL : hwreg::Field<CCIPR1, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};

        /// USART2 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct USART2SEL : hwreg::Field<CCIPR1, 0x00000038u, uint32_t, hwreg::Access::ReadWrite> {};

        /// USART3 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct USART3SEL : hwreg::Field<CCIPR1, 0x000001c0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// UART4 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct UART4SEL : hwreg::Field<CCIPR1, 0x00000e00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// UART5 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct UART5SEL : hwreg::Field<CCIPR1, 0x00007000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// USART6 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct USART6SEL : hwreg::Field<CCIPR1, 0x00038000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// UART7 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct UART7SEL : hwreg::Field<CCIPR1, 0x001c0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// UART8 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct UART8SEL : hwreg::Field<CCIPR1, 0x00e00000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// UART9 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct UART9SEL : hwreg::Field<CCIPR1, 0x07000000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// USART10 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct USART10SEL : hwreg::Field<CCIPR1, 0x38000000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// TIM12, TIM15 and LPTIM2 input capture source selection
        struct TIMICSEL : hwreg::Field<CCIPR1, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = TIMICSEL::val(true);
            static constexpr auto Clr = TIMICSEL::val(false);
        };
    };

    /// RCC kernel clock configuration register
    struct CCIPR2 : hwreg::Reg<Base + 0x0dcu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// USART11 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct USART11SEL : hwreg::Field<CCIPR2, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};

        /// UART12 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct UART12SEL : hwreg::Field<CCIPR2, 0x00000070u, uint32_t, hwreg::Access::ReadWrite> {};

        /// LPTIM1 kernel clock source selection
        ///   0x0: rcc_pclk3 selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_r_ck selected as kernel clock
        ///   0x3: lse_ker_ck selected as kernel clock
        ///   0x4: lsi_ker_ck selected as kernel clock
        ///   0x5: per_ck selected as kernel clock
        struct LPTIM1SEL : hwreg::Field<CCIPR2, 0x00000700u, uint32_t, hwreg::Access::ReadWrite> {};

        /// LPTIM2 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_r_ck selected as kernel clock
        ///   0x3: lse_ker_ck selected as kernel clock
        ///   0x4: lsi_ker_ck selected as kernel clock
        ///   0x5: per_ck selected as kernel clock
        struct LPTIM2SEL : hwreg::Field<CCIPR2, 0x00007000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// LPTIM3 kernel clock source selection
        ///   0x0: rcc_pclk3 selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_r_ck selected as kernel clock
        ///   0x3: lse_ker_ck selected as kernel clock
        ///   0x4: lsi_ker_ck selected as kernel clock
        ///   0x5: per_ck selected as kernel clock
        struct LPTIM3SEL : hwreg::Field<CCIPR2, 0x00070000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// LPTIM4 kernel clock source selection
        ///   0x0: rcc_pclk3 selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_r_ck selected as kernel clock
        ///   0x3: lse_ker_ck selected as kernel clock
        ///   0x4: lsi_ker_ck selected as kernel clock
        ///   0x5: per_ck selected as kernel clock
        struct LPTIM4SEL : hwreg::Field<CCIPR2, 0x00700000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// LPTIM5 kernel clock source selection
        ///   0x0: rcc_pclk3 selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_r_ck selected as kernel clock
        ///   0x3: lse_ker_ck selected as kernel clock
        ///   0x4: lsi_ker_ck selected as kernel clock
        ///   0x5: per_ck selected as kernel clock
        struct LPTIM5SEL : hwreg::Field<CCIPR2, 0x07000000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// LPTIM6 kernel clock source selection
        ///   0x0: rcc_pclk3 selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_r_ck selected as kernel clock
        ///   0x3: lse_ker_ck selected as kernel clock
        ///   0x4: lsi_ker_ck selected as kernel clock
        ///   0x5: per_ck selected as kernel clock
        struct LPTIM6SEL : hwreg::Field<CCIPR2, 0x70000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RCC kernel clock configuration register
    struct CCIPR3 : hwreg::Reg<Base + 0x0e0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// SPI1 kernel clock source selection
        ///   0x0: pll1_q_ck selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_p_ck selected as kernel clock
        ///   0x3: AUDIOCLK selected as kernel clock
        ///   0x4: per_ck selected as kernel clock
        struct SPI1SEL : hwreg::Field<CCIPR3, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};

        /// SPI2 kernel clock source selection
        ///   0x0: pll1_q_ck selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_p_ck selected as kernel clock
        ///   0x3: AUDIOCLK selected as kernel clock
        ///   0x4: per_ck selected as kernel clock
        struct SPI2SEL : hwreg::Field<CCIPR3, 0x00000038u, uint32_t, hwreg::Access::ReadWrite> {};

        /// SPI3 kernel clock source selection
        ///   0x0: pll1_q_ck selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_p_ck selected as kernel clock
        ///   0x3: AUDIOCLK selected as kernel clock
        ///   0x4: per_ck selected as kernel clock
        struct SPI3SEL : hwreg::Field<CCIPR3, 0x000001c0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// SPI4 kernel clock source selection
        ///   0x0: rcc_pclk2 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: hse_ck selected as kernel clock
        struct SPI4SEL : hwreg::Field<CCIPR3, 0x00000e00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// SPI6 kernel clock source selection
        ///   0x0: rcc_pclk2 selected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: hse_ck selected as kernel clock
        struct SPI6SEL : hwreg::Field<CCIPR3, 0x00038000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// LPUART1 kernel clock source selection
        ///   0x0: rcc_pclk3 s elected as kernel clock (default after reset)
        ///   0x1: pll2_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi_ker_ck selected as kernel clock
        ///   0x4: csi_ker_ck selected as kernel clock
        ///   0x5: lse_ck selected as kernel clock
        struct LPUART1SEL : hwreg::Field<CCIPR3, 0x07000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RCC kernel clock configuration register
    struct CCIPR4 : hwreg::Reg<Base + 0x0e4u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// OCTOSPI1 kernel clock source selection
        ///   0x0: rcc_hclk4 selected as kernel clock (default after reset)
        ///   0x1: pll1_q_ck selected as kernel clock
        ///   0x2: pll2_r_ck selected as kernel clock
        ///   0x3: per_ck selected as kernel clock
        struct OCTOSPI1SEL : hwreg::Field<CCIPR4, 0x00000003u, uint32_t, hwreg::Access::ReadWrite> {};

        /// SYSTICK clock source selection
        ///   0x0: rcc_hclk/8 selected as clock source (default after reset)
        ///   0x1: lsi_ker_ck[1] selected as clock source
        ///   0x2: lse_ck[1] selected as clock source
        struct SYSTICKSEL : hwreg::Field<CCIPR4, 0x0000000cu, uint32_t, hwreg::Access::ReadWrite> {};

        /// USB kernel clock source selection
        ///   0x0: no clock is selected as kernel clock (default after reset)
        ///   0x1: pll1_q_ck selected as kernel clock
        ///   0x2: pll3_q_ck selected as kernel clock
        ///   0x3: hsi48_ker_ck selected as kernel clock
        struct USBSEL : hwreg::Field<CCIPR4, 0x00000030u, uint32_t, hwreg::Access::ReadWrite> {};

        /// SDMMC1 kernel clock source selection
        struct SDMMC1SEL : hwreg::Field<CCIPR4, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SDMMC1SEL::val(true);
            static constexpr auto Clr = SDMMC1SEL::val(false);
        };

        /// I2C1 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll3_r_ck selected as kernel clock
        ///   0x2: hsi_ker_ck selected as kernel clock
        ///   0x3: csi_ker_ck selected as kernel clock
        struct I2C1SEL : hwreg::Field<CCIPR4, 0x00030000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// I2C2 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll3_r_ck selected as kernel clock
        ///   0x2: hsi_ker_ck selected as kernel clock
        ///   0x3: csi_ker_ck selected as kernel clock
        struct I2C2SEL : hwreg::Field<CCIPR4, 0x000c0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// I2C3 kernel clock source selection
        ///   0x0: rcc_pclk3 selected as kernel clock (default after reset)
        ///   0x1: pll3_r_ck selected as kernel clock
        ///   0x2: hsi_ker_ck selected as kernel clock
        ///   0x3: csi_ker_ck selected as kernel clock
        struct I2C3SEL : hwreg::Field<CCIPR4, 0x00300000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// I3C1 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll3_r_ck selected as kernel clock
        ///   0x2: hsi_ker_ck selected as kernel clock
        ///   0x3: no clock selected
        struct I3C1SEL : hwreg::Field<CCIPR4, 0x03000000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// I3C2 kernel clock source selection
        ///   0x0: rcc_pclk1 selected as kernel clock (default after reset)
        ///   0x1: pll3_r_ck selected as kernel clock
        ///   0x2: hsi_ker_ck selected as kernel clock
        ///   0x3: no clock selected
        struct I3C2SEL : hwreg::Field<CCIPR4, 0x0c000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RCC kernel clock configuration register
    struct CCIPR5 : hwreg::Reg<Base + 0x0e8u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// ADC and DAC kernel clock source selection
        ///   0x0: rcc_hclk selected as kernel clock (default after reset)
        ///   0x1: sys_ck selected as kernel clock
        ///   0x2: pll2_r_ck selected as kernel clock
        ///   0x3: hse_ck selected as kernel clock
        ///   0x4: hsi_ker_ck selected as kernel clock
        ///   0x5: csi_ker_ck selected as kernel clock
        struct ADCDACSEL : hwreg::Field<CCIPR5, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};

        /// DAC sample and hold clock
        struct DACSEL : hwreg::Field<CCIPR5, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DACSEL::val(true);
            static constexpr auto Clr = DACSEL::val(false);
        };

        /// RNG kernel clock source selection
        ///   0x0: hsi48_ker_ck selected as kernel clock (default after reset)
        ///   0x1: pll1_q_ck selected as kernel clock
        ///   0x2: lse_ck selected as kernel clock
        ///   0x3: lsi_ker_ck selected as kernel clock
        struct RNGSEL : hwreg::Field<CCIPR5, 0x00000030u, uint32_t, hwreg::Access::ReadWrite> {};

        /// HSMI-CEC kernel clock source selection
        ///   0x0: lse_ck selected as kernel clock (default after reset)
        ///   0x1: lsi_ker_ck selected as kernel clock
        ///   0x2: csi_ker_ck/122 selected as kernel clock
        struct CECSEL : hwreg::Field<CCIPR5, 0x000000c0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// FDCAN1 and FDCAN2 kernel clock source selection
        struct FDCANSEL : hwreg::Field<CCIPR5, 0x00000300u, Rcc_enums::CCIPR5_FDCANSEL_E, hwreg::Access::ReadWrite>
        {
            using E = Rcc_enums::CCIPR5_FDCANSEL_E;
            static constexpr auto HSE = FDCANSEL::val(E::HSE);
            static constexpr auto PLL1Q = FDCANSEL::val(E::PLL1Q);
            static constexpr auto PLL2Q = FDCANSEL::val(E::PLL2Q);
        };

        /// SAI1 kernel clock source selection
        ///   0x0: pll1_q_ck selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_p_ck selected as kernel clock
        ///   0x3: AUDIOCLK selected as kernel clock
        ///   0x4: per_ck selected as kernel clock
        struct SAI1SEL : hwreg::Field<CCIPR5, 0x00070000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// SAI2 kernel clock source selection
        ///   0x0: pll1_q_ck selected as kernel clock (default after reset)
        ///   0x1: pll2_p_ck selected as kernel clock
        ///   0x2: pll3_p_ck selected as kernel clock
        ///   0x3: AUDIOCLK selected as kernel clock
        ///   0x4: per_ck selected as kernel clock
        struct SAI2SEL : hwreg::Field<CCIPR5, 0x00380000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// per_ck clock source selection
        ///   0x0: hsi_ker_ck selected as kernel clock (default after reset)
        ///   0x1: csi_ker_ck selected as kernel clock
        ///   0x2: hse_ck selected as kernel clock
        struct CKPERSEL : hwreg::Field<CCIPR5, 0xc0000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// RCC Backup domain control register
    struct BDCR : hwreg::Reg<Base + 0x0f0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// LSE oscillator enabled
        struct LSEON : hwreg::Field<BDCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSEON::val(true);
            static constexpr auto Clr = LSEON::val(false);
        };

        /// LSE oscillator ready
        struct LSERDY : hwreg::Field<BDCR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSERDY::val(true);
            static constexpr auto Clr = LSERDY::val(false);
        };

        /// LSE oscillator bypass
        struct LSEBYP : hwreg::Field<BDCR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSEBYP::val(true);
            static constexpr auto Clr = LSEBYP::val(false);
        };

        /// LSE oscillator driving capability
        ///   0x0: lowest drive (default after Backup domain reset)
        ///   0x1: medium-low drive
        ///   0x2: medium-high drive
        ///   0x3: highest drive
        struct LSEDRV : hwreg::Field<BDCR, 0x00000018u, uint32_t, hwreg::Access::ReadWrite> {};

        /// LSE clock security system enable
        struct LSECSSON : hwreg::Field<BDCR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSECSSON::val(true);
            static constexpr auto Clr = LSECSSON::val(false);
        };

        /// LSE clock security system failure detection
        struct LSECSSD : hwreg::Field<BDCR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSECSSD::val(true);
            static constexpr auto Clr = LSECSSD::val(false);
        };

        /// low-speed external clock type in bypass mode
        struct LSEEXT : hwreg::Field<BDCR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSEEXT::val(true);
            static constexpr auto Clr = LSEEXT::val(false);
        };

        /// RTC clock source selection
        ///   0x0: no clock (default after Backup domain reset)
        ///   0x1: LSE selected as RTC clock
        ///   0x2: LSI selected as RTC clock
        ///   0x3: HSE divided by RTCPRE value selected as RTC clock
        struct RTCSEL : hwreg::Field<BDCR, 0x00000300u, uint32_t, hwreg::Access::ReadWrite> {};

        /// RTC clock enable
        struct RTCEN : hwreg::Field<BDCR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RTCEN::val(true);
            static constexpr auto Clr = RTCEN::val(false);
        };

        /// VSwitch domain software reset
        struct VSWRST : hwreg::Field<BDCR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = VSWRST::val(true);
            static constexpr auto Clr = VSWRST::val(false);
        };

        /// Low-speed clock output (LSCO) enable
        struct LSCOEN : hwreg::Field<BDCR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSCOEN::val(true);
            static constexpr auto Clr = LSCOEN::val(false);
        };

        /// Low-speed clock output selection
        struct LSCOSEL : hwreg::Field<BDCR, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSCOSEL::val(true);
            static constexpr auto Clr = LSCOSEL::val(false);
        };

        /// LSI oscillator enable
        struct LSION : hwreg::Field<BDCR, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSION::val(true);
            static constexpr auto Clr = LSION::val(false);
        };

        /// LSI oscillator ready
        struct LSIRDY : hwreg::Field<BDCR, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSIRDY::val(true);
            static constexpr auto Clr = LSIRDY::val(false);
        };
    };

    /// RCC reset status register
    struct RSR : hwreg::Reg<Base + 0x0f4u, 0x0c000000u, hwreg::Access::ReadWrite>
    {
        /// remove reset flag
        struct RMVF : hwreg::Field<RSR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RMVF::val(true);
            static constexpr auto Clr = RMVF::val(false);
        };

        /// pin reset flag (NRST)
        struct PINRSTF : hwreg::Field<RSR, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PINRSTF::val(true);
            static constexpr auto Clr = PINRSTF::val(false);
        };

        /// BOR reset flag
        struct BORRSTF : hwreg::Field<RSR, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BORRSTF::val(true);
            static constexpr auto Clr = BORRSTF::val(false);
        };

        /// system reset from CPU reset flag
        struct SFTRSTF : hwreg::Field<RSR, 0x10000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SFTRSTF::val(true);
            static constexpr auto Clr = SFTRSTF::val(false);
        };

        /// independent watchdog reset flag
        struct IWDGRSTF : hwreg::Field<RSR, 0x20000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IWDGRSTF::val(true);
            static constexpr auto Clr = IWDGRSTF::val(false);
        };

        /// window watchdog reset flag
        struct WWDGRSTF : hwreg::Field<RSR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WWDGRSTF::val(true);
            static constexpr auto Clr = WWDGRSTF::val(false);
        };

        /// Low-power reset flag
        struct LPWRRSTF : hwreg::Field<RSR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPWRRSTF::val(true);
            static constexpr auto Clr = LPWRRSTF::val(false);
        };
    };

    /// RCC secure configuration register
    struct SECCFGR : hwreg::Reg<Base + 0x110u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// HSI clock configuration and status bits security
        struct HSISEC : hwreg::Field<SECCFGR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSISEC::val(true);
            static constexpr auto Clr = HSISEC::val(false);
        };

        /// HSE clock configuration bits, status bits and HSE_CSS security
        struct HSESEC : hwreg::Field<SECCFGR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSESEC::val(true);
            static constexpr auto Clr = HSESEC::val(false);
        };

        /// CSI clock configuration and status bits security
        struct CSISEC : hwreg::Field<SECCFGR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CSISEC::val(true);
            static constexpr auto Clr = CSISEC::val(false);
        };

        /// LSI clock configuration and status bits security
        struct LSISEC : hwreg::Field<SECCFGR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSISEC::val(true);
            static constexpr auto Clr = LSISEC::val(false);
        };

        /// LSE clock configuration and status bits security
        struct LSESEC : hwreg::Field<SECCFGR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LSESEC::val(true);
            static constexpr auto Clr = LSESEC::val(false);
        };

        /// SYSCLK clock selection, STOPWUCK bit, clock output on MCO configuration security
        struct SYSCLKSEC : hwreg::Field<SECCFGR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SYSCLKSEC::val(true);
            static constexpr auto Clr = SYSCLKSEC::val(false);
        };

        /// AHBx/APBx prescaler configuration bits security
        struct PRESCSEC : hwreg::Field<SECCFGR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PRESCSEC::val(true);
            static constexpr auto Clr = PRESCSEC::val(false);
        };

        /// PLL1 clock configuration and status bits security
        struct PLL1SEC : hwreg::Field<SECCFGR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL1SEC::val(true);
            static constexpr auto Clr = PLL1SEC::val(false);
        };

        /// PLL2 clock configuration and status bits security
        struct PLL2SEC : hwreg::Field<SECCFGR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL2SEC::val(true);
            static constexpr auto Clr = PLL2SEC::val(false);
        };

        /// PLL3 clock configuration and status bits security
        struct PLL3SEC : hwreg::Field<SECCFGR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PLL3SEC::val(true);
            static constexpr auto Clr = PLL3SEC::val(false);
        };

        /// HSI48 clock configuration and status bits security
        struct HSI48SEC : hwreg::Field<SECCFGR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HSI48SEC::val(true);
            static constexpr auto Clr = HSI48SEC::val(false);
        };

        /// Remove reset flag security
        struct RMVFSEC : hwreg::Field<SECCFGR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RMVFSEC::val(true);
            static constexpr auto Clr = RMVFSEC::val(false);
        };

        /// per_ck selection security
        struct CKPERSELSEC : hwreg::Field<SECCFGR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CKPERSELSEC::val(true);
            static constexpr auto Clr = CKPERSELSEC::val(false);
        };
    };

    /// RCC privilege configuration register
    struct PRIVCFGR : hwreg::Reg<Base + 0x114u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// RCC secure functions privilege configuration
        struct SPRIV : hwreg::Field<PRIVCFGR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPRIV::val(true);
            static constexpr auto Clr = SPRIV::val(false);
        };

        /// RCC non-secure functions privilege configuration
        struct NSPRIV : hwreg::Field<PRIVCFGR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = NSPRIV::val(true);
            static constexpr auto Clr = NSPRIV::val(false);
        };
    };
};
} // namespace detail

/// RCC: RCC address block description
using rcc = detail::Rcc_<hwreg::secure ? 0x54020c00u : 0x44020c00u>;

} // namespace hw

#endif /* HWREG_HW_RCC_HPP_ */

// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: PWR - PWR address block description

#ifndef HWREG_HW_PWR_HPP_
#define HWREG_HW_PWR_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Pwr_enums
{
/// VOSCR.VOS: Voltage scaling (VOS3 = lowest power, VOS0 = highest frequency)
enum class VOSCR_VOS_E : uint32_t
{
    VOS3 = 0,  ///< scale 3 (default)
    VOS2 = 1,  ///< scale 2
    VOS1 = 2,  ///< scale 1
    VOS0 = 3,  ///< scale 0
};

/// VOSSR.ACTVOS: Voltage scaling currently applied to VCORE
enum class VOSSR_ACTVOS_E : uint32_t
{
    VOS3 = 0,  ///< VOS3 (lowest power)
    VOS2 = 1,  ///< VOS2
    VOS1 = 2,  ///< VOS1
    VOS0 = 3,  ///< VOS0 (highest frequency)
};
} // namespace Pwr_enums

template<uintptr_t Base>
struct Pwr_
{
    /// PWR power mode control register
    struct PMCR : hwreg::Reg<Base + 0x000u, 0x0000000cu, hwreg::Access::ReadWrite>
    {
        /// low-power mode selection
        struct LPMS : hwreg::Field<PMCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPMS::val(true);
            static constexpr auto Clr = LPMS::val(false);
        };

        /// system Stop mode voltage scaling selection
        ///   0x1: SVOS5 scale 5
        ///   0x2: SVOS4 scale 4
        ///   0x3: SVOS3 scale 3 (default)
        struct SVOS : hwreg::Field<PMCR, 0x0000000cu, uint32_t, hwreg::Access::ReadWrite> {};

        /// clear Standby and Stop flags (always read as 0)
        struct CSSF : hwreg::Field<PMCR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CSSF::val(true);
            static constexpr auto Clr = CSSF::val(false);
        };

        /// flash memory low-power mode in Stop mode
        struct FLPS : hwreg::Field<PMCR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FLPS::val(true);
            static constexpr auto Clr = FLPS::val(false);
        };

        /// analog switch VBOOST control
        struct BOOSTE : hwreg::Field<PMCR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BOOSTE::val(true);
            static constexpr auto Clr = BOOSTE::val(false);
        };

        /// analog voltage ready
        struct AVD_READY : hwreg::Field<PMCR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = AVD_READY::val(true);
            static constexpr auto Clr = AVD_READY::val(false);
        };

        /// ETHERNET RAM shut-off in Stop mode.
        struct ETHERNETSO : hwreg::Field<PMCR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ETHERNETSO::val(true);
            static constexpr auto Clr = ETHERNETSO::val(false);
        };

        /// AHB SRAM3 shut-off in Stop mode.
        struct SRAM3SO : hwreg::Field<PMCR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM3SO::val(true);
            static constexpr auto Clr = SRAM3SO::val(false);
        };

        /// AHB SRAM2 16-Kbyte shut-off in Stop mode.
        struct SRAM2_16SO : hwreg::Field<PMCR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM2_16SO::val(true);
            static constexpr auto Clr = SRAM2_16SO::val(false);
        };

        /// AHB SRAM2 48-Kbyte shut-off in Stop mode.
        struct SRAM2_48SO : hwreg::Field<PMCR, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM2_48SO::val(true);
            static constexpr auto Clr = SRAM2_48SO::val(false);
        };

        /// AHB SRAM1 shut-off in Stop mode
        struct SRAM1SO : hwreg::Field<PMCR, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM1SO::val(true);
            static constexpr auto Clr = SRAM1SO::val(false);
        };
    };

    /// PWR power mode control register
    struct PMCR_ALTERNATE1 : hwreg::Reg<Base + 0x000u, 0x0000000cu, hwreg::Access::ReadWrite>
    {
        /// low-power mode selection
        struct LPMS : hwreg::Field<PMCR_ALTERNATE1, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPMS::val(true);
            static constexpr auto Clr = LPMS::val(false);
        };

        /// system Stop mode voltage scaling selection
        ///   0x1: SVOS5 scale 5
        ///   0x2: SVOS4 scale 4
        ///   0x3: SVOS3 scale 3 (default)
        struct SVOS : hwreg::Field<PMCR_ALTERNATE1, 0x0000000cu, uint32_t, hwreg::Access::ReadWrite> {};

        /// clear Standby and Stop flags (always read as 0)
        struct CSSF : hwreg::Field<PMCR_ALTERNATE1, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = CSSF::val(true);
            static constexpr auto Clr = CSSF::val(false);
        };

        /// flash memory low-power mode in Stop mode
        struct FLPS : hwreg::Field<PMCR_ALTERNATE1, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FLPS::val(true);
            static constexpr auto Clr = FLPS::val(false);
        };

        /// analog switch VBOOST control
        struct BOOSTE : hwreg::Field<PMCR_ALTERNATE1, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BOOSTE::val(true);
            static constexpr auto Clr = BOOSTE::val(false);
        };

        /// analog voltage ready
        struct AVD_READY : hwreg::Field<PMCR_ALTERNATE1, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = AVD_READY::val(true);
            static constexpr auto Clr = AVD_READY::val(false);
        };

        /// AHB SRAM3 shut-off in Stop mode.
        struct SRAM3SO : hwreg::Field<PMCR_ALTERNATE1, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM3SO::val(true);
            static constexpr auto Clr = SRAM3SO::val(false);
        };

        /// AHB SRAM2 low 16-Kbyte shut-off in Stop mode.
        struct SRAM2_16LSO : hwreg::Field<PMCR_ALTERNATE1, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM2_16LSO::val(true);
            static constexpr auto Clr = SRAM2_16LSO::val(false);
        };

        /// AHB SRAM2 high 16-Kbyte shut-off in Stop mode.
        struct SRAM2_16HSO : hwreg::Field<PMCR_ALTERNATE1, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM2_16HSO::val(true);
            static constexpr auto Clr = SRAM2_16HSO::val(false);
        };

        /// AHB SRAM2 48-Kbyte shut-off in Stop mode.
        struct SRAM2_48SO : hwreg::Field<PMCR_ALTERNATE1, 0x04000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM2_48SO::val(true);
            static constexpr auto Clr = SRAM2_48SO::val(false);
        };

        /// AHB SRAM1 shut-off in Stop mode
        struct SRAM1SO : hwreg::Field<PMCR_ALTERNATE1, 0x08000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM1SO::val(true);
            static constexpr auto Clr = SRAM1SO::val(false);
        };
    };

    /// PWR status register
    struct PMSR : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Stop flag
        struct STOPF : hwreg::Field<PMSR, 0x00000020u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = STOPF::is(true);
            static constexpr auto Clr = STOPF::is(false);
        };

        /// System standby flag
        struct SBF : hwreg::Field<PMSR, 0x00000040u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SBF::is(true);
            static constexpr auto Clr = SBF::is(false);
        };
    };

    /// PWR voltage scaling control register
    struct VOSCR : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Voltage scaling (VOS3 = lowest power, VOS0 = highest frequency)
        struct VOS : hwreg::Field<VOSCR, 0x00000030u, Pwr_enums::VOSCR_VOS_E, hwreg::Access::ReadWrite>
        {
            using E = Pwr_enums::VOSCR_VOS_E;
            static constexpr auto VOS3 = VOS::val(E::VOS3);
            static constexpr auto VOS2 = VOS::val(E::VOS2);
            static constexpr auto VOS1 = VOS::val(E::VOS1);
            static constexpr auto VOS0 = VOS::val(E::VOS0);
        };
    };

    /// PWR voltage scaling status register
    struct VOSSR : hwreg::Reg<Base + 0x014u, 0x00002008u, hwreg::Access::ReadOnly>
    {
        /// Ready bit for VCORE voltage scaling output selection.
        struct VOSRDY : hwreg::Field<VOSSR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = VOSRDY::is(true);
            static constexpr auto Clr = VOSRDY::is(false);
        };

        /// Voltage level ready for currently used VOS
        struct ACTVOSRDY : hwreg::Field<VOSSR, 0x00002000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = ACTVOSRDY::is(true);
            static constexpr auto Clr = ACTVOSRDY::is(false);
        };

        /// Voltage scaling currently applied to VCORE
        struct ACTVOS : hwreg::Field<VOSSR, 0x0000c000u, Pwr_enums::VOSSR_ACTVOS_E, hwreg::Access::ReadOnly>
        {
            using E = Pwr_enums::VOSSR_ACTVOS_E;
            static constexpr auto VOS3 = ACTVOS::is(E::VOS3);
            static constexpr auto VOS2 = ACTVOS::is(E::VOS2);
            static constexpr auto VOS1 = ACTVOS::is(E::VOS1);
            static constexpr auto VOS0 = ACTVOS::is(E::VOS0);
        };
    };

    /// PWR Backup domain control register
    struct BDCR : hwreg::Reg<Base + 0x020u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Backup RAM retention in Standby and VBAT modes
        struct BREN : hwreg::Field<BDCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BREN::val(true);
            static constexpr auto Clr = BREN::val(false);
        };

        /// Backup domain voltage and temperature monitoring enable
        struct MONEN : hwreg::Field<BDCR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MONEN::val(true);
            static constexpr auto Clr = MONEN::val(false);
        };

        /// VBAT charging enable
        struct VBE : hwreg::Field<BDCR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = VBE::val(true);
            static constexpr auto Clr = VBE::val(false);
        };

        /// VBAT charging resistor selection
        struct VBRS : hwreg::Field<BDCR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = VBRS::val(true);
            static constexpr auto Clr = VBRS::val(false);
        };
    };

    /// PWR Backup domain control register
    struct DBPCR : hwreg::Reg<Base + 0x024u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Disable Backup domain write protection
        struct DBP : hwreg::Field<DBPCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = DBP::val(true);
            static constexpr auto Clr = DBP::val(false);
        };
    };

    /// PWR Backup domain status register
    struct BDSR : hwreg::Reg<Base + 0x028u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// backup regulator ready
        struct BRRDY : hwreg::Field<BDSR, 0x00010000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BRRDY::is(true);
            static constexpr auto Clr = BRRDY::is(false);
        };

        /// VBAT level monitoring versus low threshold
        struct VBATL : hwreg::Field<BDSR, 0x00100000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = VBATL::is(true);
            static constexpr auto Clr = VBATL::is(false);
        };

        /// VBAT level monitoring versus high threshold
        struct VBATH : hwreg::Field<BDSR, 0x00200000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = VBATH::is(true);
            static constexpr auto Clr = VBATH::is(false);
        };

        /// temperature level monitoring versus low threshold
        struct TEMPL : hwreg::Field<BDSR, 0x00400000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TEMPL::is(true);
            static constexpr auto Clr = TEMPL::is(false);
        };

        /// temperature level monitoring versus high threshold
        struct TEMPH : hwreg::Field<BDSR, 0x00800000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = TEMPH::is(true);
            static constexpr auto Clr = TEMPH::is(false);
        };
    };

    /// PWR USB Type-C power delivery register
    struct UCPDR : hwreg::Reg<Base + 0x02cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// USB Type-C and power delivery dead battery disable
        struct UCPD_DBDIS : hwreg::Field<UCPDR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UCPD_DBDIS::val(true);
            static constexpr auto Clr = UCPD_DBDIS::val(false);
        };

        /// USB Type-c and Power delivery Standby mode
        struct UCPD_STBY : hwreg::Field<UCPDR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = UCPD_STBY::val(true);
            static constexpr auto Clr = UCPD_STBY::val(false);
        };
    };

    /// PWR supply configuration control register
    struct SCCR : hwreg::Reg<Base + 0x030u, 0x00000100u, hwreg::Access::ReadWrite>
    {
        /// power management unit bypass
        struct BYPASS : hwreg::Field<SCCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BYPASS::val(true);
            static constexpr auto Clr = BYPASS::val(false);
        };

        /// LDO enable
        struct LDOEN : hwreg::Field<SCCR, 0x00000100u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = LDOEN::is(true);
            static constexpr auto Clr = LDOEN::is(false);
        };

        /// SMPS enable
        struct SMPSEN : hwreg::Field<SCCR, 0x00000200u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SMPSEN::is(true);
            static constexpr auto Clr = SMPSEN::is(false);
        };
    };

    /// PWR voltage monitor control register
    struct VMCR : hwreg::Reg<Base + 0x034u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// PVD enable
        struct PVDE : hwreg::Field<VMCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PVDE::val(true);
            static constexpr auto Clr = PVDE::val(false);
        };

        /// programmable voltage detector (PVD) level selection
        ///   0x0: PVD level0 (VPVD0 ~ 1.
        ///   0x1: PVD level1 (VPVD1 ~ 2.
        ///   0x2: PVD level2 (VPVD2 ~ 2.
        ///   0x3: PVD level3 (VPVD3 ~ 2.
        ///   0x4: PVD level4 (VPVD4 ~ 2.
        ///   0x5: PVD level5 (VPVD5 ~ 2.
        ///   0x6: PVD level6 (VPVD6 ~ 2.
        ///   0x7: PVD_IN pin
        struct PLS : hwreg::Field<VMCR, 0x0000000eu, uint32_t, hwreg::Access::ReadWrite> {};

        /// peripheral voltage monitor on VDDA enable
        struct AVDEN : hwreg::Field<VMCR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = AVDEN::val(true);
            static constexpr auto Clr = AVDEN::val(false);
        };

        /// analog voltage detector (AVD) level selection
        ///   0x0: AVD level0 (VAVD0 ~ 1.
        ///   0x1: AVD level1 (VAVD1 ~ 2.
        ///   0x2: AVD level2 (VAVD2 ~ 2.
        ///   0x3: AVD level3 (VAVD3 ~ 2.
        struct ALS : hwreg::Field<VMCR, 0x00000600u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// PWR USB supply control register
    struct USBSCR : hwreg::Reg<Base + 0x038u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// VDDUSB voltage level detector enable
        struct USB33DEN : hwreg::Field<USBSCR, 0x01000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USB33DEN::val(true);
            static constexpr auto Clr = USB33DEN::val(false);
        };

        /// independent USB supply valid
        struct USB33SV : hwreg::Field<USBSCR, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USB33SV::val(true);
            static constexpr auto Clr = USB33SV::val(false);
        };
    };

    /// PWR voltage monitor status register
    struct VMSR : hwreg::Reg<Base + 0x03cu, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// analog voltage detector output on VDDA
        struct AVDO : hwreg::Field<VMSR, 0x00080000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = AVDO::is(true);
            static constexpr auto Clr = AVDO::is(false);
        };

        /// voltage detector output on VDDIO2
        struct VDDIO2RDY : hwreg::Field<VMSR, 0x00100000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = VDDIO2RDY::is(true);
            static constexpr auto Clr = VDDIO2RDY::is(false);
        };

        /// programmable voltage detect output
        struct PVDO : hwreg::Field<VMSR, 0x00400000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PVDO::is(true);
            static constexpr auto Clr = PVDO::is(false);
        };

        /// VDDUSB ready
        struct USB33RDY : hwreg::Field<VMSR, 0x01000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = USB33RDY::is(true);
            static constexpr auto Clr = USB33RDY::is(false);
        };
    };

    /// PWR wake-up status clear register
    struct WUSCR : hwreg::Reg<Base + 0x040u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// clear wake-up pin flag for WUFx (x = 8 to 1)
        struct CWUF1 : hwreg::Field<WUSCR, 0x00000001u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CWUF1::val(true);
            static constexpr auto Clr = CWUF1::val(false);
        };

        /// clear wake-up pin flag for WUFx (x = 8 to 1)
        struct CWUF2 : hwreg::Field<WUSCR, 0x00000002u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CWUF2::val(true);
            static constexpr auto Clr = CWUF2::val(false);
        };

        /// clear wake-up pin flag for WUFx (x = 8 to 1)
        struct CWUF3 : hwreg::Field<WUSCR, 0x00000004u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CWUF3::val(true);
            static constexpr auto Clr = CWUF3::val(false);
        };

        /// clear wake-up pin flag for WUFx (x = 8 to 1)
        struct CWUF4 : hwreg::Field<WUSCR, 0x00000008u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CWUF4::val(true);
            static constexpr auto Clr = CWUF4::val(false);
        };

        /// clear wake-up pin flag for WUFx (x = 8 to 1)
        struct CWUF5 : hwreg::Field<WUSCR, 0x00000010u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CWUF5::val(true);
            static constexpr auto Clr = CWUF5::val(false);
        };

        /// clear wake-up pin flag for WUFx (x = 8 to 1)
        struct CWUF6 : hwreg::Field<WUSCR, 0x00000020u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CWUF6::val(true);
            static constexpr auto Clr = CWUF6::val(false);
        };

        /// clear wake-up pin flag for WUFx (x = 8 to 1)
        struct CWUF7 : hwreg::Field<WUSCR, 0x00000040u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CWUF7::val(true);
            static constexpr auto Clr = CWUF7::val(false);
        };

        /// clear wake-up pin flag for WUFx (x = 8 to 1)
        struct CWUF8 : hwreg::Field<WUSCR, 0x00000080u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CWUF8::val(true);
            static constexpr auto Clr = CWUF8::val(false);
        };
    };

    /// PWR wake-up status register
    struct WUSR : hwreg::Reg<Base + 0x044u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// wake-up pin WUFx flag
        struct WUF1 : hwreg::Field<WUSR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WUF1::is(true);
            static constexpr auto Clr = WUF1::is(false);
        };

        /// wake-up pin WUFx flag
        struct WUF2 : hwreg::Field<WUSR, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WUF2::is(true);
            static constexpr auto Clr = WUF2::is(false);
        };

        /// wake-up pin WUFx flag
        struct WUF3 : hwreg::Field<WUSR, 0x00000004u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WUF3::is(true);
            static constexpr auto Clr = WUF3::is(false);
        };

        /// wake-up pin WUFx flag
        struct WUF4 : hwreg::Field<WUSR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WUF4::is(true);
            static constexpr auto Clr = WUF4::is(false);
        };

        /// wake-up pin WUFx flag
        struct WUF5 : hwreg::Field<WUSR, 0x00000010u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WUF5::is(true);
            static constexpr auto Clr = WUF5::is(false);
        };

        /// wake-up pin WUFx flag
        struct WUF6 : hwreg::Field<WUSR, 0x00000020u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WUF6::is(true);
            static constexpr auto Clr = WUF6::is(false);
        };

        /// wake-up pin WUFx flag
        struct WUF7 : hwreg::Field<WUSR, 0x00000040u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WUF7::is(true);
            static constexpr auto Clr = WUF7::is(false);
        };

        /// wake-up pin WUFx flag
        struct WUF8 : hwreg::Field<WUSR, 0x00000080u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WUF8::is(true);
            static constexpr auto Clr = WUF8::is(false);
        };
    };

    /// PWR wake-up configuration register
    struct WUCR : hwreg::Reg<Base + 0x048u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// enable wake-up pin WUPx (x = 8 to 1)
        struct WUPEN1 : hwreg::Field<WUCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPEN1::val(true);
            static constexpr auto Clr = WUPEN1::val(false);
        };

        /// enable wake-up pin WUPx (x = 8 to 1)
        struct WUPEN2 : hwreg::Field<WUCR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPEN2::val(true);
            static constexpr auto Clr = WUPEN2::val(false);
        };

        /// enable wake-up pin WUPx (x = 8 to 1)
        struct WUPEN3 : hwreg::Field<WUCR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPEN3::val(true);
            static constexpr auto Clr = WUPEN3::val(false);
        };

        /// enable wake-up pin WUPx (x = 8 to 1)
        struct WUPEN4 : hwreg::Field<WUCR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPEN4::val(true);
            static constexpr auto Clr = WUPEN4::val(false);
        };

        /// enable wake-up pin WUPx (x = 8 to 1)
        struct WUPEN5 : hwreg::Field<WUCR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPEN5::val(true);
            static constexpr auto Clr = WUPEN5::val(false);
        };

        /// enable wake-up pin WUPx (x = 8 to 1)
        struct WUPEN6 : hwreg::Field<WUCR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPEN6::val(true);
            static constexpr auto Clr = WUPEN6::val(false);
        };

        /// enable wake-up pin WUPx (x = 8 to 1)
        struct WUPEN7 : hwreg::Field<WUCR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPEN7::val(true);
            static constexpr auto Clr = WUPEN7::val(false);
        };

        /// enable wake-up pin WUPx (x = 8 to 1)
        struct WUPEN8 : hwreg::Field<WUCR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPEN8::val(true);
            static constexpr auto Clr = WUPEN8::val(false);
        };

        /// wake-up pin polarity bit for WUPx (x = 8 to 1)
        struct WUPP1 : hwreg::Field<WUCR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPP1::val(true);
            static constexpr auto Clr = WUPP1::val(false);
        };

        /// wake-up pin polarity bit for WUPx (x = 8 to 1)
        struct WUPP2 : hwreg::Field<WUCR, 0x00000200u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPP2::val(true);
            static constexpr auto Clr = WUPP2::val(false);
        };

        /// wake-up pin polarity bit for WUPx (x = 8 to 1)
        struct WUPP3 : hwreg::Field<WUCR, 0x00000400u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPP3::val(true);
            static constexpr auto Clr = WUPP3::val(false);
        };

        /// wake-up pin polarity bit for WUPx (x = 8 to 1)
        struct WUPP4 : hwreg::Field<WUCR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPP4::val(true);
            static constexpr auto Clr = WUPP4::val(false);
        };

        /// wake-up pin polarity bit for WUPx (x = 8 to 1)
        struct WUPP5 : hwreg::Field<WUCR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPP5::val(true);
            static constexpr auto Clr = WUPP5::val(false);
        };

        /// wake-up pin polarity bit for WUPx (x = 8 to 1)
        struct WUPP6 : hwreg::Field<WUCR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPP6::val(true);
            static constexpr auto Clr = WUPP6::val(false);
        };

        /// wake-up pin polarity bit for WUPx (x = 8 to 1)
        struct WUPP7 : hwreg::Field<WUCR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPP7::val(true);
            static constexpr auto Clr = WUPP7::val(false);
        };

        /// wake-up pin polarity bit for WUPx (x = 8 to 1)
        struct WUPP8 : hwreg::Field<WUCR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUPP8::val(true);
            static constexpr auto Clr = WUPP8::val(false);
        };

        /// wake-up pin pull configuration for WKUPx (x = 8 to 1)
        ///   0x0: no pull-up
        ///   0x1: pull-up
        ///   0x2: pull-down
        struct WUPPUPD1 : hwreg::Field<WUCR, 0x00030000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// wake-up pin pull configuration for WKUPx (x = 8 to 1)
        ///   0x0: no pull-up
        ///   0x1: pull-up
        ///   0x2: pull-down
        struct WUPPUPD2 : hwreg::Field<WUCR, 0x000c0000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// wake-up pin pull configuration for WKUPx (x = 8 to 1)
        ///   0x0: no pull-up
        ///   0x1: pull-up
        ///   0x2: pull-down
        struct WUPPUPD3 : hwreg::Field<WUCR, 0x00300000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// wake-up pin pull configuration for WKUPx (x = 8 to 1)
        ///   0x0: no pull-up
        ///   0x1: pull-up
        ///   0x2: pull-down
        struct WUPPUPD4 : hwreg::Field<WUCR, 0x00c00000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// wake-up pin pull configuration for WKUPx (x = 8 to 1)
        ///   0x0: no pull-up
        ///   0x1: pull-up
        ///   0x2: pull-down
        struct WUPPUPD5 : hwreg::Field<WUCR, 0x03000000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// wake-up pin pull configuration for WKUPx (x = 8 to 1)
        ///   0x0: no pull-up
        ///   0x1: pull-up
        ///   0x2: pull-down
        struct WUPPUPD6 : hwreg::Field<WUCR, 0x0c000000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// wake-up pin pull configuration for WKUPx (x = 8 to 1)
        ///   0x0: no pull-up
        ///   0x1: pull-up
        ///   0x2: pull-down
        struct WUPPUPD7 : hwreg::Field<WUCR, 0x30000000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// wake-up pin pull configuration for WKUPx (x = 8 to 1)
        ///   0x0: no pull-up
        ///   0x1: pull-up
        ///   0x2: pull-down
        struct WUPPUPD8 : hwreg::Field<WUCR, 0xc0000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// PWR I/O retention register
    struct IORETR : hwreg::Reg<Base + 0x050u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// IO retention enable
        struct IORETEN : hwreg::Field<IORETR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IORETEN::val(true);
            static constexpr auto Clr = IORETEN::val(false);
        };

        /// IO retention enable for JTAG IOs
        struct JTAGIORETEN : hwreg::Field<IORETR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = JTAGIORETEN::val(true);
            static constexpr auto Clr = JTAGIORETEN::val(false);
        };
    };

    /// PWR security configuration register
    struct SECCFGR : hwreg::Reg<Base + 0x100u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// WUPx secure protection (x = 8 to 1)
        struct WUP1SEC : hwreg::Field<SECCFGR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUP1SEC::val(true);
            static constexpr auto Clr = WUP1SEC::val(false);
        };

        /// WUPx secure protection (x = 8 to 1)
        struct WUP2SEC : hwreg::Field<SECCFGR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUP2SEC::val(true);
            static constexpr auto Clr = WUP2SEC::val(false);
        };

        /// WUPx secure protection (x = 8 to 1)
        struct WUP3SEC : hwreg::Field<SECCFGR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUP3SEC::val(true);
            static constexpr auto Clr = WUP3SEC::val(false);
        };

        /// WUPx secure protection (x = 8 to 1)
        struct WUP4SEC : hwreg::Field<SECCFGR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUP4SEC::val(true);
            static constexpr auto Clr = WUP4SEC::val(false);
        };

        /// WUPx secure protection (x = 8 to 1)
        struct WUP5SEC : hwreg::Field<SECCFGR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUP5SEC::val(true);
            static constexpr auto Clr = WUP5SEC::val(false);
        };

        /// WUPx secure protection (x = 8 to 1)
        struct WUP6SEC : hwreg::Field<SECCFGR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUP6SEC::val(true);
            static constexpr auto Clr = WUP6SEC::val(false);
        };

        /// WUPx secure protection (x = 8 to 1)
        struct WUP7SEC : hwreg::Field<SECCFGR, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUP7SEC::val(true);
            static constexpr auto Clr = WUP7SEC::val(false);
        };

        /// WUPx secure protection (x = 8 to 1)
        struct WUP8SEC : hwreg::Field<SECCFGR, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WUP8SEC::val(true);
            static constexpr auto Clr = WUP8SEC::val(false);
        };

        /// retention secure protection
        struct RETSEC : hwreg::Field<SECCFGR, 0x00000800u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = RETSEC::val(true);
            static constexpr auto Clr = RETSEC::val(false);
        };

        /// low-power modes secure protection
        struct LPMSEC : hwreg::Field<SECCFGR, 0x00001000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LPMSEC::val(true);
            static constexpr auto Clr = LPMSEC::val(false);
        };

        /// supply configuration and monitoring secure protection.
        struct SCMSEC : hwreg::Field<SECCFGR, 0x00002000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SCMSEC::val(true);
            static constexpr auto Clr = SCMSEC::val(false);
        };

        /// Backup domain secure protection
        struct VBSEC : hwreg::Field<SECCFGR, 0x00004000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = VBSEC::val(true);
            static constexpr auto Clr = VBSEC::val(false);
        };

        /// voltage USB secure protection
        struct VUSBSEC : hwreg::Field<SECCFGR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = VUSBSEC::val(true);
            static constexpr auto Clr = VUSBSEC::val(false);
        };
    };

    /// PWR privilege configuration register
    struct PRIVCFGR : hwreg::Reg<Base + 0x104u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// PWR secure functions privilege configuration
        struct SPRIV : hwreg::Field<PRIVCFGR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPRIV::val(true);
            static constexpr auto Clr = SPRIV::val(false);
        };

        /// PWR non-secure functions privilege configuration
        struct NSPRIV : hwreg::Field<PRIVCFGR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = NSPRIV::val(true);
            static constexpr auto Clr = NSPRIV::val(false);
        };
    };
};
} // namespace detail

/// PWR: PWR address block description
using pwr = detail::Pwr_<hwreg::secure ? 0x54020800u : 0x44020800u>;

} // namespace hw

#endif /* HWREG_HW_PWR_HPP_ */

// GENERATED FILE - DO NOT EDIT.
// Source: STM32H533.svd (SVD version 1.3) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: FLASH - Mustang_FLASH register block

#ifndef HWREG_HW_FLASH_HPP_
#define HWREG_HW_FLASH_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Flash_enums
{
/// ACR.WRHIGHFREQ: Programming delay, matches the wait state group of RM0481 Table 44
enum class ACR_WRHIGHFREQ_E : uint32_t
{
    Ws0to1 = 0,
    Ws2to3 = 1,
    Ws4to5 = 2,
};
} // namespace Flash_enums

template<uintptr_t Base>
struct Flash_
{
    /// FLASH access control register
    struct ACR : hwreg::Reg<Base + 0x000u, 0x00000013u, hwreg::Access::ReadWrite>
    {
        /// Read wait states (RM0481 Table 44: depends on AHB clock and VOS range)
        struct LATENCY : hwreg::Field<ACR, 0x0000000fu, uint32_t, hwreg::Access::ReadWrite, hwreg::Range<0, 15>> {};

        /// Programming delay, matches the wait state group of RM0481 Table 44
        struct WRHIGHFREQ : hwreg::Field<ACR, 0x00000030u, Flash_enums::ACR_WRHIGHFREQ_E, hwreg::Access::ReadWrite>
        {
            using E = Flash_enums::ACR_WRHIGHFREQ_E;
            static constexpr auto Ws0to1 = WRHIGHFREQ::val(E::Ws0to1);
            static constexpr auto Ws2to3 = WRHIGHFREQ::val(E::Ws2to3);
            static constexpr auto Ws4to5 = WRHIGHFREQ::val(E::Ws4to5);
        };

        /// Prefetch enable.
        struct PRFTEN : hwreg::Field<ACR, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PRFTEN::val(true);
            static constexpr auto Clr = PRFTEN::val(false);
        };
    };

    /// FLASH non-secure key register
    struct NSKEYR : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// Non-volatile memory non-secure configuration access unlock key
        struct NSKEY : hwreg::Field<NSKEYR, 0xffffffffu, uint32_t, hwreg::Access::WriteOnly> {};
    };

    /// FLASH secure key register
    struct SECKEYR : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// Non-volatile memory secure configuration access unlock key
        struct SECKEY : hwreg::Field<SECKEYR, 0xffffffffu, uint32_t, hwreg::Access::WriteOnly> {};
    };

    /// FLASH option key register
    struct OPTKEYR : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// FLASH option bytes control access unlock key
        struct OPTKEY : hwreg::Field<OPTKEYR, 0xffffffffu, uint32_t, hwreg::Access::WriteOnly> {};
    };

    /// FLASH non-secure OBK key register
    struct NSOBKKEYR : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// FLASH non-secure option bytes keys control access unlock key
        struct NSOBKKEY : hwreg::Field<NSOBKKEYR, 0xffffffffu, uint32_t, hwreg::Access::WriteOnly> {};
    };

    /// FLASH secure OBK key register
    struct SECOBKKEYR : hwreg::Reg<Base + 0x014u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// FLASH secure option bytes keys control access unlock key
        struct SECOBKKEY : hwreg::Field<SECOBKKEYR, 0xffffffffu, uint32_t, hwreg::Access::WriteOnly> {};
    };

    /// FLASH operation status register
    struct OPSR : hwreg::Reg<Base + 0x018u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Interrupted operation address
        struct ADDR_OP : hwreg::Field<OPSR, 0x000fffffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Flash high-cycle data area operation interrupted
        struct DATA_OP : hwreg::Field<OPSR, 0x00200000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = DATA_OP::is(true);
            static constexpr auto Clr = DATA_OP::is(false);
        };

        /// Interrupted operation bank
        struct BK_OP : hwreg::Field<OPSR, 0x00400000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BK_OP::is(true);
            static constexpr auto Clr = BK_OP::is(false);
        };

        /// Operation in system flash memory interrupted
        struct SYSF_OP : hwreg::Field<OPSR, 0x00800000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SYSF_OP::is(true);
            static constexpr auto Clr = SYSF_OP::is(false);
        };

        /// OTP operation interrupted
        struct OTP_OP : hwreg::Field<OPSR, 0x01000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OTP_OP::is(true);
            static constexpr auto Clr = OTP_OP::is(false);
        };

        /// Flash memory operation code
        ///   0x0: No flash operation on going during previous reset
        ///   0x1: Single write operation interrupted
        ///   0x2: OBK alternate sector erase
        ///   0x3: Sector erase operation interrupted
        ///   0x4: Bank erase operation interrupted
        ///   0x5: Mass erase operation interrupted
        ///   0x6: Option change operation interrupted
        ///   0x7: OBK swap sector request
        struct CODE_OP : hwreg::Field<OPSR, 0xe0000000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH option control register
    struct OPTCR : hwreg::Reg<Base + 0x01cu, 0x00000001u, hwreg::Access::ReadWrite>
    {
        /// FLASH_OPTCR lock option configuration bit
        struct OPTLOCK : hwreg::Field<OPTCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OPTLOCK::val(true);
            static constexpr auto Clr = OPTLOCK::val(false);
        };

        /// Option byte start change option configuration bit
        struct OPTSTRT : hwreg::Field<OPTCR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OPTSTRT::val(true);
            static constexpr auto Clr = OPTSTRT::val(false);
        };

        /// Bank swapping option configuration bit
        struct SWAP_BANK : hwreg::Field<OPTCR, 0x80000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SWAP_BANK::is(true);
            static constexpr auto Clr = SWAP_BANK::is(false);
        };
    };

    /// FLASH non-secure status register
    struct NSSR : hwreg::Reg<Base + 0x020u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// busy flag
        struct BSY : hwreg::Field<NSSR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BSY::is(true);
            static constexpr auto Clr = BSY::is(false);
        };

        /// write buffer not empty flag
        struct WBNE : hwreg::Field<NSSR, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WBNE::is(true);
            static constexpr auto Clr = WBNE::is(false);
        };

        /// data buffer not empty flag
        struct DBNE : hwreg::Field<NSSR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = DBNE::is(true);
            static constexpr auto Clr = DBNE::is(false);
        };

        /// end of operation flag
        struct EOP : hwreg::Field<NSSR, 0x00010000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EOP::is(true);
            static constexpr auto Clr = EOP::is(false);
        };

        /// write protection error flag
        struct WRPERR : hwreg::Field<NSSR, 0x00020000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WRPERR::is(true);
            static constexpr auto Clr = WRPERR::is(false);
        };

        /// programming sequence error flag
        struct PGSERR : hwreg::Field<NSSR, 0x00040000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PGSERR::is(true);
            static constexpr auto Clr = PGSERR::is(false);
        };

        /// strobe error flag
        struct STRBERR : hwreg::Field<NSSR, 0x00080000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = STRBERR::is(true);
            static constexpr auto Clr = STRBERR::is(false);
        };

        /// inconsistency error flag
        struct INCERR : hwreg::Field<NSSR, 0x00100000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = INCERR::is(true);
            static constexpr auto Clr = INCERR::is(false);
        };

        /// OBK general error flag
        struct OBKERR : hwreg::Field<NSSR, 0x00200000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OBKERR::is(true);
            static constexpr auto Clr = OBKERR::is(false);
        };

        /// OBK write error flag
        struct OBKWERR : hwreg::Field<NSSR, 0x00400000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OBKWERR::is(true);
            static constexpr auto Clr = OBKWERR::is(false);
        };

        /// Option byte change error flag
        struct OPTCHANGEERR : hwreg::Field<NSSR, 0x00800000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OPTCHANGEERR::is(true);
            static constexpr auto Clr = OPTCHANGEERR::is(false);
        };
    };

    /// FLASH secure status register
    struct SECSR : hwreg::Reg<Base + 0x024u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// busy flag
        struct BSY : hwreg::Field<SECSR, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BSY::is(true);
            static constexpr auto Clr = BSY::is(false);
        };

        /// write buffer not empty flag
        struct WBNE : hwreg::Field<SECSR, 0x00000002u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WBNE::is(true);
            static constexpr auto Clr = WBNE::is(false);
        };

        /// data buffer not empty flag
        struct DBNE : hwreg::Field<SECSR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = DBNE::is(true);
            static constexpr auto Clr = DBNE::is(false);
        };

        /// end of operation flag
        struct EOP : hwreg::Field<SECSR, 0x00010000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EOP::is(true);
            static constexpr auto Clr = EOP::is(false);
        };

        /// write protection error flag
        struct WRPERR : hwreg::Field<SECSR, 0x00020000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WRPERR::is(true);
            static constexpr auto Clr = WRPERR::is(false);
        };

        /// programming sequence error flag
        struct PGSERR : hwreg::Field<SECSR, 0x00040000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = PGSERR::is(true);
            static constexpr auto Clr = PGSERR::is(false);
        };

        /// strobe error flag
        struct STRBERR : hwreg::Field<SECSR, 0x00080000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = STRBERR::is(true);
            static constexpr auto Clr = STRBERR::is(false);
        };

        /// inconsistency error flag
        struct INCERR : hwreg::Field<SECSR, 0x00100000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = INCERR::is(true);
            static constexpr auto Clr = INCERR::is(false);
        };

        /// OBK general error flag
        struct OBKERR : hwreg::Field<SECSR, 0x00200000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OBKERR::is(true);
            static constexpr auto Clr = OBKERR::is(false);
        };

        /// OBK write error flag
        struct OBKWERR : hwreg::Field<SECSR, 0x00400000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OBKWERR::is(true);
            static constexpr auto Clr = OBKWERR::is(false);
        };
    };

    /// FLASH non-secure control register
    struct NSCR : hwreg::Reg<Base + 0x028u, 0x00000001u, hwreg::Access::ReadWrite>
    {
        /// configuration lock bit
        struct LOCK : hwreg::Field<NSCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LOCK::val(true);
            static constexpr auto Clr = LOCK::val(false);
        };

        /// programming control bit
        struct PG : hwreg::Field<NSCR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PG::val(true);
            static constexpr auto Clr = PG::val(false);
        };

        /// sector erase request
        struct SER : hwreg::Field<NSCR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SER::val(true);
            static constexpr auto Clr = SER::val(false);
        };

        /// erase request
        struct BER : hwreg::Field<NSCR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BER::val(true);
            static constexpr auto Clr = BER::val(false);
        };

        /// write forcing control bit
        struct FW : hwreg::Field<NSCR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FW::val(true);
            static constexpr auto Clr = FW::val(false);
        };

        /// erase start control bit
        struct STRT : hwreg::Field<NSCR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = STRT::val(true);
            static constexpr auto Clr = STRT::val(false);
        };

        /// sector erase selection number
        ///   0x0: Sector 0 selected
        ///   0x1: Sector 1 selected
        ///   0x7f: Sector 127 selected
        struct SNB : hwreg::Field<NSCR, 0x00001fc0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// mass erase request
        struct MER : hwreg::Field<NSCR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MER::val(true);
            static constexpr auto Clr = MER::val(false);
        };

        /// end of operation interrupt control bit
        struct EOPIE : hwreg::Field<NSCR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EOPIE::val(true);
            static constexpr auto Clr = EOPIE::val(false);
        };

        /// write protection error interrupt enable bit
        struct WRPERRIE : hwreg::Field<NSCR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WRPERRIE::val(true);
            static constexpr auto Clr = WRPERRIE::val(false);
        };

        /// programming sequence error interrupt enable bit
        struct PGSERRIE : hwreg::Field<NSCR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PGSERRIE::val(true);
            static constexpr auto Clr = PGSERRIE::val(false);
        };

        /// strobe error interrupt enable bit
        struct STRBERRIE : hwreg::Field<NSCR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = STRBERRIE::val(true);
            static constexpr auto Clr = STRBERRIE::val(false);
        };

        /// inconsistency error interrupt enable bit
        struct INCERRIE : hwreg::Field<NSCR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = INCERRIE::val(true);
            static constexpr auto Clr = INCERRIE::val(false);
        };

        /// OBK general error interrupt enable bit
        struct OBKERRIE : hwreg::Field<NSCR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OBKERRIE::val(true);
            static constexpr auto Clr = OBKERRIE::val(false);
        };

        /// OBK write error interrupt enable bit
        struct OBKWERRIE : hwreg::Field<NSCR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OBKWERRIE::val(true);
            static constexpr auto Clr = OBKWERRIE::val(false);
        };

        /// Option byte change error interrupt enable bit
        struct OPTCHANGEERRIE : hwreg::Field<NSCR, 0x00800000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OPTCHANGEERRIE::val(true);
            static constexpr auto Clr = OPTCHANGEERRIE::val(false);
        };

        /// Bank selector bit
        struct BKSEL : hwreg::Field<NSCR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BKSEL::val(true);
            static constexpr auto Clr = BKSEL::val(false);
        };
    };

    /// FLASH secure control register
    struct SECCR : hwreg::Reg<Base + 0x02cu, 0x00000001u, hwreg::Access::ReadWrite>
    {
        /// configuration lock bit
        struct LOCK : hwreg::Field<SECCR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LOCK::val(true);
            static constexpr auto Clr = LOCK::val(false);
        };

        /// programming control bit
        struct PG : hwreg::Field<SECCR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PG::val(true);
            static constexpr auto Clr = PG::val(false);
        };

        /// sector erase request
        struct SER : hwreg::Field<SECCR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SER::val(true);
            static constexpr auto Clr = SER::val(false);
        };

        /// erase request
        struct BER : hwreg::Field<SECCR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BER::val(true);
            static constexpr auto Clr = BER::val(false);
        };

        /// write forcing control bit
        struct FW : hwreg::Field<SECCR, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = FW::val(true);
            static constexpr auto Clr = FW::val(false);
        };

        /// erase start control bit
        struct STRT : hwreg::Field<SECCR, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = STRT::val(true);
            static constexpr auto Clr = STRT::val(false);
        };

        /// sector erase selection number
        ///   0x0: Sector 0 selected
        ///   0x1: Sector 1 selected
        ///   0x7f: Sector 127 selected
        struct SNB : hwreg::Field<SECCR, 0x00001fc0u, uint32_t, hwreg::Access::ReadWrite> {};

        /// mass erase request
        struct MER : hwreg::Field<SECCR, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = MER::val(true);
            static constexpr auto Clr = MER::val(false);
        };

        /// end of operation interrupt control bit
        struct EOPIE : hwreg::Field<SECCR, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EOPIE::val(true);
            static constexpr auto Clr = EOPIE::val(false);
        };

        /// write protection error interrupt enable bit
        struct WRPERRIE : hwreg::Field<SECCR, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WRPERRIE::val(true);
            static constexpr auto Clr = WRPERRIE::val(false);
        };

        /// programming sequence error interrupt enable bit
        struct PGSERRIE : hwreg::Field<SECCR, 0x00040000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PGSERRIE::val(true);
            static constexpr auto Clr = PGSERRIE::val(false);
        };

        /// strobe error interrupt enable bit
        struct STRBERRIE : hwreg::Field<SECCR, 0x00080000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = STRBERRIE::val(true);
            static constexpr auto Clr = STRBERRIE::val(false);
        };

        /// inconsistency error interrupt enable bit
        struct INCERRIE : hwreg::Field<SECCR, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = INCERRIE::val(true);
            static constexpr auto Clr = INCERRIE::val(false);
        };

        /// OBK general error interrupt enable bit
        struct OBKERRIE : hwreg::Field<SECCR, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OBKERRIE::val(true);
            static constexpr auto Clr = OBKERRIE::val(false);
        };

        /// OBK write error interrupt enable bit
        struct OBKWERRIE : hwreg::Field<SECCR, 0x00400000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = OBKWERRIE::val(true);
            static constexpr auto Clr = OBKWERRIE::val(false);
        };

        /// Flash memory security state invert.
        struct INV : hwreg::Field<SECCR, 0x20000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = INV::val(true);
            static constexpr auto Clr = INV::val(false);
        };

        /// Bank selector bit
        struct BKSEL : hwreg::Field<SECCR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BKSEL::val(true);
            static constexpr auto Clr = BKSEL::val(false);
        };
    };

    /// FLASH non-secure clear control register
    struct NSCCR : hwreg::Reg<Base + 0x030u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// EOP flag clear bit
        struct CLR_EOP : hwreg::Field<NSCCR, 0x00010000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_EOP::val(true);
            static constexpr auto Clr = CLR_EOP::val(false);
        };

        /// WRPERR flag clear bit
        struct CLR_WRPERR : hwreg::Field<NSCCR, 0x00020000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_WRPERR::val(true);
            static constexpr auto Clr = CLR_WRPERR::val(false);
        };

        /// PGSERR flag clear bit
        struct CLR_PGSERR : hwreg::Field<NSCCR, 0x00040000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_PGSERR::val(true);
            static constexpr auto Clr = CLR_PGSERR::val(false);
        };

        /// STRBERR flag clear bit
        struct CLR_STRBERR : hwreg::Field<NSCCR, 0x00080000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_STRBERR::val(true);
            static constexpr auto Clr = CLR_STRBERR::val(false);
        };

        /// INCERR flag clear bit
        struct CLR_INCERR : hwreg::Field<NSCCR, 0x00100000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_INCERR::val(true);
            static constexpr auto Clr = CLR_INCERR::val(false);
        };

        /// OBKERR flag clear bit.
        struct CLR_OBKERR : hwreg::Field<NSCCR, 0x00200000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_OBKERR::val(true);
            static constexpr auto Clr = CLR_OBKERR::val(false);
        };

        /// OBKWERR flag clear bit.
        struct CLR_OBKWERR : hwreg::Field<NSCCR, 0x00400000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_OBKWERR::val(true);
            static constexpr auto Clr = CLR_OBKWERR::val(false);
        };

        /// Clear the flag corresponding flag in FLASH_NSSR by writing this bit.
        struct CLR_OPTCHANGEERR : hwreg::Field<NSCCR, 0x00800000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_OPTCHANGEERR::val(true);
            static constexpr auto Clr = CLR_OPTCHANGEERR::val(false);
        };
    };

    /// FLASH secure clear control register
    struct SECCCR : hwreg::Reg<Base + 0x034u, 0x00000000u, hwreg::Access::WriteOnly>
    {
        /// EOP flag clear bit
        struct CLR_EOP : hwreg::Field<SECCCR, 0x00010000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_EOP::val(true);
            static constexpr auto Clr = CLR_EOP::val(false);
        };

        /// WRPERR flag clear bit
        struct CLR_WRPERR : hwreg::Field<SECCCR, 0x00020000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_WRPERR::val(true);
            static constexpr auto Clr = CLR_WRPERR::val(false);
        };

        /// PGSERR flag clear bit
        struct CLR_PGSERR : hwreg::Field<SECCCR, 0x00040000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_PGSERR::val(true);
            static constexpr auto Clr = CLR_PGSERR::val(false);
        };

        /// STRBERR flag clear bit
        struct CLR_STRBERR : hwreg::Field<SECCCR, 0x00080000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_STRBERR::val(true);
            static constexpr auto Clr = CLR_STRBERR::val(false);
        };

        /// INCERR flag clear bit
        struct CLR_INCERR : hwreg::Field<SECCCR, 0x00100000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_INCERR::val(true);
            static constexpr auto Clr = CLR_INCERR::val(false);
        };

        /// OBKWERR flag clear bit
        struct CLR_OBKERR : hwreg::Field<SECCCR, 0x00200000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_OBKERR::val(true);
            static constexpr auto Clr = CLR_OBKERR::val(false);
        };

        /// OBKWERR flag clear bit
        struct CLR_OBKWERR : hwreg::Field<SECCCR, 0x00400000u, bool, hwreg::Access::WriteOnly>
        {
            static constexpr auto Set = CLR_OBKWERR::val(true);
            static constexpr auto Clr = CLR_OBKWERR::val(false);
        };
    };

    /// FLASH privilege configuration register
    struct PRIVCFGR : hwreg::Reg<Base + 0x03cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// privilege attribute for secure registers
        struct SPRIV : hwreg::Field<PRIVCFGR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SPRIV::val(true);
            static constexpr auto Clr = SPRIV::val(false);
        };

        /// privilege attribute for non secure registers
        struct NSPRIV : hwreg::Field<PRIVCFGR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = NSPRIV::val(true);
            static constexpr auto Clr = NSPRIV::val(false);
        };
    };

    /// FLASH non-secure OBK configuration register
    struct NSOBKCFGR : hwreg::Reg<Base + 0x040u, 0x01ff0000u, hwreg::Access::ReadWrite>
    {
        /// OBKCFGR lock option configuration bit
        struct LOCK : hwreg::Field<NSOBKCFGR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LOCK::val(true);
            static constexpr auto Clr = LOCK::val(false);
        };

        /// OBK swap sector request bit
        struct SWAP_SECT_REQ : hwreg::Field<NSOBKCFGR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SWAP_SECT_REQ::val(true);
            static constexpr auto Clr = SWAP_SECT_REQ::val(false);
        };

        /// alternate sector bit
        struct ALT_SECT : hwreg::Field<NSOBKCFGR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ALT_SECT::val(true);
            static constexpr auto Clr = ALT_SECT::val(false);
        };

        /// alternate sector erase bit
        struct ALT_SECT_ERASE : hwreg::Field<NSOBKCFGR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ALT_SECT_ERASE::val(true);
            static constexpr auto Clr = ALT_SECT_ERASE::val(false);
        };

        /// Key index (offset /16 bits) pointing for next swap.
        ///   0x0: means that no OBK is copied from current to alternate OBK sector during SWAP operation.
        ///   0x1ff: means that all OBK data (511) are copied
        struct SWAP_OFFSET : hwreg::Field<NSOBKCFGR, 0x01ff0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH secure OBK configuration register
    struct SECOBKCFGR : hwreg::Reg<Base + 0x044u, 0x01ff0000u, hwreg::Access::ReadWrite>
    {
        /// OBKCFGR lock option configuration bit
        struct LOCK : hwreg::Field<SECOBKCFGR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = LOCK::val(true);
            static constexpr auto Clr = LOCK::val(false);
        };

        /// OBK swap sector request bit
        struct SWAP_SECT_REQ : hwreg::Field<SECOBKCFGR, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SWAP_SECT_REQ::val(true);
            static constexpr auto Clr = SWAP_SECT_REQ::val(false);
        };

        /// alternate sector bit
        struct ALT_SECT : hwreg::Field<SECOBKCFGR, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ALT_SECT::val(true);
            static constexpr auto Clr = ALT_SECT::val(false);
        };

        /// alternate sector erase bit
        struct ALT_SECT_ERASE : hwreg::Field<SECOBKCFGR, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ALT_SECT_ERASE::val(true);
            static constexpr auto Clr = ALT_SECT_ERASE::val(false);
        };

        /// key index (offset /16 bits) pointing for next swap.
        ///   0x0: no OBK is copied from current to alternate OBK sector during SWAP operation.
        ///   0x1: only the first OBK data (128 bits) are copied from current to alternate OBK sector
        ///   0x2: the two first OBK data are copied
        ///   0x1ff: the 511 first OBK data are copied
        struct SWAP_OFFSET : hwreg::Field<SECOBKCFGR, 0x01ff0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH HDP extension register
    struct HDPEXTR : hwreg::Reg<Base + 0x048u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// HDP area extension in 8 Kbytes sectors in Bank1.
        struct HDP1_EXT : hwreg::Field<HDPEXTR, 0x0000007fu, uint32_t, hwreg::Access::ReadWrite> {};

        /// HDP area extension in 8 Kbytes sectors in Bank2.
        struct HDP2_EXT : hwreg::Field<HDPEXTR, 0x007f0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH option status register
    struct OPTSR_CUR : hwreg::Reg<Base + 0x050u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Brownout level option status bit
        ///   0x1: BOR Level 2, the threshold level is medium (around 2.
        ///   0x2: BOR Level 3, the threshold level is high (around 2.
        struct BOR_LEV : hwreg::Field<OPTSR_CUR, 0x00000003u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Brownout high enable
        struct BORH_EN : hwreg::Field<OPTSR_CUR, 0x00000004u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BORH_EN::is(true);
            static constexpr auto Clr = BORH_EN::is(false);
        };

        /// IWDG control mode option status bit
        struct IWDG_SW : hwreg::Field<OPTSR_CUR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = IWDG_SW::is(true);
            static constexpr auto Clr = IWDG_SW::is(false);
        };

        /// WWDG control mode option status bit
        struct WWDG_SW : hwreg::Field<OPTSR_CUR, 0x00000010u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = WWDG_SW::is(true);
            static constexpr auto Clr = WWDG_SW::is(false);
        };

        /// Core domain Stop entry reset option status bit
        struct NRST_STOP : hwreg::Field<OPTSR_CUR, 0x00000040u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = NRST_STOP::is(true);
            static constexpr auto Clr = NRST_STOP::is(false);
        };

        /// Core domain Standby entry reset option status bit
        struct NRST_STDBY : hwreg::Field<OPTSR_CUR, 0x00000080u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = NRST_STDBY::is(true);
            static constexpr auto Clr = NRST_STDBY::is(false);
        };

        /// Life state code (based on Hamming 8,4).
        struct PRODUCT_STATE : hwreg::Field<OPTSR_CUR, 0x0000ff00u, uint32_t, hwreg::Access::ReadOnly> {};

        /// High-speed IO at low VDD voltage configuration bit.
        struct IO_VDD_HSLV : hwreg::Field<OPTSR_CUR, 0x00010000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = IO_VDD_HSLV::is(true);
            static constexpr auto Clr = IO_VDD_HSLV::is(false);
        };

        /// High-speed IO at low VDDIO2 voltage configuration bit.
        struct IO_VDDIO2_HSLV : hwreg::Field<OPTSR_CUR, 0x00020000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = IO_VDDIO2_HSLV::is(true);
            static constexpr auto Clr = IO_VDDIO2_HSLV::is(false);
        };

        /// IWDG Stop mode freeze option status bit
        struct IWDG_STOP : hwreg::Field<OPTSR_CUR, 0x00100000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = IWDG_STOP::is(true);
            static constexpr auto Clr = IWDG_STOP::is(false);
        };

        /// IWDG Standby mode freeze option status bit
        struct IWDG_STDBY : hwreg::Field<OPTSR_CUR, 0x00200000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = IWDG_STDBY::is(true);
            static constexpr auto Clr = IWDG_STDBY::is(false);
        };

        /// Available only on cryptography enabled devices.
        ///   0xb4: OEM-iRoT (user flash) selected.
        ///   0xc3: ST-iRoT (system flash) selected
        struct BOOT_UBE : hwreg::Field<OPTSR_CUR, 0x3fc00000u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Bank swapping option status bit
        struct SWAP_BANK : hwreg::Field<OPTSR_CUR, 0x80000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SWAP_BANK::is(true);
            static constexpr auto Clr = SWAP_BANK::is(false);
        };
    };

    /// FLASH option status register
    struct OPTSR_PRG : hwreg::Reg<Base + 0x054u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Brownout level option configuration bit
        ///   0x1: BOR Level 2, the threshold level is medium (around 2.
        ///   0x2: BOR Level 3, the threshold level is high (around 2.
        struct BOR_LEV : hwreg::Field<OPTSR_PRG, 0x00000003u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Brownout high enable configuration bit
        struct BORH_EN : hwreg::Field<OPTSR_PRG, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BORH_EN::val(true);
            static constexpr auto Clr = BORH_EN::val(false);
        };

        /// IWDG control mode option configuration bit
        struct IWDG_SW : hwreg::Field<OPTSR_PRG, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IWDG_SW::val(true);
            static constexpr auto Clr = IWDG_SW::val(false);
        };

        /// WWDG control mode option configuration bit
        struct WWDG_SW : hwreg::Field<OPTSR_PRG, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = WWDG_SW::val(true);
            static constexpr auto Clr = WWDG_SW::val(false);
        };

        /// Core domain Stop entry reset option configuration bit
        struct NRST_STOP : hwreg::Field<OPTSR_PRG, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = NRST_STOP::val(true);
            static constexpr auto Clr = NRST_STOP::val(false);
        };

        /// Core domain Standby entry reset option configuration bit
        struct NRST_STDBY : hwreg::Field<OPTSR_PRG, 0x00000080u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = NRST_STDBY::val(true);
            static constexpr auto Clr = NRST_STDBY::val(false);
        };

        /// Life state code (based on Hamming 8,4).
        struct PRODUCT_STATE : hwreg::Field<OPTSR_PRG, 0x0000ff00u, uint32_t, hwreg::Access::ReadWrite> {};

        /// High-speed IO at low VDD voltage configuration bit.
        struct IO_VDD_HSLV : hwreg::Field<OPTSR_PRG, 0x00010000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IO_VDD_HSLV::val(true);
            static constexpr auto Clr = IO_VDD_HSLV::val(false);
        };

        /// High-speed IO at low VDDIO2 voltage configuration bit.
        struct IO_VDDIO2_HSLV : hwreg::Field<OPTSR_PRG, 0x00020000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IO_VDDIO2_HSLV::val(true);
            static constexpr auto Clr = IO_VDDIO2_HSLV::val(false);
        };

        /// IWDG Stop mode freeze option status bit
        struct IWDG_STOP : hwreg::Field<OPTSR_PRG, 0x00100000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IWDG_STOP::val(true);
            static constexpr auto Clr = IWDG_STOP::val(false);
        };

        /// IWDG Standby mode freeze option status bit
        struct IWDG_STDBY : hwreg::Field<OPTSR_PRG, 0x00200000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = IWDG_STDBY::val(true);
            static constexpr auto Clr = IWDG_STDBY::val(false);
        };

        /// Available only on cryptography enabled devices.
        ///   0xb4: OEM-iRoT (user flash) selected.
        ///   0xc3: ST-iRoT (system flash) selected
        struct BOOT_UBE : hwreg::Field<OPTSR_PRG, 0x3fc00000u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Bank swapping option configuration bit
        struct SWAP_BANK : hwreg::Field<OPTSR_PRG, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SWAP_BANK::val(true);
            static constexpr auto Clr = SWAP_BANK::val(false);
        };
    };

    /// FLASH non-secure EPOCH register
    struct NSEPOCHR_CUR : hwreg::Reg<Base + 0x060u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Non-volatile non-secure EPOCH counter
        struct NS_EPOCH : hwreg::Field<NSEPOCHR_CUR, 0x00ffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH secure EPOCH register
    struct SECEPOCHR_CUR : hwreg::Reg<Base + 0x068u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Non-volatile secure EPOCH counter
        struct SEC_EPOCH : hwreg::Field<SECEPOCHR_CUR, 0x00ffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH option status register 2
    struct OPTSR2_CUR : hwreg::Reg<Base + 0x070u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// SRAM1 and SRAM3 erase upon system reset
        struct SRAM13_RST : hwreg::Field<OPTSR2_CUR, 0x00000004u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SRAM13_RST::is(true);
            static constexpr auto Clr = SRAM13_RST::is(false);
        };

        /// SRAM2 erase when system reset
        struct SRAM2_RST : hwreg::Field<OPTSR2_CUR, 0x00000008u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SRAM2_RST::is(true);
            static constexpr auto Clr = SRAM2_RST::is(false);
        };

        /// Backup RAM ECC detection and correction disable
        struct BKPRAM_ECC : hwreg::Field<OPTSR2_CUR, 0x00000010u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BKPRAM_ECC::is(true);
            static constexpr auto Clr = BKPRAM_ECC::is(false);
        };

        /// SRAM3 ECC detection and correction disable
        struct SRAM3_ECC : hwreg::Field<OPTSR2_CUR, 0x00000020u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SRAM3_ECC::is(true);
            static constexpr auto Clr = SRAM3_ECC::is(false);
        };

        /// SRAM2 ECC detection and correction disable
        struct SRAM2_ECC : hwreg::Field<OPTSR2_CUR, 0x00000040u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SRAM2_ECC::is(true);
            static constexpr auto Clr = SRAM2_ECC::is(false);
        };

        /// USB power delivery configuration option bit
        struct USBPD_DIS : hwreg::Field<OPTSR2_CUR, 0x00000100u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = USBPD_DIS::is(true);
            static constexpr auto Clr = USBPD_DIS::is(false);
        };

        /// TrustZone enable configuration bits
        ///   0xb4: TrustZone enabled.
        ///   0xc3: TrustZone disabled
        struct TZEN : hwreg::Field<OPTSR2_CUR, 0xff000000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH option status register 2
    struct OPTSR2_PRG : hwreg::Reg<Base + 0x074u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// SRAM1 and SRAM3 erase upon system reset
        struct SRAM1_3_RST : hwreg::Field<OPTSR2_PRG, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM1_3_RST::val(true);
            static constexpr auto Clr = SRAM1_3_RST::val(false);
        };

        /// SRAM2 erase when system reset
        struct SRAM2_RST : hwreg::Field<OPTSR2_PRG, 0x00000008u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM2_RST::val(true);
            static constexpr auto Clr = SRAM2_RST::val(false);
        };

        /// Backup RAM ECC detection and correction disable
        struct BKPRAM_ECC : hwreg::Field<OPTSR2_PRG, 0x00000010u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = BKPRAM_ECC::val(true);
            static constexpr auto Clr = BKPRAM_ECC::val(false);
        };

        /// SRAM3 ECC detection and correction disable
        struct SRAM3_ECC : hwreg::Field<OPTSR2_PRG, 0x00000020u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM3_ECC::val(true);
            static constexpr auto Clr = SRAM3_ECC::val(false);
        };

        /// SRAM2 ECC detection and correction disable
        struct SRAM2_ECC : hwreg::Field<OPTSR2_PRG, 0x00000040u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = SRAM2_ECC::val(true);
            static constexpr auto Clr = SRAM2_ECC::val(false);
        };

        /// USB power delivery configuration option bit
        struct USBPD_DIS : hwreg::Field<OPTSR2_PRG, 0x00000100u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = USBPD_DIS::val(true);
            static constexpr auto Clr = USBPD_DIS::val(false);
        };

        /// TrustZone enable configuration bits
        ///   0xb4: TrustZone enabled
        ///   0xc3: TrustZone disabled
        struct TZEN : hwreg::Field<OPTSR2_PRG, 0xff000000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH non-secure boot register
    struct NSBOOTR_CUR : hwreg::Reg<Base + 0x080u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Field locking the values of SWAP_BANK, and NSBOOTADD settings.
        ///   0xb4: NSBOOTADD is frozen.
        ///   0xc3: SWAP_BANK and NSBOOTADD can still be modified following their individual rules.
        struct NSBOOT_LOCK : hwreg::Field<NSBOOTR_CUR, 0x000000ffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Non secure unique boot entry address
        struct NSBOOTADD : hwreg::Field<NSBOOTR_CUR, 0xffffff00u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH non-secure boot register
    struct NSBOOTR_PRG : hwreg::Reg<Base + 0x084u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Field locking the values of SWAP_ BANK, and NSBOOTADD settings.
        ///   0xb4: NSBOOTADD is frozen.
        ///   0xc3: SWAP_ BANK and NSBOOTADD can still be modified following their individual rules.
        struct NSBOOT_LOCK : hwreg::Field<NSBOOTR_PRG, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Non secure unique boot entry address
        struct NSBOOTADD : hwreg::Field<NSBOOTR_PRG, 0xffffff00u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH secure boot register
    struct SECBOOTR_CUR : hwreg::Reg<Base + 0x088u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Field locking the values of UBE, SWAP_BANK, and SECBOOTADD settings.
        ///   0xb4: BOOT_UBE and SECBOOTADD are frozen.
        ///   0xc3: BOOT_UBE, SWAP_BANK and SECBOOTADD can still be modified following their individual rules.
        struct SECBOOT_LOCK : hwreg::Field<SECBOOTR_CUR, 0x000000ffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Unique boot entry secure address
        struct SECBOOTADD : hwreg::Field<SECBOOTR_CUR, 0xffffff00u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH secure boot register
    struct BOOTR_PRG : hwreg::Reg<Base + 0x08cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Field locking the values of UBE, SWAP_ BANK, and SECBOOTADD setting.
        ///   0xb4: BOOT_UBE and SECBOOTADD are frozen.
        ///   0xc3: BOOT_UBE, SWAP_ BANK and SECBOOTADD can still be modified following their individual rules.
        struct SECBOOT_LOCK : hwreg::Field<BOOTR_PRG, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Secure unique boot entry address.
        struct SECBOOTADD : hwreg::Field<BOOTR_PRG, 0xffffff00u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH non-secure OTP block lock
    struct OTPBLR_CUR : hwreg::Reg<Base + 0x090u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// OTP block lock
        struct LOCKBL : hwreg::Field<OTPBLR_CUR, 0xffffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH non-secure OTP block lock
    struct OTPBLR_PRG : hwreg::Reg<Base + 0x094u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// OTP block lock
        struct LOCKBL : hwreg::Field<OTPBLR_PRG, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH secure block based register for Bank1
    struct SECBB1R1 : hwreg::Reg<Base + 0x0a0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Secure/non-secure 8 Kbytes flash Bank1 sector attributes
        ///   0x0: sector (32 * (x-1) + y) in Bank1 is non secure.
        ///   0x1: sector (32 * (x-1) + y) in Bank1 is secure.
        struct SECBB1 : hwreg::Field<SECBB1R1, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH secure block based register for Bank1
    struct SECBB1R2 : hwreg::Reg<Base + 0x0a4u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Secure/non-secure 8 Kbytes flash Bank1 sector attributes
        ///   0x0: sector (32 * (x-1) + y) in Bank1 is non secure.
        ///   0x1: sector (32 * (x-1) + y) in Bank1 is secure.
        struct SECBB1 : hwreg::Field<SECBB1R2, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH secure block based register for Bank1
    struct SECBB1R3 : hwreg::Reg<Base + 0x0a8u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Secure/non-secure 8 Kbytes flash Bank1 sector attributes
        ///   0x0: sector (32 * (x-1) + y) in Bank1 is non secure.
        ///   0x1: sector (32 * (x-1) + y) in Bank1 is secure.
        struct SECBB1 : hwreg::Field<SECBB1R3, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH secure block based register for Bank1
    struct SECBB1R4 : hwreg::Reg<Base + 0x0acu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Secure/non-secure 8 Kbytes flash Bank1 sector attributes
        ///   0x0: sector (32 * (x-1) + y) in Bank1 is non secure.
        ///   0x1: sector (32 * (x-1) + y) in Bank1 is secure.
        struct SECBB1 : hwreg::Field<SECBB1R4, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH privilege block based register for Bank1
    struct PRIVBB1R1 : hwreg::Reg<Base + 0x0c0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Privileged/unprivileged 8-Kbyte flash Bank1 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank1 is unprivileged.
        ///   0x1: sector (32 * (x-1) + y) in Bank1 is privileged.
        struct PRIVBB1 : hwreg::Field<PRIVBB1R1, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH privilege block based register for Bank1
    struct PRIVBB1R2 : hwreg::Reg<Base + 0x0c4u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Privileged/unprivileged 8-Kbyte flash Bank1 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank1 is unprivileged.
        ///   0x1: sector (32 * (x-1) + y) in Bank1 is privileged.
        struct PRIVBB1 : hwreg::Field<PRIVBB1R2, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH privilege block based register for Bank1
    struct PRIVBB1R3 : hwreg::Reg<Base + 0x0c8u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Privileged/unprivileged 8-Kbyte flash Bank1 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank1 is unprivileged.
        ///   0x1: sector (32 * (x-1) + y) in Bank1 is privileged.
        struct PRIVBB1 : hwreg::Field<PRIVBB1R3, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH privilege block based register for Bank1
    struct PRIVBB1R4 : hwreg::Reg<Base + 0x0ccu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Privileged/unprivileged 8-Kbyte flash Bank1 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank1 is unprivileged.
        ///   0x1: sector (32 * (x-1) + y) in Bank1 is privileged.
        struct PRIVBB1 : hwreg::Field<PRIVBB1R4, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH security watermark for Bank1
    struct SECWM1R_CUR : hwreg::Reg<Base + 0x0e0u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Bank1 security WM area 1 start sector
        struct SECWM1_STRT : hwreg::Field<SECWM1R_CUR, 0x0000007fu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Bank1 security WM area 1 end sector
        struct SECWM1_END : hwreg::Field<SECWM1R_CUR, 0x007f0000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH security watermark for Bank1
    struct SECWM1R_PRG : hwreg::Reg<Base + 0x0e4u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Bank1 security WM area 1 start sector
        struct SECWM1_STRT : hwreg::Field<SECWM1R_PRG, 0x0000007fu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Bank1 security WM area 1 end sector
        struct SECWM1_END : hwreg::Field<SECWM1R_PRG, 0x007f0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH write sector group protection for Bank1
    struct WRP1R_CUR : hwreg::Reg<Base + 0x0e8u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Bank1 sector group protection option status byte
        struct WRPSG1 : hwreg::Field<WRP1R_CUR, 0xffffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH write sector group protection for Bank1
    struct WRP1R_PRG : hwreg::Reg<Base + 0x0ecu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Bank1 sector group protection option status byte
        struct WRPSG1 : hwreg::Field<WRP1R_PRG, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH data sector configuration Bank1
    struct EDATA1R_CUR : hwreg::Reg<Base + 0x0f0u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// EDATA1_STRT contains the start sectors of the flash high-cycle data area in Bank1 There is no hardware effect to those bits.
        ///   0x0: The last sector of Bank1 is reserved for flash high-cycle data
        ///   0x1: The two last sectors of Bank1 are reserved for flash high-cycle data
        ///   0x2: The three last sectors of Bank1 are reserved for flash high-cycle data
        ///   0x7: The eight last sectors of Bank1 are reserved for flash high-cycle data
        struct EDATA1_STRT : hwreg::Field<EDATA1R_CUR, 0x00000007u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Bank1 flash high-cycle data enable
        struct EDATA1_EN : hwreg::Field<EDATA1R_CUR, 0x00008000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EDATA1_EN::is(true);
            static constexpr auto Clr = EDATA1_EN::is(false);
        };
    };

    /// FLASH data sector configuration Bank1
    struct EDATA1R_PRG : hwreg::Reg<Base + 0x0f4u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// EDATA1_STRT contains the start sectors of the flash high-cycle data area in Bank1 There is no hardware effect to those bits.
        ///   0x0: The last sector of Bank1 is reserved for flash high-cycle data
        ///   0x1: The two last sectors of Bank1 are reserved for flash high-cycle data
        ///   0x2: The three last sectors of Bank1 are reserved for flash high-cycle data
        struct EDATA1_STRT : hwreg::Field<EDATA1R_PRG, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Bank1 flash high-cycle data enable
        struct EDATA1_EN : hwreg::Field<EDATA1R_PRG, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EDATA1_EN::val(true);
            static constexpr auto Clr = EDATA1_EN::val(false);
        };
    };

    /// FLASH HDP Bank1 configuration
    struct HDP1R_CUR : hwreg::Reg<Base + 0x0f8u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// HDPL barrier start set in number of 8-Kbyte sectors
        struct HDP1_STRT : hwreg::Field<HDP1R_CUR, 0x0000007fu, uint32_t, hwreg::Access::ReadOnly> {};

        /// HDPL barrier end set in number of 8-Kbyte sectors
        struct HDP1_END : hwreg::Field<HDP1R_CUR, 0x007f0000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH HDP Bank1 configuration
    struct HDP1R_PRG : hwreg::Reg<Base + 0x0fcu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// HDPL barrier start set in number of 8-Kbyte sectors
        struct HDP1_STRT : hwreg::Field<HDP1R_PRG, 0x0000007fu, uint32_t, hwreg::Access::ReadWrite> {};

        /// HDPL barrier end set in number of 8-Kbyte sectors
        struct HDP1_END : hwreg::Field<HDP1R_PRG, 0x007f0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH ECC correction register
    struct ECCCORR : hwreg::Reg<Base + 0x100u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// ECC error address
        struct ADDR_ECC : hwreg::Field<ECCCORR, 0x0000ffffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Single ECC error corrected in flash OB Keys storage area.
        struct OBK_ECC : hwreg::Field<ECCCORR, 0x00100000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OBK_ECC::is(true);
            static constexpr auto Clr = OBK_ECC::is(false);
        };

        /// ECC fail for corrected ECC error in flash high-cycle data area
        struct EDATA_ECC : hwreg::Field<ECCCORR, 0x00200000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EDATA_ECC::is(true);
            static constexpr auto Clr = EDATA_ECC::is(false);
        };

        /// ECC fail bank for corrected ECC error
        struct BK_ECC : hwreg::Field<ECCCORR, 0x00400000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BK_ECC::is(true);
            static constexpr auto Clr = BK_ECC::is(false);
        };

        /// ECC fail for corrected ECC error in system flash memory
        struct SYSF_ECC : hwreg::Field<ECCCORR, 0x00800000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SYSF_ECC::is(true);
            static constexpr auto Clr = SYSF_ECC::is(false);
        };

        /// OTP ECC error bit
        struct OTP_ECC : hwreg::Field<ECCCORR, 0x01000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OTP_ECC::is(true);
            static constexpr auto Clr = OTP_ECC::is(false);
        };

        /// ECC single correction error interrupt enable bit
        struct ECCCIE : hwreg::Field<ECCCORR, 0x02000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ECCCIE::val(true);
            static constexpr auto Clr = ECCCIE::val(false);
        };

        /// ECC correction set by hardware when single ECC error has been detected and corrected.
        struct ECCC : hwreg::Field<ECCCORR, 0x40000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ECCC::val(true);
            static constexpr auto Clr = ECCC::val(false);
        };
    };

    /// FLASH ECC detection register
    struct ECCDETR : hwreg::Reg<Base + 0x104u, 0x00000000u, hwreg::Access::ReadWrite, true, 0x00000000u>
    {
        /// ECC error address
        struct ADDR_ECC : hwreg::Field<ECCDETR, 0x0000ffffu, uint32_t, hwreg::Access::ReadOnly> {};

        /// ECC fail double ECC error in flash OB Keys storage area.
        struct OBK_ECC : hwreg::Field<ECCDETR, 0x00100000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OBK_ECC::is(true);
            static constexpr auto Clr = OBK_ECC::is(false);
        };

        /// ECC fail double ECC error in flash high-cycle data area
        struct EDATA_ECC : hwreg::Field<ECCDETR, 0x00200000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EDATA_ECC::is(true);
            static constexpr auto Clr = EDATA_ECC::is(false);
        };

        /// ECC fail bank for double ECC error
        struct BK_ECC : hwreg::Field<ECCDETR, 0x00400000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = BK_ECC::is(true);
            static constexpr auto Clr = BK_ECC::is(false);
        };

        /// ECC fail for double ECC error in system flash memory
        struct SYSF_ECC : hwreg::Field<ECCDETR, 0x00800000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SYSF_ECC::is(true);
            static constexpr auto Clr = SYSF_ECC::is(false);
        };

        /// OTP ECC error bit
        struct OTP_ECC : hwreg::Field<ECCDETR, 0x01000000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = OTP_ECC::is(true);
            static constexpr auto Clr = OTP_ECC::is(false);
        };

        /// ECC detection
        struct ECCD : hwreg::Field<ECCDETR, 0x80000000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ECCD::val(true);
            static constexpr auto Clr = ECCD::val(false);
        };
    };

    /// FLASH ECC data
    struct ECCDR : hwreg::Reg<Base + 0x108u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// ECC error data
        struct DATA_ECC : hwreg::Field<ECCDR, 0x0000ffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH secure block-based register for Bank2
    struct SECBB2R1 : hwreg::Reg<Base + 0x1a0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Secure/non-secure flash Bank2 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank2 is non secure
        ///   0x1: sector (32 * (x-1) + y) in Bank2 is secure
        struct SECBB2 : hwreg::Field<SECBB2R1, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH secure block-based register for Bank2
    struct SECBB2R2 : hwreg::Reg<Base + 0x1a4u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Secure/non-secure flash Bank2 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank2 is non secure
        ///   0x1: sector (32 * (x-1) + y) in Bank2 is secure
        struct SECBB2 : hwreg::Field<SECBB2R2, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH secure block-based register for Bank2
    struct SECBB2R3 : hwreg::Reg<Base + 0x1a8u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Secure/non-secure flash Bank2 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank2 is non secure
        ///   0x1: sector (32 * (x-1) + y) in Bank2 is secure
        struct SECBB2 : hwreg::Field<SECBB2R3, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH secure block-based register for Bank2
    struct SECBB2R4 : hwreg::Reg<Base + 0x1acu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Secure/non-secure flash Bank2 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank2 is non secure
        ///   0x1: sector (32 * (x-1) + y) in Bank2 is secure
        struct SECBB2 : hwreg::Field<SECBB2R4, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH privilege block-based register for Bank2
    struct PRIVBB2R1 : hwreg::Reg<Base + 0x1c0u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Privileged / non-privileged 8-Kbyte flash Bank2 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank2 is unprivileged
        ///   0x1: sector (32 * (x-1) + y) in Bank2 is privileged
        struct PRIVBB2 : hwreg::Field<PRIVBB2R1, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH privilege block-based register for Bank2
    struct PRIVBB2R2 : hwreg::Reg<Base + 0x1c4u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Privileged / non-privileged 8-Kbyte flash Bank2 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank2 is unprivileged
        ///   0x1: sector (32 * (x-1) + y) in Bank2 is privileged
        struct PRIVBB2 : hwreg::Field<PRIVBB2R2, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH privilege block-based register for Bank2
    struct PRIVBB2R3 : hwreg::Reg<Base + 0x1c8u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Privileged / non-privileged 8-Kbyte flash Bank2 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank2 is unprivileged
        ///   0x1: sector (32 * (x-1) + y) in Bank2 is privileged
        struct PRIVBB2 : hwreg::Field<PRIVBB2R3, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH privilege block-based register for Bank2
    struct PRIVBB2R4 : hwreg::Reg<Base + 0x1ccu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Privileged / non-privileged 8-Kbyte flash Bank2 sector attribute
        ///   0x0: sectors (32 * (x-1) + y) in Bank2 is unprivileged
        ///   0x1: sector (32 * (x-1) + y) in Bank2 is privileged
        struct PRIVBB2 : hwreg::Field<PRIVBB2R4, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH security watermark for Bank2
    struct SECWM2R_CUR : hwreg::Reg<Base + 0x1e0u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Bank2 security WM area start sector
        struct SECWM2_STRT : hwreg::Field<SECWM2R_CUR, 0x0000007fu, uint32_t, hwreg::Access::ReadOnly> {};

        /// Bank2 security WM end sector
        struct SECWM2_END : hwreg::Field<SECWM2R_CUR, 0x007f0000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH security watermark for Bank2
    struct SECWM2R_PRG : hwreg::Reg<Base + 0x1e4u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Bank2 security WM area start sector
        struct SECWM2_STRT : hwreg::Field<SECWM2R_PRG, 0x0000007fu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Bank2 security WM area end sector
        struct SECWM2_END : hwreg::Field<SECWM2R_PRG, 0x007f0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH write sector group protection for Bank2
    struct WRP2R_CUR : hwreg::Reg<Base + 0x1e8u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// Bank2 sector group protection option status byte
        struct WRPSG2 : hwreg::Field<WRP2R_CUR, 0xffffffffu, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH write sector group protection for Bank2
    struct WRP2R_PRG : hwreg::Reg<Base + 0x1ecu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Bank2 sector group protection option status byte
        struct WRPSG2 : hwreg::Field<WRP2R_PRG, 0xffffffffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// FLASH data sectors configuration Bank2
    struct EDATA2R_CUR : hwreg::Reg<Base + 0x1f0u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// EDATA2_STRT contains the start sectors of the flash high-cycle data area in Bank2 There is no hardware effect to those bits.
        ///   0x0: The last sector of Bank2 is reserved for flash high-cycle data
        ///   0x1: The two last sectors of Bank2 are reserved for flash high-cycle data
        ///   0x2: The three last sectors of Bank2 are reserved for flash high-cycle data
        struct EDATA2_STRT : hwreg::Field<EDATA2R_CUR, 0x00000007u, uint32_t, hwreg::Access::ReadOnly> {};

        /// Bank2 flash high-cycle data enable
        struct EDATA2_EN : hwreg::Field<EDATA2R_CUR, 0x00008000u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = EDATA2_EN::is(true);
            static constexpr auto Clr = EDATA2_EN::is(false);
        };
    };

    /// FLASH data sector configuration Bank2
    struct EDATA2R_PRG : hwreg::Reg<Base + 0x1f4u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// EDATA2_STRT contains the start sectors of the flash high-cycle data area in Bank2 There is no hardware effect to those bits.
        ///   0x0: The last sector of Bank2 is reserved for flash high-cycle data.
        ///   0x1: The two last sectors of Bank2 are reserved for flash high-cycle data.
        ///   0x2: The three last sectors of Bank2 are reserved for flash high-cycle data.
        struct EDATA2_STRT : hwreg::Field<EDATA2R_PRG, 0x00000007u, uint32_t, hwreg::Access::ReadWrite> {};

        /// Bank2 flash high-cycle data enable
        struct EDATA2_EN : hwreg::Field<EDATA2R_PRG, 0x00008000u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EDATA2_EN::val(true);
            static constexpr auto Clr = EDATA2_EN::val(false);
        };
    };

    /// FLASH HDP Bank2 configuration
    struct HDP2R_CUR : hwreg::Reg<Base + 0x1f8u, 0x00000000u, hwreg::Access::ReadOnly>
    {
        /// HDPL barrier start set in number of 8-Kbyte sectors
        struct HDP2_STRT : hwreg::Field<HDP2R_CUR, 0x0000007fu, uint32_t, hwreg::Access::ReadOnly> {};

        /// HDPL barrier end set in number of 8-Kbyte sectors
        struct HDP2_END : hwreg::Field<HDP2R_CUR, 0x007f0000u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// FLASH HDP Bank2 configuration
    struct HDP2R_PRG : hwreg::Reg<Base + 0x1fcu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// HDPL barrier start set in number of 8-Kbyte sectors
        struct HDP2_STRT : hwreg::Field<HDP2R_PRG, 0x0000007fu, uint32_t, hwreg::Access::ReadWrite> {};

        /// HDPL barrier end set in number of 8-Kbyte sectors
        struct HDP2_END : hwreg::Field<HDP2R_PRG, 0x007f0000u, uint32_t, hwreg::Access::ReadWrite> {};
    };
};
} // namespace detail

/// FLASH: Mustang_FLASH register block
using flash = detail::Flash_<hwreg::secure ? 0x50022000u : 0x40022000u>;

} // namespace hw

#endif /* HWREG_HW_FLASH_HPP_ */

/**
* @file     Flash.cpp
* @brief    Embedded flash: inactive bank and bank swap, see Flash.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/

#include "Flash.hpp"

#include "stm32h5xx.h"
#include "HwReg/stm32h533/flash.hpp"
#include "HwReg/stm32h533/icache.hpp"
#include "BoardConfig.hpp"

namespace Flash
{

namespace
{
using flash = hw::flash;

// RM0481 7.11.2 / 7.11.4: unlock keys of FLASH_NSCR and FLASH_OPTCR
constexpr uint32_t nsKey1 = 0x45670123u;
constexpr uint32_t nsKey2 = 0xCDEF89ABu;
constexpr uint32_t optKey1 = 0x08192A3Bu;
constexpr uint32_t optKey2 = 0x4C5D6E7Fu;

// FLASH_NSSR error flags (WRPERR .. OPTCHANGEERR)
constexpr uint32_t errorMask = 0x00FE0000u;

/// RM0481 7.3.5 step 2: no operation ongoing, write and data buffer empty.
void waitIdle(void)
{
    while(flash::NSSR::BSY::read() || flash::NSSR::WBNE::read() || flash::NSSR::DBNE::read())
    {
    }
}

void clearErrors(void)
{
    hwreg::write(flash::NSCCR::CLR_EOP::Set | flash::NSCCR::CLR_WRPERR::Set | flash::NSCCR::CLR_PGSERR::Set
               | flash::NSCCR::CLR_STRBERR::Set | flash::NSCCR::CLR_INCERR::Set | flash::NSCCR::CLR_OBKERR::Set
               | flash::NSCCR::CLR_OBKWERR::Set | flash::NSCCR::CLR_OPTCHANGEERR::Set);
}

bool hasError(void)
{
    return (flash::NSSR::readRaw() & errorMask) != 0;
}

/// Unlocks FLASH_NSCR. Only if locked: unlocking an unlocked register locks it
/// until the next reset (RM0481 7.3.5).
void unlock(void)
{
    if(flash::NSCR::LOCK::read())
    {
        hwreg::write(flash::NSKEYR::NSKEY::val(nsKey1));
        hwreg::write(flash::NSKEYR::NSKEY::val(nsKey2));
    }
}

void lock(void)
{
    hwreg::modify(flash::NSCR::LOCK::Set);
}

volatile bool probing = false;
volatile bool probeEccError = false;
} // namespace

bool banksSwapped(void)
{
    return flash::OPTCR::SWAP_BANK::read();
}

bool eraseOtherSector(uint32_t sector)
{
    if(sector >= sectorsPerBank)
    {
        return false;
    }
    waitIdle();
    clearErrors();
    unlock();

    // RM0481 7.3.6: BKSEL selects the PHYSICAL bank, the inactive one is
    // bank 2 without swap and bank 1 with swap.
    hwreg::modify(flash::NSCR::BKSEL::valUnchecked(!banksSwapped()), flash::NSCR::SER::Set, flash::NSCR::SNB::valUnchecked(sector));
    hwreg::modify(flash::NSCR::STRT::Set);
    waitIdle();
    const bool ok = !hasError();
    hwreg::modify(flash::NSCR::SER::Clr);
    lock();
    return ok;
}

bool programOther(uint32_t offset, const uint32_t (&word)[4])
{
    if(offset % wordSize != 0 || offset >= bankSize)
    {
        return false;
    }
    waitIdle();
    clearErrors();
    unlock();

    // RM0481 7.3.5 single-write sequence: PG, one aligned flash word.
    hwreg::modify(flash::NSCR::PG::Set);
    volatile uint32_t * const dst = reinterpret_cast<volatile uint32_t *>(otherBankBase + offset);
    for(uint32_t i = 0; i < 4; i++)
    {
        dst[i] = word[i];
    }
    __DSB();
    waitIdle();
    const bool ok = !hasError();
    hwreg::modify(flash::NSCR::PG::Clr);
    lock();
    return ok;
}

bool setSwap(bool swapped)
{
    // RM0481 7.3.11 / 7.4.3
    waitIdle();
    clearErrors();
    if(flash::OPTCR::OPTLOCK::read())       // unlock only if locked, see unlock()
    {
        hwreg::write(flash::OPTKEYR::OPTKEY::val(optKey1));
        hwreg::write(flash::OPTKEYR::OPTKEY::val(optKey2));
    }

    // All other option bits as they are.
    constexpr uint32_t swapMask = flash::OPTSR_PRG::SWAP_BANK::mask;
    const uint32_t current = flash::OPTSR_CUR::readRaw();
    flash::OPTSR_PRG::writeRaw(swapped ? (current | swapMask) : (current & ~swapMask));
    hwreg::modify(flash::OPTCR::OPTSTRT::Set);
    waitIdle();

    const bool ok = !hasError() && flash::OPTSR_CUR::SWAP_BANK::read() == swapped;
    hwreg::modify(flash::OPTCR::OPTLOCK::Set);
    return ok;
}

void invalidateICache(void)
{
    // RM0481 8.4.5: CACHEINV starts the invalidation, BSYENDF marks its end
    hwreg::write(ICacheConfig::cr | hw::icache::CR::CACHEINV::Set);
    hwreg::waitUntil(hw::icache::SR::BSYENDF::Set);
    hwreg::write(hw::icache::FCR::CBSYENDF::Set);
}

void beginProbe(void)
{
    probeEccError = false;
    invalidateICache();
    probing = true;
}

bool endProbe(void)
{
    probing = false;
    return !probeEccError;
}

bool handleEccNmi(void)
{
    // RM0481 7.11.42: ECCD raises the NMI, cleared by writing 1. Errors in the
    // system flash, OTP, OBK or high-cycle data area are never ignored.
    if(!probing || !flash::ECCDETR::ECCD::read() || flash::ECCDETR::SYSF_ECC::read() || flash::ECCDETR::OTP_ECC::read()
       || flash::ECCDETR::OBK_ECC::read() || flash::ECCDETR::EDATA_ECC::read())
    {
        return false;
    }
    hwreg::write(flash::ECCDETR::ECCD::Set);
    probeEccError = true;
    return true;
}

} // namespace Flash

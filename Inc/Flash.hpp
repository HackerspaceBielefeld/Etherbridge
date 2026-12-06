/**
* @file     Flash.hpp
* @brief    Embedded flash: erase and program the inactive bank, swap the banks
*           (RM0481 7, STM32H533: two banks of 32 sectors x 8 KB).
*
*           The running firmware is always in the bank mapped at 0x08000000
*           (the "active" bank), the other one is mapped at 0x08040000. Which
*           physical bank is active depends on the SWAP_BANK option bit. The
*           erase command addresses PHYSICAL banks (BKSEL, RM0481 7.3.11), so
*           eraseOtherSector() picks the bank from SWAP_BANK.
*
*           Programming the inactive bank does not stall the code running from
*           the active one (RM0481 7.3.5: only reads of the bank being written
*           stall).
*
*           Note for external programmers (ST-Link): they write the PHYSICAL
*           sectors, the bank swap does not apply to them. With SWAP_BANK = 1
*           a chip erase with SWAP_BANK reset to 0 is needed before flashing.
*
*           Main loop only, not reentrant.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef FLASH_HPP_
#define FLASH_HPP_

#include <cstdint>

namespace Flash
{

constexpr uint32_t base = 0x08000000;           // active bank
constexpr uint32_t bankSize = 256u * 1024u;
constexpr uint32_t otherBankBase = base + bankSize;
constexpr uint32_t sectorSize = 8u * 1024u;
constexpr uint32_t sectorsPerBank = bankSize / sectorSize;
constexpr uint32_t wordSize = 16;               // flash word: 128 bits + ECC, smallest unit to program

/// true if physical bank 2 is mapped at 0x08000000 (FLASH_OPTCR.SWAP_BANK).
bool banksSwapped(void);

/// Physical number (1 or 2) of the bank the firmware is running from.
inline uint8_t activeBank(void) { return banksSwapped() ? 2 : 1; }

/// Erases sector 0..31 of the inactive bank. BLOCKING: 2 ms typical, 10 ms
/// maximum (DS14539 Table 50). false on error.
bool eraseOtherSector(uint32_t sector);

/// Programs one flash word at offset (multiple of wordSize) in the inactive
/// bank, which must be erased. BLOCKING: 31 us typical, 100 us maximum.
/// false on error.
bool programOther(uint32_t offset, const uint32_t (&word)[4]);

/// Programs the SWAP_BANK option bit. It takes effect at the next reset
/// (RM0481 7.3.11), until then the mapping stays as it is. BLOCKING. false
/// on error. A reset or power loss during the change keeps the old value
/// (RM0481 7.4.3).
bool setSwap(bool swapped);

/// Invalidates the instruction cache, needed before reading programmed or
/// erased flash that may still be cached.
void invalidateICache(void);

/// Reads of the inactive bank between beginProbe() and endProbe() may hit a
/// flash word with a double ECC error (programming cut by a power loss). The
/// NMI that follows is ignored by handleEccNmi(); endProbe() then returns
/// false. beginProbe() also invalidates the instruction cache.
void beginProbe(void);
bool endProbe(void);

/// For the NMI handler: true if the NMI was a double ECC error in the user
/// flash during a probe (flag cleared, return from the NMI is safe).
bool handleEccNmi(void);

} // namespace Flash

#endif /* FLASH_HPP_ */

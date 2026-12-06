/**
* @file     Ota.hpp
* @brief    Firmware update over the web page with the two flash banks.
*
*           1. Upload: the binary file is written into the inactive bank while
*              the firmware keeps running (Flash.hpp). Sectors are erased just
*              before they are needed. The flash words with the image info
*              (ImageInfo.hpp) are held back and written last, so an
*              interrupted upload never leaves an image that looks valid.
*           2. Check: image info (magic, hardware ID, length = file size),
*              vector table, then the CRC-32 of the flash content against the
*              CRC-32 the browser computed of the file. On any error the banks
*              are not swapped, the running firmware stays.
*           3. Trial: the state "trial" is stored in the EEPROM, the banks are
*              swapped (SWAP_BANK) and the device restarts with the new
*              firmware.
*           4. The new firmware must be confirmed (confirm(), the web page does
*              it after the restart). Otherwise it restores the previous one:
*              after OTA_TRIAL_TIMEOUT, or at the start number
*              OTA_TRIAL_BOOTS + 1 (crashes, and hangs via the watchdog).
*           The previous firmware stays in the inactive bank until the next
*           upload: revert() switches back to it at any time.
*
*           The state is kept in the EEPROM behind the configuration block, it
*           survives power losses. boot() must run early, right after the board
*           initialisation, so that a firmware that fails later still rolls
*           back.
*
*           Main loop only.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef OTA_HPP_
#define OTA_HPP_

#include <cstdint>
#include "ImageInfo.hpp"

namespace Ota
{

/// Last event, kept across restarts for the web page.
enum class Event : uint8_t
{
    None = 0,
    Updated,        // new firmware confirmed
    RolledBack,     // new firmware not confirmed, previous one restored
    Reverted,       // switched back to the previous firmware by the user
};

enum class Result : uint8_t
{
    Ok = 0,
    Busy,           // upload already running or restart pending
    InTrial,        // the running firmware is not confirmed yet
    WrongSize,      // file too small, too large or length not as announced
    WrongImage,     // no image info, other hardware, length or vector table wrong
    FlashError,     // erase, program or option byte change failed
    CrcMismatch,    // flash content differs from the file
};

/// Text for the web page.
const char * text(Result result);
const char * text(Event event);

/// Reads the state, counts the start of a firmware on trial and restores the
/// previous one if needed (does not return then). Call after BRD_init().
void boot(void);

/// Main loop: trial timeout, restart after an update or revert.
void poll(void);

/// Accepts the running firmware (end of the trial). No effect without trial.
bool confirm(void);

/// Switches to the firmware in the inactive bank (restart after a short
/// delay, so the HTTP response can go out). false if it has no valid image.
Result revert(void);

// ---- upload (called by the web server) ----------------------------------------

/// Starts an upload of length bytes whose CRC-32 is crc.
Result beginUpload(uint32_t length, uint32_t crc);

/// Next part of the file.
Result uploadData(const uint8_t * data, uint32_t length);

/// Checks the image and starts the trial (restart after a short delay).
Result finishUpload(void);

/// Upload cancelled (connection lost, timeout).
void abortUpload(void);

// ---- state for the web page ---------------------------------------------------

bool inTrial(void);
uint32_t trialRemainingMs(void);
uint8_t trialBoots(void);
Event lastEvent(void);
bool restartPending(void);

/// Image info of the firmware in the inactive bank, nullptr if it holds no
/// valid image (empty, older firmware without image info, upload running).
const ImageInfo * otherImage(void);

} // namespace Ota

#endif /* OTA_HPP_ */

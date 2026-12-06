/**
* @file     Ota.cpp
* @brief    Firmware update with the two flash banks, see Ota.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/

#include "Ota.hpp"

#include <cstddef>
#include <cstring>
#include "Board.hpp"
#include "ConfigStore.hpp"
#include "Flash.hpp"
#include "MsTick.hpp"
#include "Nvic.hpp"
#include "ProjectSettings.h"
#include "crc.hpp"

namespace Ota
{

namespace
{
constexpr uint16_t address = ConfigStore::areaSize;     // EEPROM, behind the configuration block
constexpr uint32_t magic = 0x41544F45;                  // "EOTA" (little endian in the EEPROM)
constexpr uint32_t restartDelay = 1000;                 // ms for the HTTP response before the restart

// RAM of the STM32H533 for the check of the initial stack pointer
constexpr uint32_t ramStart = 0x20000000;
constexpr uint32_t ramEnd = 0x20044000;                 // 272 KB

// Flash words with the image info, written at the end of the upload
constexpr uint32_t holdbackSize = 64;
static_assert(ImageInfo::offset % Flash::wordSize == 0 && holdbackSize % Flash::wordSize == 0
           && sizeof(ImageInfo) <= holdbackSize, "image info must lie in the held back flash words");

enum class State : uint8_t { Idle = 0, Trial = 1 };

/// Stored in the EEPROM. The layout must not change (read by every firmware).
struct Persist
{
    uint32_t magic;
    State state;
    uint8_t trialBank;              // physical bank (1, 2) of the firmware on trial
    uint8_t boots;                  // starts of the firmware on trial
    Event event;
    uint32_t crc;                   // CRC-32 over the bytes before it
};
static_assert(sizeof(Persist) == 12, "OTA state layout must not change");
static_assert(address + sizeof(Persist) <= Eeprom93LC86::SIZE - 4, "OTA state overlaps the self test scratch area");

struct Upload
{
    bool active;
    bool infoChecked;
    uint8_t fill;                   // bytes in word
    uint32_t length;                // announced file size
    uint32_t crc;                   // announced CRC-32
    uint32_t received;
    uint32_t next;                  // offset of the next flash word
    uint32_t erased;                // sectors erased so far
    uint8_t word[Flash::wordSize];
    uint8_t holdback[holdbackSize];
};

Persist persist;
Upload upload;
bool trial = false;
uint32_t trialStart = 0;
bool restart = false;
uint32_t restartAt = 0;

uint32_t crcOf(const Persist & p)
{
    return Crc32::compute(reinterpret_cast<const uint8_t *>(&p), offsetof(Persist, crc));
}

void load(void)
{
    eeprom.readBytes(address, reinterpret_cast<uint8_t *>(&persist), sizeof(persist));
    if(persist.magic != magic || persist.crc != crcOf(persist) || persist.state > State::Trial)
    {
        persist = Persist{magic, State::Idle, 0, 0, Event::None, 0};
    }
}

bool store(void)
{
    persist.magic = magic;
    persist.crc = crcOf(persist);
    return eeprom.updateBytes(address, reinterpret_cast<const uint8_t *>(&persist), sizeof(persist));
}

void setIdle(Event event)
{
    persist.state = State::Idle;
    persist.boots = 0;
    persist.event = event;
}

/// Image info fits this hardware and describes a plausible image.
bool validInfo(const ImageInfo & info)
{
    return info.magic == ImageInfo::magicValue
        && info.infoVersion >= 1
        && info.hardwareId == HARDWARE_ID
        && info.length() >= ImageInfo::offset + sizeof(ImageInfo)
        && info.length() <= Flash::bankSize
        && std::memchr(info.build, '\0', sizeof(info.build)) != nullptr;
}

/// Initial stack pointer in the RAM, reset handler (Thumb) inside the image.
bool validVectors(uint32_t base, uint32_t length)
{
    const uint32_t * vectors = reinterpret_cast<const uint32_t *>(base);
    const uint32_t sp = vectors[0];
    const uint32_t reset = vectors[1];
    return sp > ramStart && sp <= ramEnd && sp % 8 == 0
        && (reset & 1u) != 0
        && (reset & ~1u) >= ImageInfo::linkBase && (reset & ~1u) < ImageInfo::linkBase + length;
}

/// Swaps back to the previous firmware and restarts. Returns only if that is
/// not possible (the caller keeps the trial and tries again later).
void rollback(void)
{
    if(!Flash::setSwap(!Flash::banksSwapped()))
    {
        return;
    }
    // A power loss before store(): the previous firmware finds the trial
    // state with the other bank active and records the rollback itself.
    setIdle(Event::RolledBack);
    store();
    Nvic::systemReset();
}

void scheduleRestart(void)
{
    restart = true;
    restartAt = MsTick::millis() + restartDelay;
}

Result writeWord(void)
{
    const uint32_t offset = upload.next;
    const uint32_t sector = offset / Flash::sectorSize;
    while(upload.erased <= sector)
    {
        if(!Flash::eraseOtherSector(upload.erased))
        {
            return Result::FlashError;
        }
        upload.erased++;
    }

    if(offset >= ImageInfo::offset && offset < ImageInfo::offset + holdbackSize)
    {
        std::memcpy(&upload.holdback[offset - ImageInfo::offset], upload.word, Flash::wordSize);
    }
    else
    {
        uint32_t w[4];
        std::memcpy(w, upload.word, sizeof(w));
        if(!Flash::programOther(offset, w))
        {
            return Result::FlashError;
        }
    }
    upload.next += Flash::wordSize;
    upload.fill = 0;
    return Result::Ok;
}

Result finish(void)
{
    if(upload.received != upload.length)
    {
        return Result::WrongSize;
    }
    if(upload.fill > 0)
    {
        std::memset(&upload.word[upload.fill], 0xFF, Flash::wordSize - upload.fill);     // erased state
        const Result r = writeWord();
        if(r != Result::Ok)
        {
            return r;
        }
    }

    ImageInfo info;
    std::memcpy(&info, upload.holdback, sizeof(info));
    if(!validInfo(info) || info.length() != upload.length)
    {
        return Result::WrongImage;
    }
    Flash::beginProbe();
    const bool vectorsOk = validVectors(Flash::otherBankBase, upload.length);
    if(!Flash::endProbe() || !vectorsOk)
    {
        return Result::WrongImage;
    }

    // Now the image info: from here on the image looks valid.
    for(uint32_t k = 0; k < holdbackSize && ImageInfo::offset + k < upload.next; k += Flash::wordSize)
    {
        uint32_t w[4];
        std::memcpy(w, &upload.holdback[k], sizeof(w));
        if(!Flash::programOther(ImageInfo::offset + k, w))
        {
            Flash::eraseOtherSector(0);
            return Result::FlashError;
        }
    }

    Flash::beginProbe();
    const uint32_t crc = Crc32::compute(reinterpret_cast<const uint8_t *>(Flash::otherBankBase), upload.length);
    if(!Flash::endProbe() || crc != upload.crc)
    {
        Flash::eraseOtherSector(0);     // no image that looks valid, see revert()
        return Result::CrcMismatch;
    }

    persist.state = State::Trial;
    persist.trialBank = Flash::banksSwapped() ? 1 : 2;  // the inactive physical bank
    persist.boots = 0;
    persist.event = Event::None;
    if(!store())
    {
        return Result::FlashError;
    }
    if(!Flash::setSwap(!Flash::banksSwapped()))
    {
        setIdle(Event::None);
        store();
        return Result::FlashError;
    }
    scheduleRestart();
    return Result::Ok;
}
} // namespace

const char * text(Result result)
{
    switch(result)
    {
        case Result::Ok:          return "OK";
        case Result::Busy:        return "Another update is running or the device restarts";
        case Result::InTrial:     return "Confirm or revert the running firmware first";
        case Result::WrongSize:   return "File size not accepted";
        case Result::WrongImage:  return "Not an Etherbridge firmware for this hardware";
        case Result::FlashError:  return "Flash error";
        case Result::CrcMismatch: return "Verification failed (CRC)";
    }
    return "Unknown error";
}

const char * text(Event event)
{
    switch(event)
    {
        case Event::None:       return "none";
        case Event::Updated:    return "updated";
        case Event::RolledBack: return "rolledBack";
        case Event::Reverted:   return "reverted";
    }
    return "none";
}

void boot(void)
{
    load();
    if(persist.state != State::Trial)
    {
        return;
    }
    if(Flash::activeBank() != persist.trialBank)
    {
        // The firmware on trial is not running: the swap did not take effect,
        // or a rollback was cut before its state was stored.
        setIdle(Event::RolledBack);
        store();
        return;
    }
    if(otherImage() == nullptr)
    {
        setIdle(Event::Updated);        // nothing to go back to
        store();
        return;
    }

    persist.boots++;
    if(persist.boots > OTA_TRIAL_BOOTS)
    {
        rollback();                     // returns only on a flash error
    }
    store();
    trial = true;
    trialStart = MsTick::millis();
}

void poll(void)
{
    const uint32_t now = MsTick::millis();
    if(restart && static_cast<int32_t>(now - restartAt) >= 0)
    {
        Nvic::systemReset();
    }
    if(trial && !restart && now - trialStart >= OTA_TRIAL_TIMEOUT)
    {
        rollback();
        trialStart = now;               // flash error: try again after the timeout
    }
}

bool confirm(void)
{
    if(!trial)
    {
        return true;
    }
    setIdle(Event::Updated);
    trial = false;
    return store();
}

Result revert(void)
{
    if(upload.active || restart)
    {
        return Result::Busy;
    }
    if(otherImage() == nullptr)
    {
        return Result::WrongImage;
    }
    if(!Flash::setSwap(!Flash::banksSwapped()))
    {
        return Result::FlashError;
    }
    setIdle(Event::Reverted);
    store();
    trial = false;
    scheduleRestart();
    return Result::Ok;
}

Result beginUpload(uint32_t length, uint32_t crc)
{
    if(upload.active || restart)
    {
        return Result::Busy;
    }
    if(trial)
    {
        return Result::InTrial;         // the inactive bank holds the firmware to go back to
    }
    if(length < ImageInfo::offset + sizeof(ImageInfo) || length > Flash::bankSize)
    {
        return Result::WrongSize;
    }
    upload = Upload{};
    upload.active = true;
    upload.length = length;
    upload.crc = crc;
    std::memset(upload.holdback, 0xFF, sizeof(upload.holdback));
    return Result::Ok;
}

Result uploadData(const uint8_t * data, uint32_t length)
{
    if(!upload.active)
    {
        return Result::Busy;
    }
    if(length > upload.length - upload.received)
    {
        upload.active = false;
        return Result::WrongSize;
    }
    for(uint32_t i = 0; i < length; i++)
    {
        upload.word[upload.fill++] = data[i];
        if(upload.fill == Flash::wordSize)
        {
            const Result r = writeWord();
            if(r != Result::Ok)
            {
                upload.active = false;
                return r;
            }
        }
    }
    upload.received += length;

    // Refuse a wrong file early, not only after the whole upload.
    if(!upload.infoChecked && upload.next >= ImageInfo::offset + holdbackSize)
    {
        ImageInfo info;
        std::memcpy(&info, upload.holdback, sizeof(info));
        if(!validInfo(info) || info.length() != upload.length)
        {
            upload.active = false;
            return Result::WrongImage;
        }
        upload.infoChecked = true;
    }
    return Result::Ok;
}

Result finishUpload(void)
{
    if(!upload.active)
    {
        return Result::Busy;
    }
    const Result r = finish();
    upload.active = false;
    return r;
}

void abortUpload(void)
{
    upload.active = false;
}

bool inTrial(void)
{
    return trial;
}

uint32_t trialRemainingMs(void)
{
    if(!trial)
    {
        return 0;
    }
    const uint32_t elapsed = MsTick::millis() - trialStart;
    return elapsed < OTA_TRIAL_TIMEOUT ? OTA_TRIAL_TIMEOUT - elapsed : 0;
}

uint8_t trialBoots(void)
{
    return trial ? persist.boots : 0;
}

Event lastEvent(void)
{
    return persist.event;
}

bool restartPending(void)
{
    return restart;
}

const ImageInfo * otherImage(void)
{
    if(upload.active)
    {
        return nullptr;
    }
    Flash::beginProbe();
    const ImageInfo & info = ImageInfo::at(Flash::otherBankBase);
    const bool valid = validInfo(info) && validVectors(Flash::otherBankBase, info.length());
    return Flash::endProbe() && valid ? &info : nullptr;
}

} // namespace Ota

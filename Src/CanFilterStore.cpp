/**
* @file     CanFilterStore.cpp
* @brief    CAN acceptance filters in the EEPROM, see CanFilterStore.hpp.
*
* @author   Fki
* @date     07.12.2026
*
* @version  1.0 - Initial version.
*/

#include "CanFilterStore.hpp"

#include <cstring>
#include "Board.hpp"
#include "Watchdog.hpp"
#include "crc.hpp"

namespace CanFilterStore
{

namespace
{
constexpr uint32_t magic = 0x4E434245;      // "EBCN" (little endian in the EEPROM)
constexpr uint16_t layoutVersion = 1;
constexpr uint16_t headerSize = 12;         // magic, version, size, CRC
constexpr uint16_t entrySize = 9;
constexpr uint16_t payloadOffset = headerSize;
constexpr uint16_t entriesOffset = headerSize + 2;
constexpr uint16_t maxSize = entriesOffset + Can::maxFilters * entrySize;
constexpr uint16_t chunk = 16;              // bytes per EEPROM write between watchdog feeds (<= 80 ms)

static_assert(maxSize <= areaSize, "filter block exceeds its EEPROM area");
static_assert(address + areaSize <= Eeprom93LC86::SIZE - 4, "filter block overlaps the self test scratch area");

// Flags byte of an entry
constexpr uint8_t flagExtended = 0x01;
constexpr uint8_t flagReject = 0x02;
constexpr uint8_t typeShift = 2;            // bits 2..3: Can::Filter::Type

// Global rules byte
constexpr uint8_t ruleRejectStd = 0x01;
constexpr uint8_t ruleRejectExt = 0x02;
constexpr uint8_t ruleRejectRemote = 0x04;

void put32(uint8_t * p, uint32_t v)
{
    p[0] = static_cast<uint8_t>(v);
    p[1] = static_cast<uint8_t>(v >> 8);
    p[2] = static_cast<uint8_t>(v >> 16);
    p[3] = static_cast<uint8_t>(v >> 24);
}

uint32_t get32(const uint8_t * p)
{
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8)
         | (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}
} // namespace

bool load(Can::FilterSet & filters)
{
    filters = defaults;
    uint8_t raw[maxSize];
    eeprom.readBytes(address, raw, headerSize);
    const uint32_t m = get32(&raw[0]);
    const uint16_t version = static_cast<uint16_t>(raw[4] | (raw[5] << 8));
    const uint16_t size = static_cast<uint16_t>(raw[6] | (raw[7] << 8));
    if(m != magic || version < 1 || size < entriesOffset || size > areaSize)
    {
        return false;
    }
    // A newer layout may be longer: only the known part is used.
    const uint16_t known = size < maxSize ? size : maxSize;
    eeprom.readBytes(address + headerSize, &raw[headerSize], static_cast<uint16_t>(known - headerSize));
    if(size > maxSize)
    {
        // CRC over the whole block: read the rest in pieces
        uint32_t crc = Crc32::update(Crc32::initial, &raw[headerSize], known - headerSize);
        uint8_t rest[32];
        for(uint16_t off = known; off < size; off = static_cast<uint16_t>(off + sizeof(rest)))
        {
            const uint16_t left = static_cast<uint16_t>(size - off);
            const uint16_t n = left < sizeof(rest) ? left : static_cast<uint16_t>(sizeof(rest));
            eeprom.readBytes(static_cast<uint16_t>(address + off), rest, n);
            crc = Crc32::update(crc, rest, n);
        }
        if(Crc32::finish(crc) != get32(&raw[8]))
        {
            return false;
        }
    }
    else if(Crc32::compute(&raw[headerSize], size - headerSize) != get32(&raw[8]))
    {
        return false;
    }

    Can::FilterSet f = defaults;
    const uint8_t rules = raw[payloadOffset];
    f.rejectStd = (rules & ruleRejectStd) != 0;
    f.rejectExt = (rules & ruleRejectExt) != 0;
    f.rejectRemote = (rules & ruleRejectRemote) != 0;
    f.count = raw[payloadOffset + 1];
    if(f.count > Can::maxFilters || entriesOffset + f.count * entrySize > known)
    {
        return false;
    }
    for(uint8_t i = 0; i < f.count; i++)
    {
        const uint8_t * e = &raw[entriesOffset + i * entrySize];
        Can::Filter & x = f.filters[i];
        x.extended = (e[0] & flagExtended) != 0;
        x.reject = (e[0] & flagReject) != 0;
        x.type = static_cast<Can::Filter::Type>((e[0] >> typeShift) & 0x03u);
        x.id1 = get32(&e[1]);
        x.id2 = get32(&e[5]);
    }
    if(!Can::valid(f))
    {
        return false;
    }
    filters = f;
    return true;
}

bool save(const Can::FilterSet & filters)
{
    if(!Can::valid(filters))
    {
        return false;
    }
    uint8_t raw[maxSize];
    std::memset(raw, 0, sizeof(raw));
    const uint16_t size = static_cast<uint16_t>(entriesOffset + filters.count * entrySize);

    raw[payloadOffset] = static_cast<uint8_t>((filters.rejectStd ? ruleRejectStd : 0)
                                            | (filters.rejectExt ? ruleRejectExt : 0)
                                            | (filters.rejectRemote ? ruleRejectRemote : 0));
    raw[payloadOffset + 1] = filters.count;
    for(uint8_t i = 0; i < filters.count; i++)
    {
        const Can::Filter & x = filters.filters[i];
        uint8_t * e = &raw[entriesOffset + i * entrySize];
        e[0] = static_cast<uint8_t>((x.extended ? flagExtended : 0) | (x.reject ? flagReject : 0)
                                  | (static_cast<uint8_t>(x.type) << typeShift));
        put32(&e[1], x.id1);
        put32(&e[5], x.id2);
    }
    put32(&raw[0], magic);
    raw[4] = static_cast<uint8_t>(layoutVersion);
    raw[5] = static_cast<uint8_t>(layoutVersion >> 8);
    raw[6] = static_cast<uint8_t>(size);
    raw[7] = static_cast<uint8_t>(size >> 8);
    put32(&raw[8], Crc32::compute(&raw[headerSize], size - headerSize));

    // Payload first, header (with the CRC) last: a block cut by a power loss
    // fails the CRC check instead of mixing old and new filters.
    bool ok = true;
    for(uint16_t off = headerSize; off < size; off = static_cast<uint16_t>(off + chunk))
    {
        const uint16_t n = static_cast<uint16_t>(size - off < chunk ? size - off : chunk);
        ok = eeprom.updateBytes(static_cast<uint16_t>(address + off), &raw[off], n) && ok;
        Watchdog::feed();
    }
    ok = eeprom.updateBytes(address, raw, headerSize) && ok;
    Watchdog::feed();
    return ok;
}

} // namespace CanFilterStore

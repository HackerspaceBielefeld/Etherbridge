/**
* @file     ConfigStore.cpp
* @brief    Persistent device configuration, see ConfigStore.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/

#include "ConfigStore.hpp"

#include <cstddef>
#include <cstring>
#include <type_traits>
#include "Board.hpp"

namespace ConfigStore
{

namespace
{
constexpr uint32_t magic = 0x46434245;      // "EBCF" (little endian in the EEPROM)
constexpr uint16_t address = 0;             // the self test scratch area is at the end

struct Block
{
    uint32_t magic;
    uint16_t version;
    uint16_t size;
    config_t config;
    uint8_t mac[6];
    uint32_t crc;                           // CRC-32 over all bytes before it
};

static_assert(std::is_trivially_copyable_v<Block>, "the block is stored as raw bytes");
static_assert(sizeof(Block) <= Eeprom93LC86::SIZE - 4, "block overlaps the self test scratch area");

/// CRC-32 (IEEE 802.3, reflected, polynomial 0xEDB88320).
uint32_t crc32(const uint8_t * data, size_t len)
{
    uint32_t crc = 0xFFFFFFFFu;
    for(size_t i = 0; i < len; i++)
    {
        crc ^= data[i];
        for(uint8_t bit = 0; bit < 8; bit++)
        {
            crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
        }
    }
    return ~crc;
}

uint32_t crcOf(const Block & b)
{
    return crc32(reinterpret_cast<const uint8_t *>(&b), offsetof(Block, crc));
}
} // namespace

bool load(config_t & config, uint8_t mac[6])
{
    Block b;
    eeprom.readBytes(address, reinterpret_cast<uint8_t *>(&b), sizeof(b));
    if(b.magic != magic || b.version != layoutVersion || b.size != sizeof(Block) || b.crc != crcOf(b))
    {
        return false;
    }
    config = b.config;
    std::memcpy(mac, b.mac, sizeof(b.mac));
    return true;
}

bool save(const config_t & config, const uint8_t mac[6])
{
    Block b;
    std::memset(&b, 0, sizeof(b));          // padding bytes are part of the CRC
    b.magic = magic;
    b.version = layoutVersion;
    b.size = sizeof(Block);
    b.config = config;
    std::memcpy(b.mac, mac, sizeof(b.mac));
    b.crc = crcOf(b);
    return eeprom.updateBytes(address, reinterpret_cast<const uint8_t *>(&b), sizeof(b));
}

} // namespace ConfigStore

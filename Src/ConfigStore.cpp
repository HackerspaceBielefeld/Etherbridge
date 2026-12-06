/**
* @file     ConfigStore.cpp
* @brief    Persistent device configuration, see ConfigStore.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.3 - Layout version 4 (CAN), sizes of older config_t layouts.
*           1.2 - Layout version 3 (header with size, forward compatible),
*                 versions 1 and 2 are migrated.
*           1.1 - Layout version 2 (RS485 line settings), version 1 is migrated.
*           1.0 - Initial version.
*/

#include "ConfigStore.hpp"

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "Board.hpp"
#include "crc.hpp"

namespace ConfigStore
{

namespace
{
constexpr uint32_t magic = 0x46434245;      // "EBCF" (little endian in the EEPROM)
constexpr uint16_t address = 0;

// ---- layout version 3 (current) ------------------------------------------------

struct Header
{
    uint32_t magic;
    uint16_t version;                       // layout version of the firmware that wrote the block
    uint16_t size;                          // bytes of the whole block, header included
    uint32_t crc;                           // CRC-32 over the bytes after the header
};

struct Block
{
    Header header;
    uint8_t mac[6];
    uint8_t reserved[2];
    config_t config;                        // must stay the last member: grows at its end
};

static_assert(std::is_trivially_copyable_v<Block>, "the block is stored as raw bytes");
static_assert(sizeof(Block) <= areaSize, "configuration block exceeds its EEPROM area");
static_assert(offsetof(Block, mac) == 12 && offsetof(Block, config) == 20, "layout version 3 must not change");

// ---- layout versions 1 and 2 (only read to migrate, must stay as stored) --------

/// config_t of layout version 1 (before the RS485 line settings).
struct ConfigV1
{
    uint8_t ip[4];
    uint8_t subnet[4];
    uint8_t gateway[4];
    uint8_t dns[4];
    bool enableDhcp;
    uint16_t tcpPort;
    uint16_t udpPort;
    uint16_t webPort;
    bool enableRtuOverTcp;
    uint16_t tcpTimeout;
    uint8_t frameDelay;
    uint16_t serialTimeout;
    uint8_t serialAttempts;
};

/// config_t of layout version 2 = the beginning of the current config_t.
struct ConfigV2
{
    ConfigV1 v1;
    uint32_t baudrate;
    RS485Line::Parity parity;
    RS485Line::StopBits stopBits;
};

template<typename Config>
struct OldBlock
{
    uint32_t magic;
    uint16_t version;
    uint16_t size;
    Config config;
    uint8_t mac[6];
    uint32_t crc;                           // CRC-32 over all bytes before it
};

using BlockV1 = OldBlock<ConfigV1>;
using BlockV2 = OldBlock<ConfigV2>;
static_assert(sizeof(ConfigV1) == 34 && sizeof(BlockV1) == 52, "layout version 1 must not change");
static_assert(sizeof(ConfigV2) == 44 && sizeof(BlockV2) == 64, "layout version 2 must not change");
static_assert(offsetof(config_t, baudrate) == offsetof(ConfigV2, baudrate)
           && offsetof(config_t, stopBits) == offsetof(ConfigV2, stopBits),
              "config_t must begin with the fields of layout version 2");

/**
 * Bytes of config_t that hold fields in the given layout version (3 and
 * later). Copying more of an older block would take its padding bytes for
 * fields added later. Newer versions than this firmware: all of config_t.
 */
size_t configBytes(uint16_t version)
{
    switch(version)
    {
        case 3:  return offsetof(ConfigV2, stopBits) + sizeof(ConfigV2::stopBits);
        default: return sizeof(config_t);
    }
}
static_assert(offsetof(config_t, canEnable) == offsetof(ConfigV2, stopBits) + sizeof(ConfigV2::stopBits),
              "the fields of layout version 4 must follow those of version 3");

template<typename B>
bool readOldBlock(B & b, uint16_t version)
{
    eeprom.readBytes(address, reinterpret_cast<uint8_t *>(&b), sizeof(b));
    return b.magic == magic && b.version == version && b.size == sizeof(B)
        && b.crc == Crc32::compute(reinterpret_cast<const uint8_t *>(&b), offsetof(B, crc));
}

/// Layout version 1 -> current: network and Modbus TCP/UDP settings are taken
/// over. The RTU settings were not editable in version 1 (always the old
/// defaults), they get the current defaults.
void migrate(const ConfigV1 & old, config_t & config)
{
    config = DEFAULT_CONFIG;
    std::memcpy(config.ip, old.ip, 4);
    std::memcpy(config.subnet, old.subnet, 4);
    std::memcpy(config.gateway, old.gateway, 4);
    std::memcpy(config.dns, old.dns, 4);
    config.enableDhcp = old.enableDhcp;
    config.tcpPort = old.tcpPort;
    config.udpPort = old.udpPort;
    config.webPort = old.webPort;
    config.enableRtuOverTcp = old.enableRtuOverTcp;
    config.tcpTimeout = old.tcpTimeout;
}

/// Reads a block of layout version 3 or later. version: the layout version
/// it was written with.
bool readBlock(config_t & config, uint8_t mac[6], uint16_t & version)
{
    union
    {
        Block block;
        uint8_t raw[areaSize];
    } u;

    eeprom.readBytes(address, u.raw, sizeof(Header));
    const Header h = u.block.header;
    if(h.magic != magic || h.version < 3 || h.size < offsetof(Block, config) || h.size > areaSize)
    {
        return false;
    }
    eeprom.readBytes(address + sizeof(Header), &u.raw[sizeof(Header)], static_cast<uint16_t>(h.size - sizeof(Header)));
    if(h.crc != Crc32::compute(&u.raw[sizeof(Header)], h.size - sizeof(Header)))
    {
        return false;
    }

    // Fields behind the stored part keep their defaults; of a newer block
    // only the known part is taken.
    config = DEFAULT_CONFIG;
    const size_t stored = std::min<size_t>(h.size - offsetof(Block, config), configBytes(h.version));
    std::memcpy(&config, &u.raw[offsetof(Block, config)], stored);
    std::memcpy(mac, u.block.mac, sizeof(u.block.mac));
    version = h.version;
    return true;
}
} // namespace

bool load(config_t & config, uint8_t mac[6])
{
    uint16_t version = 0;
    if(readBlock(config, mac, version))
    {
        if(version < layoutVersion)
        {
            save(config, mac);              // once; the added fields have their defaults
        }
        return true;                        // a newer block stays untouched
    }

    BlockV2 v2;
    if(readOldBlock(v2, 2))
    {
        config = DEFAULT_CONFIG;
        std::memcpy(&config, &v2.config, configBytes(3));    // layout 2 = layout 3 fields, without padding
        std::memcpy(mac, v2.mac, sizeof(v2.mac));
        save(config, mac);
        return true;
    }

    BlockV1 v1;
    if(readOldBlock(v1, 1))
    {
        migrate(v1.config, config);
        std::memcpy(mac, v1.mac, sizeof(v1.mac));
        save(config, mac);
        return true;
    }
    return false;
}

bool save(const config_t & config, const uint8_t mac[6])
{
    Block b;
    std::memset(&b, 0, sizeof(b));          // padding bytes are part of the CRC
    b.header.magic = magic;
    b.header.version = layoutVersion;
    b.header.size = sizeof(Block);
    std::memcpy(b.mac, mac, sizeof(b.mac));
    b.config = config;
    const uint8_t * raw = reinterpret_cast<const uint8_t *>(&b);
    b.header.crc = Crc32::compute(raw + sizeof(Header), sizeof(Block) - sizeof(Header));
    return eeprom.updateBytes(address, raw, sizeof(b));
}

} // namespace ConfigStore

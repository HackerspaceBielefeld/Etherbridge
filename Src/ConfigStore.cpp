/**
* @file     ConfigStore.cpp
* @brief    Persistent device configuration, see ConfigStore.hpp.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.1 - Layout version 2 (RS485 line settings), version 1 is migrated.
*           1.0 - Initial version.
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

/// config_t of layout version 1 (before the RS485 line settings). Must stay
/// exactly as it was stored, only used to migrate.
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

template<typename Config>
struct BlockOf
{
    uint32_t magic;
    uint16_t version;
    uint16_t size;
    Config config;
    uint8_t mac[6];
    uint32_t crc;                           // CRC-32 over all bytes before it
};

using Block = BlockOf<config_t>;
using BlockV1 = BlockOf<ConfigV1>;
static_assert(sizeof(ConfigV1) == 34 && sizeof(BlockV1) == 52, "layout version 1 must not change");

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

template<typename B>
uint32_t crcOf(const B & b)
{
    return crc32(reinterpret_cast<const uint8_t *>(&b), offsetof(B, crc));
}

/// Reads a block of the given layout and checks magic, version, size and CRC.
template<typename B>
bool readBlock(B & b, uint16_t version)
{
    eeprom.readBytes(address, reinterpret_cast<uint8_t *>(&b), sizeof(b));
    return b.magic == magic && b.version == version && b.size == sizeof(B) && b.crc == crcOf(b);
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
} // namespace

bool load(config_t & config, uint8_t mac[6])
{
    Block b;
    if(readBlock(b, layoutVersion))
    {
        config = b.config;
        std::memcpy(mac, b.mac, sizeof(b.mac));
        return true;
    }

    BlockV1 v1;
    if(readBlock(v1, 1))
    {
        migrate(v1.config, config);
        std::memcpy(mac, v1.mac, sizeof(v1.mac));
        save(config, mac);                  // once; from now on the current layout is read
        return true;
    }
    return false;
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

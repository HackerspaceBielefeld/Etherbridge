/**
* @file     ConfigStore.hpp
* @brief    Persistent device configuration in the 93LC86 EEPROM.
*
*           One block at address 0 (layout version 3):
*               header:  magic, layout version, size of the block, CRC-32 of
*                        the rest
*               payload: MAC address, config_t
*           A block with a wrong magic, size or CRC is ignored (load() returns
*           false), the caller then uses the defaults. Saving writes only the
*           bytes that changed.
*
*           Compatibility between firmware versions (needed for the rollback
*           after a firmware update, see Ota.hpp):
*           - config_t is stored as it is in memory. New fields are only
*             appended at the end, existing ones never move or change their
*             meaning. Every layout change increments layoutVersion.
*           - An older firmware reads the part of a newer block it knows and
*             keeps the stored block as it is (until the user saves).
*           - A newer firmware fills the fields an older block lacks with the
*             defaults and writes the block back once.
*           Blocks of the layout versions 1 and 2 (MAC behind config_t) are
*           migrated.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.2 - Layout version 4: CAN gateway settings.
*           1.1 - Layout version 3: header with size, forward compatible.
*           1.0 - Initial version.
*/
#ifndef CONFIGSTORE_HPP_
#define CONFIGSTORE_HPP_

#include <cstdint>
#include "main.h"

namespace ConfigStore
{

constexpr uint16_t layoutVersion = 4;

/// EEPROM bytes 0 .. areaSize-1 belong to the configuration block (it may
/// grow up to this size in later versions).
constexpr uint16_t areaSize = 256;

/// Reads and checks the block. An older block is converted and written back
/// once. false if there is no valid block.
bool load(config_t & config, uint8_t mac[6]);

/// Writes the block. BLOCKING: up to 5 ms per changed byte. false if the
/// EEPROM does not read back what was written.
bool save(const config_t & config, const uint8_t mac[6]);

} // namespace ConfigStore

#endif /* CONFIGSTORE_HPP_ */

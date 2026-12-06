/**
* @file     ConfigStore.hpp
* @brief    Persistent device configuration in the 93LC86 EEPROM.
*
*           One block at address 0: magic, layout version, size, config_t,
*           MAC address, CRC-32. A block with a wrong magic, version, size
*           or CRC is ignored (load() returns false), the caller then uses
*           the defaults. Saving writes only the bytes that changed.
*
*           Layout changes must increment layoutVersion; config_t is stored
*           as it is in memory. A block of the previous layout is migrated
*           by load() (version 1: without the RS485 line settings).
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef CONFIGSTORE_HPP_
#define CONFIGSTORE_HPP_

#include <cstdint>
#include "main.h"

namespace ConfigStore
{

constexpr uint16_t layoutVersion = 2;

/// Reads and checks the block. A valid block of layout version 1 is converted
/// and written back once. false if there is no valid block.
bool load(config_t & config, uint8_t mac[6]);

/// Writes the block. BLOCKING: up to 5 ms per changed byte. false if the
/// EEPROM does not read back what was written.
bool save(const config_t & config, const uint8_t mac[6]);

} // namespace ConfigStore

#endif /* CONFIGSTORE_HPP_ */

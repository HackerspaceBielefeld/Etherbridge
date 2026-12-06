/**
* @file     CanFilterStore.hpp
* @brief    CAN acceptance filters (Can::FilterSet) in the 93LC86 EEPROM.
*
*           Own block behind the configuration and the OTA state, so the
*           filter list can be changed without a restart:
*               header:  magic, layout version, size of the block, CRC-32 of
*                        the rest
*               payload: global rules (1 byte), number of filters (1 byte),
*                        filters with 9 bytes each (flags, ID 1, ID 2)
*           Only the bytes of the used filters are written. Same compatibility
*           rules as ConfigStore.hpp: the layout only grows.
*
* @author   Fki
* @date     07.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef CANFILTERSTORE_HPP_
#define CANFILTERSTORE_HPP_

#include <cstdint>
#include "Can.hpp"

namespace CanFilterStore
{

constexpr uint16_t address = 512;           // EEPROM area 512..1023
constexpr uint16_t areaSize = 512;

/// Default: no filters, everything accepted.
constexpr Can::FilterSet defaults = {false, false, false, 0, {}};

/// Reads the block. false (filters = defaults) if there is none or it is
/// invalid.
bool load(Can::FilterSet & filters);

/// Writes the block. BLOCKING: up to 5 ms per changed byte (about 1.7 s for
/// a full list), feeds the watchdog meanwhile. false if the EEPROM does not
/// read back what was written.
bool save(const Can::FilterSet & filters);

} // namespace CanFilterStore

#endif /* CANFILTERSTORE_HPP_ */

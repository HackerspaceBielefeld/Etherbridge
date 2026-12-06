/*
 * crc.hpp
 *
 *  Created on: Jun 6, 2025
 *      Author: Fki
 *
 *  Modbus RTU CRC-16 (polynomial 0x8005 reflected, initial value 0xFFFF,
 *  Modbus over serial line 6.2.2) on the CRC calculation unit (RM0481 19).
 *  Main loop only: the unit holds one calculation at a time.
 *
 *  CRC-32 (IEEE 802.3) in software for the configuration block and firmware
 *  images, so it does not disturb the unit's Modbus setting.
 */

#ifndef CRC_HPP_
#define CRC_HPP_

#include <cstddef>
#include <cstdint>

/// Low / high byte of a 16 bit value.
constexpr uint8_t lowByte(uint32_t w) { return static_cast<uint8_t>(w & 0xFFu); }
constexpr uint8_t highByte(uint32_t w) { return static_cast<uint8_t>((w >> 8) & 0xFFu); }

namespace ModbusCrc
{

/// Configures the CRC unit for CRC-16/MODBUS. Its clock is enabled by the
/// board code (RCC_AHB1ENR.CRCEN).
void init();

/// CRC of len bytes. On the line the low byte comes first.
uint16_t compute(const uint8_t * data, size_t len);

/// true if len >= 4 (address, function code, CRC) and the CRC in the last
/// two bytes (low byte first) is correct.
bool check(const uint8_t * frame, size_t len);

/// Appends the CRC of the first len bytes at frame[len], frame[len + 1].
inline void append(uint8_t * frame, size_t len)
{
    const uint16_t crc = compute(frame, len);
    frame[len] = lowByte(crc);
    frame[len + 1] = highByte(crc);
}

} // namespace ModbusCrc

namespace Crc32
{

constexpr uint32_t initial = 0xFFFFFFFFu;

/// Continues a CRC-32 (reflected, polynomial 0xEDB88320) over len bytes.
/// Start with initial, finish with finish(); the same as zlib's crc32().
uint32_t update(uint32_t crc, const uint8_t * data, size_t len);

constexpr uint32_t finish(uint32_t crc) { return ~crc; }

inline uint32_t compute(const uint8_t * data, size_t len)
{
    return finish(update(initial, data, len));
}

} // namespace Crc32

#endif /* CRC_HPP_ */

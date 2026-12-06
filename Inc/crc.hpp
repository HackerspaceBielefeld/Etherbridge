/*
 * crc.hpp
 *
 *  Created on: Jun 6, 2025
 *      Author: Fki
 *
 *  Modbus RTU CRC-16 (polynomial 0x8005 reflected, initial value 0xFFFF,
 *  Modbus over serial line 6.2.2) on the CRC calculation unit (RM0481 19).
 *  Main loop only: the unit holds one calculation at a time.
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

#endif /* CRC_HPP_ */

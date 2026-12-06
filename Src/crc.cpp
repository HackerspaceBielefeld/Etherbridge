/*
 * crc.cpp
 *
 *  Created on: Jun 6, 2025
 *      Author: Fki
 *
 *  Modbus RTU CRC-16 on the CRC calculation unit, see crc.hpp.
 */

#include "crc.hpp"

#include "HwReg/stm32h533/crc.hpp"

namespace ModbusCrc
{

void init()
{
    using crc = hw::crc;

    // RM0481 19.4: 16 bit polynomial 0x8005, input reflected per byte, output
    // reflected = the right-shifting Modbus algorithm with polynomial 0xA001.
    hwreg::write(crc::POL::VALUE::val(0x8005));
    hwreg::write(crc::INIT::CRC_INIT::val(0xFFFF));
    hwreg::write(crc::CR::POLYSIZE::Bits16 | crc::CR::REV_IN::Byte | crc::CR::REV_OUT::Reversed);
}

uint16_t compute(const uint8_t * data, size_t len)
{
    using crc = hw::crc;

    hwreg::modify(crc::CR::RESET::Set);     // CRC_DR = CRC_INIT
    // Byte writes: CRC_DR accepts right-aligned bytes (RM0481 19.4.1), one
    // AHB cycle per byte.
    volatile uint8_t * const dr8 = reinterpret_cast<volatile uint8_t *>(crc::DR::address);
    for(size_t i = 0; i < len; i++)
    {
        *dr8 = data[i];
    }
    return static_cast<uint16_t>(crc::DR::VALUE::read());
}

bool check(const uint8_t * frame, size_t len)
{
    if(len < 4)     // address + function code + CRC
    {
        return false;
    }
    const uint16_t crc = compute(frame, len - 2);
    return frame[len - 2] == lowByte(crc) && frame[len - 1] == highByte(crc);
}

} // namespace ModbusCrc

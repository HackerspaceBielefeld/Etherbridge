/**
* @file     Hal.hpp
* @brief    Hardware access the network library needs. The application
*           implements it once (SPI device of the chip, RSTn, INTn, time) and
*           passes it to W5500 and Interface. The library itself depends on
*           nothing outside Libs/Net.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef NET_HAL_HPP_
#define NET_HAL_HPP_

#include <cstddef>
#include <cstdint>

namespace Net
{

class Hal
{
public:
    /// Asserts CS of the chip (and configures the SPI for it, if shared).
    virtual void spiBegin(void) const = 0;

    /// Deasserts CS.
    virtual void spiEnd(void) const = 0;

    /// Full-duplex transfer of len bytes inside spiBegin()/spiEnd().
    /// tx == nullptr: send 0xFF, rx == nullptr: discard the received bytes.
    virtual void spiTransfer(const uint8_t * tx, uint8_t * rx, size_t len) const = 0;

    /// Drives RSTn: true = reset active (low).
    virtual void setReset(bool active) const = 0;

    /// INTn: true while the chip signals an interrupt (pin low).
    virtual bool interruptActive(void) const = 0;

    /// Free-running millisecond counter (wraps).
    virtual uint32_t millis(void) const = 0;

protected:
    constexpr Hal() = default;
    ~Hal() = default;
};

} // namespace Net

#endif /* NET_HAL_HPP_ */

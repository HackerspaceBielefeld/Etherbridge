/*
 * FastIo.h
 *
 *  Created on: May 22, 2025
 *      Author: Fki
 */

#ifndef FASTIO_HPP_
#define FASTIO_HPP_

#include <cstdint>
#include "stm32h5xx.h"
#include "BoardPins.hpp"

/**
 * Fast access to a single GPIO pin.
 *
 * The constructor is constexpr: create FastIo objects as constexpr (or as
 * members of constinit objects). Then the pin is resolved at compile time,
 * BoardPins::pinConf is not needed at runtime, and for constexpr objects every
 * access is a single store with immediate address and mask.
 */
class FastIo
{
private:
    const uintptr_t port;   // GPIO port base address (an integer, so it is constexpr)
    const uint32_t mask;

    GPIO_TypeDef * gpio() const
    {
        return reinterpret_cast<GPIO_TypeDef *>(port);
    }

public:
    constexpr FastIo(BoardPins::Pin boardPin)
    : port(BoardPins::getPortBase(boardPin)),
      mask(1u << BoardPins::getPinPos(boardPin))
    {}

    // BSRR and BRR are write-only: a plain store sets/clears exactly this pin,
    // atomically and without a read-modify-write.
    void set() const
    {
        gpio()->BSRR = mask;
    }

    void clr() const
    {
        gpio()->BRR = mask;
    }

    bool get() const
    {
        return gpio()->IDR & mask;
    }
};



#endif /* FASTIO_HPP_ */

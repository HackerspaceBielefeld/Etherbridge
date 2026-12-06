/*
 * MicroTimer.hpp
 *
 *  Created on: Jun 4, 2025
 *      Author: Fki
 *
 *  Software timeouts in microseconds on the free-running 32-bit counter of
 *  MicroTimerConfig::tim (1 tick = 1 us, started by initMicroTimer() in
 *  Board.cpp). The counter wraps after 2^32 us (~71.6 min); differences are
 *  computed modulo 2^32, so a timeout may be up to that long.
 */

#ifndef MICROTIMER_HPP_
#define MICROTIMER_HPP_

#include <cstdint>
#include "BoardConfig.hpp"

/**
 * \tparam Tim  32-bit timer from HwReg/stm32h533/tim2_tim5.hpp (hw::tim2 or hw::tim5)
 *
 * No pointer and a constexpr constructor: objects can be defined constinit.
 */
template<typename Tim>
class MicroTimerOn
{
public:
    constexpr MicroTimerOn() = default;

    /// Current counter value in us. CNT is read raw: the SVD splits it into
    /// a 31 bit value and UIFCPY in bit 31, but with TIMx_CR1.UIFREMAP = 0
    /// (reset value, never changed) bit 31 is CNT[31] (RM0481 TIMx_CNT).
    static uint32_t micros(void)
    {
        return Tim::CNT::readRaw();
    }

    /// Starts a timeout of duration us from now.
    void sleep(uint32_t durationUs)
    {
        start = micros();
        duration = durationUs;
    }

    /// true once the timeout has elapsed (also before the first sleep()).
    bool isOver(void) const
    {
        return micros() - start >= duration;
    }

private:
    uint32_t start = 0;
    uint32_t duration = 0;
};

using MicroTimer = MicroTimerOn<MicroTimerConfig::tim>;

#endif /* MICROTIMER_HPP_ */

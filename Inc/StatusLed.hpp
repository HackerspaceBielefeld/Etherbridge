/**
* @file     StatusLed.hpp
* @brief    Status LED:
*           - on while no IP address is assigned (DHCP pending, no static
*             fallback yet)
*           - with an IP address: off, a pulse of at least pulseMs per RS485
*             frame (sent or received). Continuous traffic blinks with
*             pulseMs on / pulseMs off, so every pulse stays visible.
*
*           Main loop only: traffic() and poll() are not interrupt safe.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef STATUSLED_HPP_
#define STATUSLED_HPP_

#include <cstdint>
#include "BoardPins.hpp"
#include "FastIo.hpp"

/**
 * \tparam ledPin     GPIO of the LED (output, see BoardPins)
 * \tparam activeHigh true if the LED lights at output level high
 */
template<BoardPins::Pin ledPin, bool activeHigh = true>
class StatusLed
{
public:
    static constexpr uint32_t pulseMs = 100;    ///< minimum on and off time of a traffic pulse

    constexpr StatusLed() = default;

    /// Reports one RS485 frame. Frames during a running pulse are merged.
    void traffic(void)
    {
        pending = true;
    }

    /// Main loop: updates the LED.
    /// \param ipAssigned  the interface has an IP address (DHCP or static)
    /// \param nowMs       millisecond tick
    void poll(bool ipAssigned, uint32_t nowMs)
    {
        if(!ipAssigned)
        {
            set(true);
            state = State::Idle;
            pending = false;
            return;
        }

        switch(state)
        {
            case State::Idle:
                if(pending)
                {
                    pending = false;
                    set(true);
                    since = nowMs;
                    state = State::Pulse;
                }
                else
                {
                    set(false);
                }
                break;
            case State::Pulse:
                if(nowMs - since >= pulseMs)
                {
                    set(false);
                    since = nowMs;
                    state = State::Gap;
                }
                break;
            case State::Gap:
                if(nowMs - since >= pulseMs)
                {
                    state = State::Idle;    // the next poll starts a pending pulse
                }
                break;
        }
    }

private:
    enum class State : uint8_t
    {
        Idle,   ///< off, waiting for traffic
        Pulse,  ///< on for pulseMs
        Gap     ///< off for pulseMs
    };

    static void set(bool on)
    {
        static constexpr FastIo io(ledPin);     // resolved at compile time
        (on == activeHigh) ? io.set() : io.clr();
    }

    State state = State::Idle;
    bool pending = false;
    uint32_t since = 0;
};

using BoardStatusLed = StatusLed<BoardPins::Pin::LED>;
extern BoardStatusLed statusLed;    // defined in main.cpp

#endif /* STATUSLED_HPP_ */

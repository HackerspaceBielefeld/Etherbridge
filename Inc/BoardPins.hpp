/**
* Pin names and initialisation data for use with the custom Etherbridge-board.
*/

#ifndef BOARD_SETTINGS_H
#define BOARD_SETTINGS_H

#ifdef STM32H533CETx

#include <cstddef>
#include <cstdint>
#include "stm32h5xx.h"
#include "HwReg/stm32h533/gpio.hpp"

class BoardPins
{
public:

    //Index into pinConf: the order of pinConf must match, checked at compile time.
    enum class Pin : uint8_t
    {
        RS485_DE    = 0,
        RS485_TX    = 1,
        RS485_RX    = 2,

        W_RST_N    = 3,
        W_INT_N    = 4,
        W_CS_N     = 5,
        W_SCK      = 6,
        W_MISO     = 7,
        W_MOSI     = 8,
        W_CLK      = 9,

        EEP_CS      = 10,
        EEP_SCK     = 11,
        EEP_MISO    = 12,
        EEP_MOSI    = 13,
        EEP_ORG     = 14,
        EEP_PE      = 15,

        SER_TX      = 16,
        SER_RX      = 17,

        CAN_RX      = 18,
        CAN_TX      = 19,

        SWDIO       = 20,
        SWCLK       = 21,
        SWO         = 22,

        LED         = 23,

        IO_PA0      = 24,
        IO_PA15     = 25,
        IO_PB4      = 26,
        IO_PB5      = 27,
        IO_PB6      = 28,
        IO_PB7      = 29,
        IO_PB8      = 30,
        IO_PC13     = 31,
        IO_PC14     = 32,
        IO_PC15     = 33
    };

    enum class Port : uint8_t
    {
        PORTA = 0,
        PORTB = 1,
        PORTC = 2,
        PORTH = 3
    };

    enum class Mode : uint8_t
    {
        INPUT   = 0,
        OUTPUT  = 1,
        AF      = 2,
        ANALOG  = 3
    };

    /*
     * Base address of the GPIO port / position of a pin, for FastIo.
     * Meant for compile-time use only (constexpr/constinit objects): then
     * pinConf is read by the compiler only and does not occupy any flash.
     */
    static constexpr uintptr_t getPortBase(Pin pin)
    {
        uint8_t pinNr = static_cast<uint8_t>(pin);
        uint8_t portNr = static_cast<uint8_t>(pinConf[pinNr].port);
        return portBase[portNr];
    }

    static constexpr uint8_t getPinPos(Pin pin)
    {
        uint8_t pinNr = static_cast<uint8_t>(pin);
        return pinConf[pinNr].pinPos;
    }

    /**
     * Configures all pins listed in pinConf. The register values are computed
     * from pinConf at compile time, each register is written with one store.
     *
     * Pins that are not listed keep their reset configuration (analog, except
     * the debug pins). OTYPER and PUPDR are not touched (reset: push-pull, pull
     * resistors only on the debug pins PA13/PA14/PA15/PB4).
     */
    void init()
    {
        initPort<Port::PORTA, hw::gpioa>();
        initPort<Port::PORTB, hw::gpiob>();
        initPort<Port::PORTC, hw::gpioc>();
        initPort<Port::PORTH, hw::gpioh>();
    }


private:

    enum class Speed: uint8_t
    {
        LS  = 0,
        MS  = 1,
        HS  = 2,
        VHS = 3
    };

    struct PinCfg
    {
        Pin     pin;            //Must equal the index in pinConf
        Port    port    : 2;    //Index in port array
        uint8_t pinPos  : 4;    //Pin pos in port register
        Mode    mode    : 2;    //Pin mode
        Speed   speed   : 2;    //Pin driver strength
        uint8_t af      : 4;    //Pin alternate function
        uint8_t oState  : 1;    //Pin initial output state
        //uint8_t pullUp  : 1;    //Pullup enable
    };

    constexpr static PinCfg pinConf[] =
    {
        {Pin::RS485_DE, Port::PORTA,  1, Mode::AF,     Speed::LS,  7, 0},
        {Pin::RS485_TX, Port::PORTA,  2, Mode::AF,     Speed::LS,  7, 0},
        {Pin::RS485_RX, Port::PORTA,  3, Mode::AF,     Speed::LS,  7, 0},

        {Pin::W_RST_N,  Port::PORTA,  4, Mode::OUTPUT, Speed::LS,  0, 0},   //initial hold in reset
        {Pin::W_INT_N,  Port::PORTB, 12, Mode::INPUT,  Speed::LS,  0, 0},
        {Pin::W_CS_N,   Port::PORTB, 10, Mode::OUTPUT, Speed::VHS, 0, 1},   //initial deselected
        {Pin::W_SCK,    Port::PORTA,  5, Mode::AF,     Speed::VHS, 5, 0},
        {Pin::W_MISO,   Port::PORTA,  6, Mode::AF,     Speed::VHS, 5, 0},
        {Pin::W_MOSI,   Port::PORTA,  7, Mode::AF,     Speed::VHS, 5, 0},
        {Pin::W_CLK,    Port::PORTA,  8, Mode::AF,     Speed::VHS, 0, 0},   //MCO1

        {Pin::EEP_CS,   Port::PORTB, 15, Mode::OUTPUT, Speed::LS,  0, 0},
        {Pin::EEP_SCK,  Port::PORTB,  1, Mode::AF,     Speed::LS,  4, 0},
        {Pin::EEP_MISO, Port::PORTB,  0, Mode::AF,     Speed::LS,  5, 0},
        {Pin::EEP_MOSI, Port::PORTB,  2, Mode::AF,     Speed::LS,  7, 0},
        {Pin::EEP_ORG,  Port::PORTB, 13, Mode::OUTPUT, Speed::LS,  0, 0},
        {Pin::EEP_PE,   Port::PORTB, 14, Mode::OUTPUT, Speed::LS,  0, 0},

        {Pin::SER_TX,   Port::PORTA,  9, Mode::AF,     Speed::LS,  7, 0},
        {Pin::SER_RX,   Port::PORTA, 10, Mode::AF,     Speed::LS,  7, 0},

        {Pin::CAN_RX,   Port::PORTA, 11, Mode::AF,     Speed::LS,  9, 0},
        {Pin::CAN_TX,   Port::PORTA, 12, Mode::AF,     Speed::LS,  9, 0},

        {Pin::SWDIO,    Port::PORTA, 13, Mode::AF,     Speed::HS,  0, 0},
        {Pin::SWCLK,    Port::PORTA, 14, Mode::AF,     Speed::HS,  0, 0},
        {Pin::SWO,      Port::PORTB,  3, Mode::AF,     Speed::HS,  0, 0},

        {Pin::LED,      Port::PORTH,  1, Mode::OUTPUT, Speed::LS,  0, 0},

        {Pin::IO_PA0,   Port::PORTA,  0, Mode::ANALOG, Speed::LS,  0, 0},
        {Pin::IO_PA15,  Port::PORTA, 15, Mode::ANALOG, Speed::LS,  0, 0},
        {Pin::IO_PB4,   Port::PORTB,  4, Mode::ANALOG, Speed::LS,  0, 0},
        {Pin::IO_PB5,   Port::PORTB,  5, Mode::ANALOG, Speed::LS,  0, 0},
        {Pin::IO_PB6,   Port::PORTB,  6, Mode::ANALOG, Speed::LS,  0, 0},
        {Pin::IO_PB7,   Port::PORTB,  7, Mode::ANALOG, Speed::LS,  0, 0},
        {Pin::IO_PB8,   Port::PORTB,  8, Mode::ANALOG, Speed::LS,  0, 0},
        {Pin::IO_PC13,  Port::PORTC, 13, Mode::ANALOG, Speed::LS,  0, 0},
        {Pin::IO_PC14,  Port::PORTC, 14, Mode::ANALOG, Speed::LS,  0, 0},
        {Pin::IO_PC15,  Port::PORTC, 15, Mode::ANALOG, Speed::LS,  0, 0},
    };

    //Base address per Port (index = Port)
    constexpr static uintptr_t portBase[] =
    {
        GPIOA_BASE,
        GPIOB_BASE,
        GPIOC_BASE,
        GPIOH_BASE
    };

    //The HwReg enums are shared by all GPIO ports
    using GpioMode  = hw::gpioa::MODER::MODE::E;
    using GpioSpeed = hw::gpioa::OSPEEDR::OSPEED::E;

    static constexpr GpioMode toHw(Mode m)
    {
        constexpr GpioMode map[] = { GpioMode::Input, GpioMode::Output, GpioMode::Alternate, GpioMode::Analog };
        return map[static_cast<uint8_t>(m)];
    }

    static constexpr GpioSpeed toHw(Speed s)
    {
        constexpr GpioSpeed map[] = { GpioSpeed::Low, GpioSpeed::Medium, GpioSpeed::High, GpioSpeed::VeryHigh };
        return map[static_cast<uint8_t>(s)];
    }

    //Consistency checks of pinConf (used in initPort). Defined before their use:
    //GCC compiles member function bodies in order of appearance.
    static constexpr bool pinOrderMatchesEnum()
    {
        for (size_t i = 0; i < sizeof(pinConf) / sizeof(pinConf[0]); i++)
        {
            if (static_cast<size_t>(pinConf[i].pin) != i)
            {
                return false;
            }
        }
        return true;
    }

    static constexpr bool pinsAreUnique()
    {
        for (const PinCfg & a : pinConf)
        {
            int count = 0;
            for (const PinCfg & b : pinConf)
            {
                count += (a.port == b.port && a.pinPos == b.pinPos) ? 1 : 0;
            }
            if (count != 1)
            {
                return false;
            }
        }
        return true;
    }

    static constexpr bool afOnlyInAfMode()
    {
        for (const PinCfg & p : pinConf)
        {
            if (p.mode != Mode::AF && p.af != 0)
            {
                return false;
            }
        }
        return true;
    }

    /**
     * Combines the register contributions of all pins of one port.
     * element(p) returns the field value of pin p in register Reg.
     */
    template<typename Reg, typename F>
    static constexpr hwreg::DynVal<Reg> collect(Port port, F element)
    {
        hwreg::DynVal<Reg> value;
        for (const PinCfg & p : pinConf)
        {
            if (p.port == port)
            {
                value = value | element(p);
            }
        }
        return value;
    }

    template<Port P, typename Gpio>
    static void initPort()
    {
        static_assert(pinOrderMatchesEnum(), "pinConf: entry i must describe Pin i");
        static_assert(pinsAreUnique(), "pinConf: the same port pin is configured twice");
        static_assert(afOnlyInAfMode(), "pinConf: alternate function set for a pin that is not in AF mode");
        static_assert(Gpio::MODER::address == portBase[static_cast<uint8_t>(P)], "Port and HwReg GPIO instance do not match");

        using OSPEEDR = typename Gpio::OSPEEDR;
        using AFRL = typename Gpio::AFRL;
        using AFRH = typename Gpio::AFRH;
        using ODR = typename Gpio::ODR;
        using MODER = typename Gpio::MODER;

        //static constexpr: computed at compile time, written with one store each
        //(plain local constexpr objects are copied to the stack at -Og)
        static constexpr auto ospeedr = collect<OSPEEDR>(P, [](const PinCfg & p)
            { return OSPEEDR::OSPEED::val(p.pinPos, toHw(p.speed)); });
        static constexpr auto afrl = collect<AFRL>(P, [](const PinCfg & p)
            { return p.pinPos < 8 ? AFRL::AFSEL::val(p.pinPos, p.af) : hwreg::DynVal<AFRL>(); });
        static constexpr auto afrh = collect<AFRH>(P, [](const PinCfg & p)
            { return p.pinPos >= 8 ? AFRH::AFSEL::val(p.pinPos, p.af) : hwreg::DynVal<AFRH>(); });
        static constexpr auto odr = collect<ODR>(P, [](const PinCfg & p)
            { return ODR::OD::val(p.pinPos, p.oState != 0); });
        static constexpr auto moder = collect<MODER>(P, [](const PinCfg & p)
            { return MODER::MODE::val(p.pinPos, toHw(p.mode)); });

        //To prevent glitches, MODER is written last.
        hwreg::write(ospeedr);
        hwreg::write(afrl);
        hwreg::write(afrh);
        hwreg::write(odr);
        hwreg::write(moder);
    }
};

extern BoardPins boardPins;

#endif //STM32H533RETx
#endif //BOARD_SETTINGS_H

/*
 * Board.cpp
 *
 *  Created on: May 15, 2025
 *      Author: Fki
 */
#include "stm32h5xx.h"

#include "Board.hpp"
#include "SystemClocks.hpp"
#include "BoardPins.hpp"
#include "BoardConfig.hpp"
#include "MsTick.hpp"
#include "Nvic.hpp"
#include "FastIo.hpp"
#include "Eeprom93LC86.hpp"
#include "Mpu.hpp"
#include "Watchdog.hpp"
#include "Can.hpp"

uint32_t SYS_uid[3];

static void updateUid(void)
{
    SYS_uid[0] = *(volatile const uint32_t*) (UID_BASE);
    SYS_uid[1] = *(volatile const uint32_t*) (UID_BASE + 4);
    SYS_uid[2] = *(volatile const uint32_t*) (UID_BASE + 8);
}

static void enableAhbClocks(void)
{
    using rcc = hw::rcc;

    //Enable GPIO A, B, C, H clocks and reset them.
    hwreg::modify(rcc::AHB2ENR::GPIOAEN::Set | rcc::AHB2ENR::GPIOBEN::Set | rcc::AHB2ENR::GPIOCEN::Set | rcc::AHB2ENR::GPIOHEN::Set);
    hwreg::modify(rcc::AHB2RSTR::GPIOARST::Set | rcc::AHB2RSTR::GPIOBRST::Set | rcc::AHB2RSTR::GPIOCRST::Set | rcc::AHB2RSTR::GPIOHRST::Set);
    hwreg::modify(rcc::AHB2RSTR::GPIOARST::Clr | rcc::AHB2RSTR::GPIOBRST::Clr | rcc::AHB2RSTR::GPIOCRST::Clr | rcc::AHB2RSTR::GPIOHRST::Clr);

    //Enable CRC + GPDMA1 clocks and reset them.
    hwreg::modify(rcc::AHB1ENR::CRCEN::Set | rcc::AHB1ENR::GPDMA1EN::Set);
    hwreg::modify(rcc::AHB1RSTR::CRCRST::Set | rcc::AHB1RSTR::GPDMA1RST::Set);
    hwreg::modify(rcc::AHB1RSTR::CRCRST::Clr | rcc::AHB1RSTR::GPDMA1RST::Clr);
}

static void enableApb1Clocks(void)
{
    using rcc = hw::rcc;

    //Enable USART2 + SPI3 clocks and reset them
    hwreg::modify(rcc::APB1LENR::SPI3EN::Set | rcc::APB1LENR::USART2EN::Set);
    hwreg::modify(rcc::APB1LRSTR::SPI3RST::Set | rcc::APB1LRSTR::USART2RST::Set);
    hwreg::modify(rcc::APB1LRSTR::SPI3RST::Clr | rcc::APB1LRSTR::USART2RST::Clr);

    //Enable FDCAN1+2, kernel clock HSE (25 MHz, see Can.hpp)
    hwreg::modify(rcc::CCIPR5::FDCANSEL::HSE);
    hwreg::modify(rcc::APB1HENR::FDCANEN::Set);
    hwreg::modify(rcc::APB1HRSTR::FDCANRST::Set);
    hwreg::modify(rcc::APB1HRSTR::FDCANRST::Clr);
}

static void enableApb2Clocks(void)
{
    using rcc = hw::rcc;

    //Enable USART1 + SPI1 clocks and reset them.
    hwreg::modify(rcc::APB2ENR::SPI1EN::Set | rcc::APB2ENR::USART1EN::Set);
    hwreg::modify(rcc::APB2RSTR::SPI1RST::Set | rcc::APB2RSTR::USART1RST::Set);
    hwreg::modify(rcc::APB2RSTR::SPI1RST::Clr | rcc::APB2RSTR::USART1RST::Clr);
}

static void enableMCO1Clk(void)
{
    hwreg::modify(MCO1Config::config);
}

namespace
{
/**
 * RCC clock enable and reset bits of a timer instance. They live in RCC, not in
 * the timer's register description, so they cannot be generated per instance.
 * Only timers listed here can be used; any other one fails to compile
 * (incomplete type).
 */
template<typename Tim>
struct TimRcc;

template<>
struct TimRcc<hw::tim2>
{
    static constexpr auto clockOn  = hw::rcc::APB1LENR::TIM2EN::Set;
    static constexpr auto resetOn  = hw::rcc::APB1LRSTR::TIM2RST::Set;
    static constexpr auto resetOff = hw::rcc::APB1LRSTR::TIM2RST::Clr;
};

template<>
struct TimRcc<hw::tim5>
{
    static constexpr auto clockOn  = hw::rcc::APB1LENR::TIM5EN::Set;
    static constexpr auto resetOn  = hw::rcc::APB1LRSTR::TIM5RST::Set;
    static constexpr auto resetOff = hw::rcc::APB1LRSTR::TIM5RST::Clr;
};

/**
 * Starts a 32-bit timer (TIM2 or TIM5) as free-running 1 us counter for
 * MicroTimer, see MicroTimerConfig.
 */
template<typename Tim>
void initMicroTimer(void)
{
    // Enable and reset the timer
    hwreg::modify(TimRcc<Tim>::clockOn);
    hwreg::modify(TimRcc<Tim>::resetOn);
    hwreg::modify(TimRcc<Tim>::resetOff);

    // PSC and ARR are preloaded: new values only take effect at the next
    // update event. Without the UG below the counter ran at the full kernel
    // clock until the first overflow (2^32 / 250 MHz = ~17 s after boot).
    hwreg::write(Tim::PSC::VALUE::val(MicroTimerConfig::prescaler));
    hwreg::write(Tim::ARR::VALUE::val(0xFFFFFFFFu));  // full 32-bit range
    hwreg::write(Tim::EGR::UG::Set);                   // load PSC/ARR now, CNT = 0
    hwreg::write(Tim::SR::UIF::Clr);                   // UG sets UIF (no IRQ used)

    hwreg::write(Tim::CR1::CEN::Set);                  // upcounting, start
}
} // namespace

void BRD_init(void)
{
    // First: everything after it is covered (clock start-up included).
    Watchdog::start();

    SysClk_setup250MHz();
    enableMCO1Clk();
    enableAhbClocks();
    enableApb1Clocks();
    enableApb2Clocks();

    // The MPU makes the system values non-cacheable, so the UID can be read
    // with the ICACHE enabled.
    Mpu::init();
    McuICacheEnable();
    updateUid();

    MsTick::init();

    boardPins.init(); //Call after all other internal peripherials have been initialised.

    eeprom.init(); //After boardPins.init(): drives ORG/PE which are GPIO outputs.

    initMicroTimer<MicroTimerConfig::tim>();

    // The USART itself is configured by startSerial() once the configuration
    // is loaded; until then it has no interrupt enabled.
    Nvic::setPriority<USART2_IRQn, 0>();
    Nvic::enable<USART2_IRQn>();

    // CAN: below the RS485 end of frame; enabled by Can::start(). The Rx FIFO
    // holds 3 frames (about 330 us at 1 Mbit/s).
    Nvic::setPriority<FDCAN1_IT0_IRQn, 1>();
}



// constinit: pins and register values are resolved at compile time (no
// BoardPins table in flash, no start-up code). A non-constant initialiser
// would be a build error.
constinit Spi::Channel<WzIfConfig::bus> wzChannel(WzIfConfig::csPin, Spi::CsPolarity::ActiveLow, WzIfConfig::spiConfig);
constinit Spi::Channel<EepIfConfig::bus> eepIf(EepIfConfig::csPin, Spi::CsPolarity::ActiveHigh, EepIfConfig::spiConfig);

// Defined after eepIf so the reference is bound to a constructed channel.
constinit Eeprom93LC86 eeprom(eepIf, BoardPins::Pin::EEP_ORG, BoardPins::Pin::EEP_PE);

// constinit: the USART is part of the type, no start-up code.
constinit ModbusConfig::port modbus;

namespace
{
/// Hardware access of the network library: SPI1 channel of the W5500,
/// RSTn, INTn and the millisecond tick.
class WzHal final : public Net::Hal
{
public:
    constexpr WzHal() = default;

    void spiBegin(void) const override { wzChannel.begin(); }
    void spiEnd(void) const override { wzChannel.end(); }
    void spiTransfer(const uint8_t * tx, uint8_t * rx, size_t len) const override { wzChannel.transfer(tx, rx, len); }
    void setReset(bool active) const override { active ? wzRstPin.clr() : wzRstPin.set(); }
    bool interruptActive(void) const override { return !wzIntPin.get(); }
    uint32_t millis(void) const override { return MsTick::millis(); }
};

constinit const WzHal wzHal;
}

constinit const Net::W5500 wzChip(wzHal);
constinit Net::Interface net(wzHal, wzChip);

extern "C" void SysTick_Handler(void)
{
    MsTick::count = MsTick::count + 1;      // only writer: no read-modify-write race
}

extern "C" void USART2_IRQHandler(void)
{
    modbus.handler();
}

extern "C" void FDCAN1_IT0_IRQHandler(void)
{
    Can::handler();
}

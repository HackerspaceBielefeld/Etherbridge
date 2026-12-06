// Compile-time tests for HwReg. Run via:  py Tools/HwReg/test/run_tests.py
//
// Without defines the file must compile. Each NEG_* define enables one misuse
// that MUST fail to compile; run_tests.py checks the expected error text.

#include "HwReg/stm32h533/rcc.hpp"
#include "HwReg/stm32h533/tim2_tim5.hpp"
#include "HwReg/stm32h533/gpio.hpp"
#include "HwReg/stm32h533/usart.hpp"
#include "HwReg/stm32h533/spi.hpp"
#include "HwReg/stm32h533/gpdma.hpp"
#include "HwReg/stm32h533/flash.hpp"
#include "HwReg/stm32h533/pwr.hpp"
#include "HwReg/stm32h533/icache.hpp"
#include "HwReg/stm32h533/mpu.hpp"

#include <type_traits>

using rcc = hw::rcc;
using tim2 = hw::tim2;

// ---- geometry comes from the SVD ------------------------------------------
static_assert(rcc::PLL1DIVR::address == 0x44020C34u);
static_assert(rcc::PLL1DIVR::resetValue == 0x01010280u);
static_assert(rcc::PLL1DIVR::PLL1P::pos == 9 && rcc::PLL1DIVR::PLL1P::width == 7);
static_assert(rcc::PLL1CFGR::PLL1M::mask == 0x00003F00u);

// ---- encoding (bias) and combination --------------------------------------
constexpr auto divr = rcc::PLL1DIVR::PLL1N::val(100) | rcc::PLL1DIVR::PLL1P::val(2) | rcc::PLL1DIVR::PLL1Q::val(4);
static_assert(divr.v == ((99u << 0) | (1u << 9) | (3u << 16)));
static_assert(decltype(divr)::fieldMask == 0x007FFFFFu);

constexpr auto cfgr = rcc::PLL1CFGR::PLL1SRC::HSE | rcc::PLL1CFGR::PLL1RGE::MHz4_8 | rcc::PLL1CFGR::PLL1VCOSEL::Wide
                    | rcc::PLL1CFGR::PLL1M::val(5) | rcc::PLL1CFGR::PLL1PEN::Set;
static_assert(cfgr.v == (3u | (2u << 2) | (0u << 5) | (5u << 8) | (1u << 16)));

// ---- code generation check (inspected by run_tests.py in the assembly) ----
void hwreg_test_sequence()
{
    hwreg::write(divr);
    hwreg::write(cfgr);
    hwreg::modify(rcc::CR::HSEBYP::Set, rcc::CR::HSEEXT::Digital);
    hwreg::waitUntil(rcc::CR::HSERDY::Set);
}

// rc_w0 flags: write() must write 1 ("no effect") to all flags it does not
// touch, so clearing UIF stores exactly 0x00F01E5E. Checked in the assembly.
static_assert(tim2::SR::writeDefault == 0x00F01E5Fu);
void hwreg_test_clear_uif()
{
    hwreg::write(tim2::SR::UIF::Clr);
}

// Several instances share one template: same field types, own base address.
static_assert(hw::tim5::CR1::address == 0x40000C00u && hw::tim5::SR::writeDefault == tim2::SR::writeDefault);

// Field with the same name as its register is renamed to VALUE; PSC has bias -1.
static_assert(tim2::PSC::VALUE::val(250).v == 249u);

// ---- GPIO: indexed fields, per-instance reset values -------------------------
using gpioa = hw::gpioa;
using gpioc = hw::gpioc;
// SVD reset values are wrong (port I values), the overlay fixes them per port
static_assert(gpioa::MODER::resetValue == 0xABFFFFFFu && hw::gpiob::MODER::resetValue == 0xFFFFFEBFu);
static_assert(gpioc::MODER::resetValue == 0xFFFFFFFFu && gpioa::PUPDR::resetValue == 0x64000000u);
static_assert(gpioa::SECCFGR::resetValue == 0x0000FFFFu);
// enums are shared by all instances
static_assert(std::is_same_v<gpioa::MODER::MODE::E, hw::gpioh::MODER::MODE::E>);
// compile-time index
static_assert(gpioa::MODER::MODE::at<5>::Output.v == (1u << 10));
static_assert(decltype(gpioa::MODER::MODE::at<5>::Output)::fieldMask == (3u << 10));
// index from a loop, evaluated at compile time
constexpr hwreg::DynVal<gpioc::MODER> pc13pc14Output = []
{
    hwreg::DynVal<gpioc::MODER> v;
    const uint8_t pins[] = { 13, 14 };
    for (uint8_t pin : pins)
    {
        v = v | gpioc::MODER::MODE::val(pin, gpioc::MODER::MODE::E::Output);
    }
    return v;
}();
static_assert(pc13pc14Output.m == 0x3C000000u && pc13pc14Output.v == 0x14000000u);
// AFRH uses the real pin numbers 8..15
static_assert(gpioa::AFRH::AFSEL::val(9, 5).m == 0xF0u && gpioa::AFRH::AFSEL::val(9, 5).v == 0x50u);

// Unlisted pins keep their reset value: (0xFFFFFFFF & ~0x3C000000) | 0x14000000
// = 0xD7FFFFFF must be stored as a single constant. Checked in the assembly.
void hwreg_test_gpio()
{
    hwreg::write(pc13pc14Output);
}

bool hwreg_test_read()
{
    return rcc::CFGR1::SWS::read() == rcc::CFGR1::SWS::E::PLL1;
}

// ---- USART: six instances, alternative SVD register views skipped -----------
using usart2 = hw::usart2;
static_assert(usart2::CR1::address == 0x40004400u && usart2::ICR::address == 0x40004420u);
static_assert(hw::usart1::CR1::address == 0x40013800u && hw::uart5::PRESC::address == 0x4000502Cu);
template<typename U>
constexpr bool hasAlternateViews = requires { typename U::CR1_ALTERNATE1; } || requires { typename U::ISR_ALTERNATE1; };
static_assert(!hasAlternateViews<usart2>);
static_assert(usart2::BRR::VALUE::val(26042).v == 26042u);
static_assert((usart2::CR3::TXFTCFG::Empty | usart2::CR3::RXFTCFG::Full).v == 0xAA000000u);
static_assert(usart2::CR2::STOP::Two.v == 0x2000u);
static_assert(std::is_same_v<usart2::CR2::STOP::E, hw::uart4::CR2::STOP::E>);

// ---- GPDMA: repeated channel blocks, two channel types ----------------------
using gpdma1 = hw::gpdma1;
static_assert(gpdma1::C0::CR::address == 0x40020064u && gpdma1::C1::CR::address == 0x400200E4u);
static_assert(gpdma1::C7::LLR::address == 0x4002044Cu && hw::gpdma2::C0::CR::address == 0x40021064u);
static_assert(std::is_same_v<gpdma1::ch<3>, gpdma1::C3> && std::is_same_v<gpdma1::ch<6>, gpdma1::C6>);
static_assert(!std::is_same_v<gpdma1::C5, gpdma1::C6>);                     // Channel vs Channel2D
static_assert(gpdma1::C6::TR3::address == 0x400203A4u);                      // only in Channel2D
// enums of registers that exist in both channel types are emitted once
static_assert(std::is_same_v<gpdma1::C0::CR::PRIO::E, gpdma1::C7::CR::PRIO::E>);
static_assert((gpdma1::C0::TR2::REQSEL::val(7) | gpdma1::C0::TR2::DREQ::Set).v == 0x407u);
static_assert(gpdma1::C0::TR1::DBL_1::val(64).v == (63u << 20));            // burst length - 1
static_assert(gpdma1::SECCFGR::SEC::at<3>::Set.v == 0x8u);                   // index_fields

// ---- SPI ----------------------------------------------------------------------
using spi1 = hw::spi1;
static_assert(spi1::TXDR::address == 0x40013020u && hw::spi3::CR1::address == 0x40003C00u);
static_assert(spi1::CFG1::resetValue == 0x00070007u);
static_assert((spi1::CFG1::DSIZE::val(8) | spi1::CFG1::FTHLV::val(1) | spi1::CFG1::MBR::Div4).v == 0x10000007u);
// 8-bit access to the data register (the access width selects the number of frames)
static_assert(std::is_same_v<decltype(spi1::TXDR::refAs<uint8_t>()), volatile uint8_t &>);

// ---- FLASH ------------------------------------------------------------------
static_assert(hw::flash::ACR::address == 0x40022000u && hw::flash::ACR::resetValue == 0x00000013u);
static_assert((hw::flash::ACR::LATENCY::val(5) | hw::flash::ACR::WRHIGHFREQ::Ws4to5 | hw::flash::ACR::PRFTEN::Set).v == 0x125u);

// ---- PWR, ICACHE ---------------------------------------------------------------
static_assert(hw::pwr::VOSCR::address == 0x44020810u && hw::pwr::VOSCR::VOS::VOS0.v == 0x30u);
static_assert(hw::pwr::VOSSR::ACTVOS::mask == 0xC000u);
static_assert(hw::icache::CR::address == 0x40030400u && hw::icache::CR::resetValue == 0x4u);   // WAYSEL = 2-way

// ---- MPU: core peripheral from the hand-written svd/armv8m_mpu.svd ----------------
using mpu = hw::mpu;
static_assert(mpu::CTRL::address == 0xE000ED94u && mpu::RBAR::address == 0xE000ED9Cu && mpu::MAIR0::address == 0xE000EDC0u);
static_assert((mpu::RBAR::BASE::val(0x08FFF000u >> 5) | mpu::RBAR::AP::AnyRO | mpu::RBAR::XN::Set).v == 0x08FFF007u);
static_assert((mpu::RLAR::LIMIT::val(0x08FFFFFFu >> 5) | mpu::RLAR::ATTRINDX::val(0) | mpu::RLAR::EN::Set).v == 0x08FFFFE1u);
static_assert(mpu::MAIR0::ATTR::at<0>::NormalNonCacheable.v == 0x44u && mpu::MAIR1::ATTR::at<5>::NormalWriteBackRWA.v == 0xFF00u);

// ---- misuse that must not compile -----------------------------------------
#ifdef NEG_RANGE
constexpr auto e = rcc::PLL1DIVR::PLL1N::val(3);            // N < 4
#endif
#ifdef NEG_TOO_WIDE
constexpr auto e = rcc::PLL1DIVR::PLL1N::val(513);          // does not fit 9 bit
#endif
#ifdef NEG_ODD_P
constexpr auto e = rcc::PLL1DIVR::PLL1P::val(3);            // odd P not allowed
#endif
#ifdef NEG_P1
constexpr auto e = rcc::PLL1DIVR::PLL1P::val(1);            // /1 not allowed (old bug)
#endif
#ifdef NEG_OVERLAP
constexpr auto e = rcc::PLL1DIVR::PLL1N::val(10) | rcc::PLL1DIVR::PLL1N::val(20);
#endif
#ifdef NEG_MIXED_REGS
constexpr auto e = rcc::PLL1DIVR::PLL1N::val(10) | rcc::PLL1CFGR::PLL1M::val(5);
#endif
#ifdef NEG_WRITE_RO_FIELD
constexpr auto e = rcc::CR::HSERDY::val(true);              // read-only field
#endif
#ifdef NEG_ENUM_TYPE
constexpr auto e = rcc::PLL1CFGR::PLL1SRC::val(3);          // raw number instead of enum
#endif
#ifdef NEG_RO_IN_WRITE
void f() { hwreg::write(rcc::CFGR1::SWS::PLL1); }           // pattern of RO field into write()
#endif
#ifdef NEG_MODIFY_W0
void f() { hwreg::modify(tim2::SR::UIF::Clr); }               // RMW on rc_w0 flag register
#endif
#ifdef NEG_PSC_ZERO
constexpr auto e = tim2::PSC::VALUE::val(0);                  // prescaler 0 does not exist
#endif
#ifdef NEG_READ_WO
bool f() { return tim2::EGR::UG::read(); }                    // write-only field
#endif
#ifdef NEG_GPIO_INDEX
constexpr auto e = gpioa::MODER::MODE::val(16, gpioa::MODER::MODE::E::Output);   // pin 16 does not exist
#endif
#ifdef NEG_GPIO_AFRH_INDEX
constexpr auto e = gpioa::AFRH::AFSEL::val(3, 5);                                 // pin 3 is in AFRL
#endif
#ifdef NEG_GPIO_OVERLAP
constexpr auto e = gpioa::MODER::MODE::val(3, gpioa::MODER::MODE::E::Output)
                 | gpioa::MODER::MODE::val(3, gpioa::MODER::MODE::E::Input);       // pin 3 twice
#endif
#ifdef NEG_GPIO_AT_INDEX
constexpr auto e = gpioa::AFRH::AFSEL::at<7>::val(1);                             // at<> checks the index too
#endif
#ifdef NEG_USART_BRR_LOW
constexpr auto e = usart2::BRR::VALUE::val(15);                                   // BRR must be >= 16
#endif
#ifdef NEG_USART_READ_ICR
bool f() { return usart2::ICR::IDLECF::read(); }                                  // ICR is write-only
#endif
#ifdef NEG_GPDMA_CHANNEL
using e = gpdma1::ch<8>::CR;                                                       // channel 8 does not exist
#endif
#ifdef NEG_GPDMA_TR3_ON_C0
constexpr auto e = gpdma1::C0::TR3::address;                                       // 2D register on a 1D channel
#endif
#ifdef NEG_FLASH_LATENCY
constexpr auto e = hw::flash::ACR::LATENCY::val(16);                                // 4-bit field
#endif
#ifdef NEG_MPU_ATTRINDX
constexpr auto e = mpu::RLAR::ATTRINDX::val(8);                                    // MAIR0/1 hold 8 attributes
#endif
#ifdef NEG_MPU_READ_ONLY
void f() { hwreg::write(mpu::TYPE::DREGION::is(8)); }                              // TYPE is read-only
#endif
#ifdef NEG_SPI_DSIZE
constexpr auto e = spi1::CFG1::DSIZE::val(3);                                      // frames are 4..32 bit
#endif

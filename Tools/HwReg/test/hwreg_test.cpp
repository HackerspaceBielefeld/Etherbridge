// Compile-time tests for HwReg. Run via:  py Tools/HwReg/test/run_tests.py
//
// Without defines the file must compile. Each NEG_* define enables one misuse
// that MUST fail to compile; run_tests.py checks the expected error text.

#include "HwReg/stm32h533/rcc.hpp"

using rcc = hw::rcc;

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

bool hwreg_test_read()
{
    return rcc::CFGR1::SWS::read() == rcc::CFGR1::SWS::E::PLL1;
}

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

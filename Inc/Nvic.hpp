/**
* @file     Nvic.hpp
* @brief    Interrupt controller (PM0264 4.2) and system reset (AIRCR,
*           PM0264 4.3.7) on HwReg. Replaces the CMSIS NVIC_* functions.
*
*           The interrupt number is a template parameter: register and bit
*           are chosen at compile time, an invalid number or priority is a
*           build error. Priorities 0..15 (4 implemented bits, 0 = highest).
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef NVIC_HPP_
#define NVIC_HPP_

#include <cstdint>
#include <tuple>
#include "stm32h5xx.h"      // IRQn_Type, __DSB/__ISB/__NOP
#include "HwReg/stm32h533/nvic.hpp"
#include "HwReg/stm32h533/scb.hpp"

namespace Nvic
{

/// Highest interrupt number of the STM32H533 (stm32h533xx.h).
inline constexpr int maxIrq = I3C2_ER_IRQn;

namespace detail
{
using nvic = hw::nvic;

// Registers per 32 interrupts (ISER0 = interrupts 0..31, ...)
using Iser = std::tuple<nvic::ISER0, nvic::ISER1, nvic::ISER2, nvic::ISER3, nvic::ISER4>;
using Icer = std::tuple<nvic::ICER0, nvic::ICER1, nvic::ICER2, nvic::ICER3, nvic::ICER4>;
using Ispr = std::tuple<nvic::ISPR0, nvic::ISPR1, nvic::ISPR2, nvic::ISPR3, nvic::ISPR4>;
using Icpr = std::tuple<nvic::ICPR0, nvic::ICPR1, nvic::ICPR2, nvic::ICPR3, nvic::ICPR4>;

// Priority registers per 4 interrupts (IPR0 = interrupts 0..3, ...)
using Ipr = std::tuple<
    nvic::IPR0,  nvic::IPR1,  nvic::IPR2,  nvic::IPR3,  nvic::IPR4,  nvic::IPR5,  nvic::IPR6,  nvic::IPR7,
    nvic::IPR8,  nvic::IPR9,  nvic::IPR10, nvic::IPR11, nvic::IPR12, nvic::IPR13, nvic::IPR14, nvic::IPR15,
    nvic::IPR16, nvic::IPR17, nvic::IPR18, nvic::IPR19, nvic::IPR20, nvic::IPR21, nvic::IPR22, nvic::IPR23,
    nvic::IPR24, nvic::IPR25, nvic::IPR26, nvic::IPR27, nvic::IPR28, nvic::IPR29, nvic::IPR30, nvic::IPR31,
    nvic::IPR32, nvic::IPR33>;

static_assert(std::tuple_size_v<Iser> * 32 > maxIrq && std::tuple_size_v<Ipr> * 4 > maxIrq,
              "Nvic: register lists do not cover all interrupts");

template<IRQn_Type irq>
constexpr void checkIrq()
{
    static_assert(irq >= 0, "Nvic: system exceptions (negative IRQn) are configured in the SCB");
    static_assert(irq <= maxIrq, "Nvic: interrupt number out of range");
}

template<IRQn_Type irq>
constexpr uint32_t bit = 1u << (static_cast<uint32_t>(irq) % 32u);
} // namespace detail

/// Enables an interrupt (NVIC_ISERn).
template<IRQn_Type irq>
inline void enable(void)
{
    detail::checkIrq<irq>();
    using R = std::tuple_element_t<irq / 32, detail::Iser>;
    hwreg::write(R::SETENA::val(detail::bit<irq>));         // zeros have no effect
}

/// Disables an interrupt (NVIC_ICERn). It cannot be taken after the return.
template<IRQn_Type irq>
inline void disable(void)
{
    detail::checkIrq<irq>();
    using R = std::tuple_element_t<irq / 32, detail::Icer>;
    hwreg::write(R::CLRENA::val(detail::bit<irq>));
    __DSB();
    __ISB();
}

/// Sets an interrupt pending (NVIC_ISPRn): its handler runs as soon as the
/// priority allows, e.g. to continue work of the handler from the main loop.
template<IRQn_Type irq>
inline void setPending(void)
{
    detail::checkIrq<irq>();
    using R = std::tuple_element_t<irq / 32, detail::Ispr>;
    hwreg::write(R::SETPEND::val(detail::bit<irq>));         // zeros have no effect
}

/// Clears a pending interrupt (NVIC_ICPRn).
template<IRQn_Type irq>
inline void clearPending(void)
{
    detail::checkIrq<irq>();
    using R = std::tuple_element_t<irq / 32, detail::Icpr>;
    hwreg::write(R::CLRPEND::val(detail::bit<irq>));
}

/// Sets the priority of an interrupt (NVIC_IPRn), 0..15, 0 = highest.
template<IRQn_Type irq, uint8_t priority>
inline void setPriority(void)
{
    detail::checkIrq<irq>();
    using R = std::tuple_element_t<irq / 4, detail::Ipr>;
    hwreg::modify(R::PRI::template at<irq>::val(priority));  // range 0..15 checked by the field
}

/// System reset (AIRCR.SYSRESETREQ, PM0264 4.3.7); keeps PRIGROUP like the
/// CMSIS NVIC_SystemReset().
[[noreturn]] inline void systemReset(void)
{
    using aircr = hw::scb::AIRCR;

    __DSB();                                                // outstanding memory accesses done
    hwreg::write(aircr::VECTKEY::Key
               | aircr::PRIGROUP::valUnchecked(aircr::PRIGROUP::read())
               | aircr::SYSRESETREQ::Set);
    __DSB();
    for(;;)
    {
        __NOP();                                            // until the reset takes effect
    }
}

} // namespace Nvic

#endif /* NVIC_HPP_ */

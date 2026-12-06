/**
* @file     Rng.hpp
* @brief    True random number generator (RM0481 32) for one-off values such
*           as the default MAC address. Switches HSI48 and the RNG on only
*           while generating.
*
*           Kernel clock: hsi48_ker_ck (RCC_CCIPR5.RNGSEL reset value, 48 MHz,
*           the noise source limit of RM0481 32.6). The configuration is the
*           reset value of RNG_CR (NISTC = 0, hardware default conditioning),
*           enough for non-cryptographic use.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef RNG_HPP_
#define RNG_HPP_

#include <cstddef>
#include <cstdint>
#include "HwReg/stm32h533/rcc.hpp"
#include "HwReg/stm32h533/rng.hpp"

namespace Rng
{

/**
 * Fills out with count random words. Returns false on a seed or clock error
 * (RNG_SR.SECS/CECS) or if no value became ready.
 * BLOCKING FUNCTION (initialisation takes well below 1 ms, RM0481 32.5).
 */
inline bool generate(uint32_t * out, size_t count)
{
    using rcc = hw::rcc;
    using rng = hw::rng;

    hwreg::modify(rcc::CR::HSI48ON::Set);
    hwreg::waitUntil(rcc::CR::HSI48RDY::Set);
    hwreg::modify(rcc::AHB2ENR::RNGEN::Set);
    (void)rcc::AHB2ENR::RNGEN::read();          // clock active before the first RNG access

    hwreg::modify(rng::CR::RNGEN::Set);         // configuration bits keep their reset values

    bool ok = true;
    for(size_t i = 0; i < count && ok; i++)
    {
        ok = false;
        for(uint32_t tries = 0; tries < 1'000'000u; tries++)
        {
            if(rng::SR::SECS::read() || rng::SR::CECS::read())
            {
                break;                          // seed or clock error
            }
            if(rng::SR::DRDY::read())
            {
                out[i] = rng::DR::RNDATA::read();
                ok = true;
                break;
            }
        }
    }

    hwreg::modify(rng::CR::RNGEN::Clr);
    hwreg::modify(rcc::AHB2ENR::RNGEN::Clr);
    hwreg::modify(rcc::CR::HSI48ON::Clr);
    return ok;
}

} // namespace Rng

#endif /* RNG_HPP_ */

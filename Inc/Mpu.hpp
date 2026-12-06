/**
* @file     Mpu.hpp
* @brief    Memory protection unit: makes the system values (OTP, unique ID,
*           flash size, package) non-cacheable.
*
*           The ICACHE caches every access to the code region 0x0000'0000 to
*           0x1FFF'FFFF that the MPU marks as cacheable (RM0481 8.4.6), with
*           the MPU off that is the whole region. OTP and the read-only area
*           are 16-bit words with 6-bit ECC, for them RM0481 7.3 requires the
*           MPU to disable cacheability. Cached reads of the UID ended in a
*           HardFault on this board. Everything else keeps the default memory
*           map (PRIVDEFENA), the firmware runs privileged.
*
* @author   Fki
* @date     06.12.2026
*
* @version  1.0 - Initial version.
*/
#ifndef MPU_HPP_
#define MPU_HPP_

#include <cstdint>
#include "stm32h5xx.h"   // __DMB/__DSB/__ISB, UID_BASE, FLASHSIZE_BASE, PACKAGE_BASE
#include "HwReg/stm32h533/mpu.hpp"

namespace Mpu
{
using mpu = hw::mpu;

// OTP 0x08FF'F000..0x08FF'F7FF and read-only area 0x08FF'F800..0x08FF'FFFF
// (RM0481 7.3.9 "OTP and RO memory access")
constexpr uint32_t systemValuesBase  = 0x08FF'F000;
constexpr uint32_t systemValuesLimit = 0x08FF'FFFF;  // inclusive

static_assert(systemValuesBase % 32 == 0 && (systemValuesLimit + 1) % 32 == 0, "MPU regions have a 32-byte granularity");
static_assert(UID_BASE >= systemValuesBase && UID_BASE + 12 <= systemValuesLimit + 1, "UID outside the region");
static_assert(FLASHSIZE_BASE >= systemValuesBase && PACKAGE_BASE + 2 <= systemValuesLimit + 1, "Flash size/package outside the region");

namespace detail
{
constexpr uint32_t systemValuesRegion = 0;
constexpr uint32_t nonCacheableAttr   = 0;  // index in MAIR0

static constexpr hwreg::DynVal<mpu::MAIR0> mair0 = mpu::MAIR0::ATTR::val(nonCacheableAttr, mpu::MAIR0::ATTR::E::NormalNonCacheable);
static constexpr auto rnr   = mpu::RNR::REGION::val(systemValuesRegion);

// Read-only and execute-never: the firmware only reads these values.
// Programming OTP would need write access here.
static constexpr auto rbar = mpu::RBAR::BASE::val(systemValuesBase >> 5)
                           | mpu::RBAR::SH::NonShareable
                           | mpu::RBAR::AP::AnyRO
                           | mpu::RBAR::XN::Set;

static constexpr auto rlar = mpu::RLAR::LIMIT::val(systemValuesLimit >> 5)
                           | mpu::RLAR::ATTRINDX::val(nonCacheableAttr)
                           | mpu::RLAR::EN::Set;

// Default memory map for everything outside the region (privileged code)
static constexpr auto ctrl = mpu::CTRL::PRIVDEFENA::Set | mpu::CTRL::ENABLE::Set;
}

/**
 * Configures and enables the MPU. Call before enabling the ICACHE.
 */
inline void init(void)
{
    // Sequence and barriers: PM0264 4.5.19
    __DMB();                                   // complete outstanding accesses before reconfiguring
    hwreg::write(mpu::CTRL::ENABLE::Clr);      // regions must not change while the MPU is enabled

    hwreg::write(detail::mair0);
    hwreg::write(detail::rnr);
    hwreg::write(detail::rbar);
    hwreg::write(detail::rlar);

    hwreg::write(detail::ctrl);
    __DSB();                                   // new attributes apply to all following accesses
    __ISB();                                   // and instruction fetches
}
}

#endif /* MPU_HPP_ */

// GENERATED FILE - DO NOT EDIT.
// Source: armv8m_mpu.svd (SVD version 1.0) + stm32h533.toml, generator: Tools/HwReg/svd2hwreg.py
// Peripheral: MPU - Memory protection unit

#ifndef HWREG_HW_MPU_HPP_
#define HWREG_HW_MPU_HPP_

#include "HwReg/HwReg.hpp"

namespace hw
{
namespace detail
{
namespace Mpu_enums
{
/// RBAR.AP: Access permissions
enum class RBAR_AP_E : uint32_t
{
    PrivRW = 0,
    AnyRW = 1,
    PrivRO = 2,
    AnyRO = 3,
};

/// RBAR.SH: Shareability
enum class RBAR_SH_E : uint32_t
{
    NonShareable = 0,
    OuterShareable = 2,
    InnerShareable = 3,
};

/// MAIR0.ATTR: Memory attribute [index 0..3]
enum class MAIR0_ATTR_E : uint32_t
{
    DeviceNGnRnE = 0,
    DeviceNGnRE = 4,
    DeviceNGRE = 8,
    DeviceGRE = 12,
    NormalNonCacheable = 68,
    NormalWriteThroughRA = 170,
    NormalWriteBackRWA = 255,
};

/// MAIR1.ATTR: Memory attribute [index 4..7]
enum class MAIR1_ATTR_E : uint32_t
{
    DeviceNGnRnE = 0,
    DeviceNGnRE = 4,
    DeviceNGRE = 8,
    DeviceGRE = 12,
    NormalNonCacheable = 68,
    NormalWriteThroughRA = 170,
    NormalWriteBackRWA = 255,
};
} // namespace Mpu_enums

template<uintptr_t Base>
struct Mpu_
{
    /// MPU type register
    struct TYPE : hwreg::Reg<Base + 0x000u, 0x00000800u, hwreg::Access::ReadOnly>
    {
        /// Always 0: unified instruction and data regions
        struct SEPARATE : hwreg::Field<TYPE, 0x00000001u, bool, hwreg::Access::ReadOnly>
        {
            static constexpr auto Set = SEPARATE::is(true);
            static constexpr auto Clr = SEPARATE::is(false);
        };

        /// Number of regions supported by the MPU
        struct DREGION : hwreg::Field<TYPE, 0x0000ff00u, uint32_t, hwreg::Access::ReadOnly> {};
    };

    /// MPU control register
    struct CTRL : hwreg::Reg<Base + 0x004u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Enable the MPU
        struct ENABLE : hwreg::Field<CTRL, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = ENABLE::val(true);
            static constexpr auto Clr = ENABLE::val(false);
        };

        /// Keep the MPU enabled in HardFault, NMI and FAULTMASK handlers
        struct HFNMIENA : hwreg::Field<CTRL, 0x00000002u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = HFNMIENA::val(true);
            static constexpr auto Clr = HFNMIENA::val(false);
        };

        /// Default memory map as background region for privileged accesses
        struct PRIVDEFENA : hwreg::Field<CTRL, 0x00000004u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = PRIVDEFENA::val(true);
            static constexpr auto Clr = PRIVDEFENA::val(false);
        };
    };

    /// MPU region number register: selects the region for RBAR/RLAR
    struct RNR : hwreg::Reg<Base + 0x008u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Region accessed by RBAR and RLAR
        struct REGION : hwreg::Field<RNR, 0x000000ffu, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// MPU region base address register
    struct RBAR : hwreg::Reg<Base + 0x00cu, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Execute never
        struct XN : hwreg::Field<RBAR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = XN::val(true);
            static constexpr auto Clr = XN::val(false);
        };

        /// Access permissions
        struct AP : hwreg::Field<RBAR, 0x00000006u, Mpu_enums::RBAR_AP_E, hwreg::Access::ReadWrite>
        {
            using E = Mpu_enums::RBAR_AP_E;
            static constexpr auto PrivRW = AP::val(E::PrivRW);
            static constexpr auto AnyRW = AP::val(E::AnyRW);
            static constexpr auto PrivRO = AP::val(E::PrivRO);
            static constexpr auto AnyRO = AP::val(E::AnyRO);
        };

        /// Shareability
        struct SH : hwreg::Field<RBAR, 0x00000018u, Mpu_enums::RBAR_SH_E, hwreg::Access::ReadWrite>
        {
            using E = Mpu_enums::RBAR_SH_E;
            static constexpr auto NonShareable = SH::val(E::NonShareable);
            static constexpr auto OuterShareable = SH::val(E::OuterShareable);
            static constexpr auto InnerShareable = SH::val(E::InnerShareable);
        };

        /// Region base address >> 5 (32-byte aligned)
        struct BASE : hwreg::Field<RBAR, 0xffffffe0u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// MPU region limit address register
    struct RLAR : hwreg::Reg<Base + 0x010u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Region enable
        struct EN : hwreg::Field<RLAR, 0x00000001u, bool, hwreg::Access::ReadWrite>
        {
            static constexpr auto Set = EN::val(true);
            static constexpr auto Clr = EN::val(false);
        };

        /// Index of the memory attribute in MAIR0 (0..3) / MAIR1 (4..7)
        struct ATTRINDX : hwreg::Field<RLAR, 0x0000000eu, uint32_t, hwreg::Access::ReadWrite> {};

        /// Last address of the region >> 5 (inclusive, the region ends at LIMIT:0x1F)
        struct LIMIT : hwreg::Field<RLAR, 0xffffffe0u, uint32_t, hwreg::Access::ReadWrite> {};
    };

    /// MPU memory attribute indirection register 0 (attributes 0..3)
    struct MAIR0 : hwreg::Reg<Base + 0x030u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Memory attribute [index 0..3]
        struct ATTR : hwreg::IndexedField<MAIR0, 0x000000ffu, 8, 4, 0, Mpu_enums::MAIR0_ATTR_E, hwreg::Access::ReadWrite>
        {
            using E = Mpu_enums::MAIR0_ATTR_E;
            template<uint8_t I>
            struct at : hwreg::Field<MAIR0, (0x000000ffu << (I * 8)), Mpu_enums::MAIR0_ATTR_E, hwreg::Access::ReadWrite>
            {
                static_assert(I <= 3, "MAIR0.ATTR: index out of range");
                static constexpr auto DeviceNGnRnE = at::val(E::DeviceNGnRnE);
                static constexpr auto DeviceNGnRE = at::val(E::DeviceNGnRE);
                static constexpr auto DeviceNGRE = at::val(E::DeviceNGRE);
                static constexpr auto DeviceGRE = at::val(E::DeviceGRE);
                static constexpr auto NormalNonCacheable = at::val(E::NormalNonCacheable);
                static constexpr auto NormalWriteThroughRA = at::val(E::NormalWriteThroughRA);
                static constexpr auto NormalWriteBackRWA = at::val(E::NormalWriteBackRWA);
            };
        };
    };

    /// MPU memory attribute indirection register 1 (attributes 4..7)
    struct MAIR1 : hwreg::Reg<Base + 0x034u, 0x00000000u, hwreg::Access::ReadWrite>
    {
        /// Memory attribute [index 4..7]
        struct ATTR : hwreg::IndexedField<MAIR1, 0x000000ffu, 8, 4, 4, Mpu_enums::MAIR1_ATTR_E, hwreg::Access::ReadWrite>
        {
            using E = Mpu_enums::MAIR1_ATTR_E;
            template<uint8_t I>
            struct at : hwreg::Field<MAIR1, (0x000000ffu << ((I - 4) * 8)), Mpu_enums::MAIR1_ATTR_E, hwreg::Access::ReadWrite>
            {
                static_assert(I >= 4 && I <= 7, "MAIR1.ATTR: index out of range");
                static constexpr auto DeviceNGnRnE = at::val(E::DeviceNGnRnE);
                static constexpr auto DeviceNGnRE = at::val(E::DeviceNGnRE);
                static constexpr auto DeviceNGRE = at::val(E::DeviceNGRE);
                static constexpr auto DeviceGRE = at::val(E::DeviceGRE);
                static constexpr auto NormalNonCacheable = at::val(E::NormalNonCacheable);
                static constexpr auto NormalWriteThroughRA = at::val(E::NormalWriteThroughRA);
                static constexpr auto NormalWriteBackRWA = at::val(E::NormalWriteBackRWA);
            };
        };
    };
};
} // namespace detail

/// MPU: Memory protection unit
using mpu = detail::Mpu_<0xe000ed90u>;

} // namespace hw

#endif /* HWREG_HW_MPU_HPP_ */

/**
 * \file
 *     HwReg.hpp
 *
 * \brief
 *     Core of the typed, compile-time checked peripheral register access layer.
 *
 *     The device specific headers (e.g. HwReg/stm32h533/rcc.hpp) are GENERATED
 *     from the vendor SVD file by Tools/HwReg/svd2hwreg.py. They describe every
 *     register as a type derived from hwreg::Reg and every bit field as a type
 *     derived from hwreg::Field. This header provides those building blocks and
 *     the access functions.
 *
 *     Design goals:
 *       - Register and field geometry come from the SVD, never typed by hand.
 *       - Wrong values (out of range, not allowed, wrong register, overlapping
 *         fields, writing a read-only register, ...) are compile errors.
 *       - Configuration values are compile-time constants, so every access
 *         compiles to a single volatile load/store with immediate operands.
 *
 *     Usage:
 *       using rcc = hw::rcc;
 *       hwreg::modify(rcc::CR::HSEBYP::Set, rcc::CR::HSEEXT::Digital);
 *       hwreg::modify(rcc::CR::HSEON::Set);
 *       hwreg::waitUntil(rcc::CR::HSERDY::Set);
 *
 *       constexpr auto divr = rcc::PLL1DIVR::PLL1N::val(100) | rcc::PLL1DIVR::PLL1P::val(2);
 *       hwreg::write(divr);      // unspecified fields get their reset value
 *
 * \author
 *     Florian Kiemes
 **/

#ifndef HWREG_HWREG_HPP_
#define HWREG_HWREG_HPP_

#include <bit>
#include <cstdint>
#include <type_traits>

/*
 * The Eclipse CDT code analysis (STM32CubeIDE editor) does not understand
 * consteval: the result type of a consteval call stays unresolved and every
 * hwreg::write()/modify() using it is flagged "Cannot instantiate template
 * function", although GCC builds fine. CDT defines __CDT_PARSER__, so the IDE
 * parser sees constexpr instead. The compiler always gets consteval, which
 * guarantees the compile-time checks.
 */
#ifdef __CDT_PARSER__
#define HWREG_CONSTEVAL constexpr
#else
#define HWREG_CONSTEVAL consteval
#endif

namespace hwreg
{

/// Access rights of a register or field, as given by the SVD.
enum class Access : uint8_t
{
    ReadOnly,
    WriteOnly,
    ReadWrite
};

/// True if the code is built for the secure world (TrustZone, -mcmse).
/// Selects the secure or non-secure alias of each peripheral, like CMSIS does.
#if defined(__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U)
inline constexpr bool secure = true;
#else
inline constexpr bool secure = false;
#endif

namespace detail
{
// Deliberately NOT constexpr: reaching one of these during constant evaluation
// makes the build fail with an error naming the function. Only the constexpr
// (not consteval) paths, e.g. IndexedField::val() with an index from a runtime
// loop, can reach them at runtime; there a violation is a bug and traps.
[[noreturn]] inline void error_value_out_of_range() { __builtin_trap(); }
[[noreturn]] inline void error_value_not_allowed() { __builtin_trap(); }
[[noreturn]] inline void error_index_out_of_range() { __builtin_trap(); }
[[noreturn]] inline void error_field_overlap() { __builtin_trap(); }

template<typename>
inline constexpr bool alwaysFalse = false;

HWREG_CONSTEVAL bool isContiguous(uint32_t m)
{
    if (m == 0)
    {
        return false;
    }
    const uint32_t shifted = m >> std::countr_zero(m);
    return shifted == 0xFFFFFFFFu || std::has_single_bit(shifted + 1u);
}

template<typename T>
constexpr int64_t toLogical(T x)
{
    if constexpr (std::is_enum_v<T>)
    {
        return static_cast<int64_t>(static_cast<std::underlying_type_t<T>>(x));
    }
    else
    {
        return static_cast<int64_t>(x);
    }
}

/// Logical value -> raw field value, with range and value check.
template<typename T, typename Check, int32_t Bias, uint32_t MaxRaw>
constexpr uint32_t encode(T x)
{
    const int64_t logical = toLogical(x);
    const int64_t raw = logical + Bias;
    if (raw < 0 || raw > static_cast<int64_t>(MaxRaw))
    {
        error_value_out_of_range();
    }
    if (!Check::ok(logical))
    {
        error_value_not_allowed();
    }
    return static_cast<uint32_t>(raw);
}
} // namespace detail

/*******************************************************************************
 *  Value checks. They operate on the LOGICAL value (before bias is applied).
 ******************************************************************************/

/// Every value that fits into the field is allowed.
struct AnyValue
{
    static constexpr bool ok(int64_t) { return true; }
};

/// Lo <= value <= Hi
template<int64_t Lo, int64_t Hi>
struct Range
{
    static constexpr bool ok(int64_t v) { return v >= Lo && v <= Hi; }
};

/// Lo <= value <= Hi and value is even (e.g. PLL P divider).
template<int64_t Lo, int64_t Hi>
struct EvenRange
{
    static constexpr bool ok(int64_t v) { return v >= Lo && v <= Hi && (v % 2) == 0; }
};

/*******************************************************************************
 *  Field values
 ******************************************************************************/

/// Writable value of one or more fields of register R. M is the combined mask
/// of these fields and always a compile-time constant; v is the shifted value.
template<typename R, uint32_t M>
struct Val
{
    static constexpr uint32_t fieldMask = M;
    uint32_t v;
};

/// Pattern of one or more fields of register R, used for comparisons (test()).
/// Unlike Val it may contain read-only fields.
template<typename R, uint32_t M>
struct Pattern
{
    static constexpr uint32_t fieldMask = M;
    uint32_t v;

    constexpr Pattern(uint32_t value) : v(value) {}
    constexpr Pattern(Val<R, M> val) : v(val.v) {}
};

/// Writable value of fields of register R whose mask is only known as a value,
/// e.g. built in a loop over pins (IndexedField::val(i, x)). In a constexpr
/// variable it still compiles to immediates; overlapping fields are a build
/// error when evaluated at compile time and a trap at runtime.
template<typename R>
struct DynVal
{
    uint32_t m = 0;
    uint32_t v = 0;

    constexpr DynVal() = default;
    constexpr DynVal(uint32_t mask, uint32_t value) : m(mask), v(value) {}
    template<uint32_t M>
    constexpr DynVal(Val<R, M> val) : m(M), v(val.v) {}
};

template<typename R>
[[nodiscard]] constexpr DynVal<R> operator|(DynVal<R> a, DynVal<R> b)
{
    if (a.m & b.m)
    {
        detail::error_field_overlap();
    }
    return { a.m | b.m, a.v | b.v };
}

template<typename R, uint32_t M1, uint32_t M2>
[[nodiscard]] constexpr Val<R, M1 | M2> operator|(Val<R, M1> a, Val<R, M2> b)
{
    static_assert((M1 & M2) == 0, "hwreg: the same field is set more than once");
    return { a.v | b.v };
}

template<typename R, uint32_t M1, uint32_t M2>
[[nodiscard]] constexpr Pattern<R, M1 | M2> operator|(Pattern<R, M1> a, Pattern<R, M2> b)
{
    static_assert((M1 & M2) == 0, "hwreg: the same field is used more than once");
    return { a.v | b.v };
}

template<typename R, uint32_t M1, uint32_t M2>
[[nodiscard]] constexpr Pattern<R, M1 | M2> operator|(Val<R, M1> a, Pattern<R, M2> b)
{
    return Pattern<R, M1>(a) | b;
}

template<typename R, uint32_t M1, uint32_t M2>
[[nodiscard]] constexpr Pattern<R, M1 | M2> operator|(Pattern<R, M1> a, Val<R, M2> b)
{
    return a | Pattern<R, M2>(b);
}

// Fields of different registers must not be combined. These overloads only
// exist to produce a readable error message.
template<typename R1, uint32_t M1, typename R2, uint32_t M2>
    requires (!std::is_same_v<R1, R2>)
void operator|(Val<R1, M1>, Val<R2, M2>)
{
    static_assert(detail::alwaysFalse<R1>, "hwreg: fields of different registers cannot be combined");
}

template<typename R1, uint32_t M1, typename R2, uint32_t M2>
    requires (!std::is_same_v<R1, R2>)
void operator|(Pattern<R1, M1>, Pattern<R2, M2>)
{
    static_assert(detail::alwaysFalse<R1>, "hwreg: fields of different registers cannot be combined");
}

/*******************************************************************************
 *  Register and field descriptions (base classes for the generated headers)
 ******************************************************************************/

/**
 * Register at address Addr.
 *
 * \tparam Addr          absolute address
 * \tparam Reset         reset value
 * \tparam A             access rights
 * \tparam ClearOnWrite  register contains flags that are cleared by writing
 *                       (rc_w0 / rc_w1). modify() is forbidden on it, because a
 *                       read-modify-write can clear flags set in between.
 * \tparam WriteDefault  value write() uses for fields that are not given.
 *                       Normally the reset value. For rc_w0 flag registers the
 *                       flag bits are 1 ("no effect"), so write(SR::UIF::Clr)
 *                       clears UIF only and leaves all other flags untouched.
 */
template<uintptr_t Addr, uint32_t Reset, Access A, bool ClearOnWrite = false, uint32_t WriteDefault = Reset>
struct Reg
{
    static constexpr uintptr_t address = Addr;
    static constexpr uint32_t resetValue = Reset;
    static constexpr Access access = A;
    static constexpr bool clearOnWrite = ClearOnWrite;
    static constexpr uint32_t writeDefault = WriteDefault;

    [[gnu::always_inline]] static volatile uint32_t & ref()
    {
        return *reinterpret_cast<volatile uint32_t *>(Addr);
    }

    /// Escape hatch: raw read of the whole register.
    [[nodiscard, gnu::always_inline]] static uint32_t readRaw()
        requires (A != Access::WriteOnly)
    {
        return ref();
    }

    /// Escape hatch: raw write of the whole register.
    [[gnu::always_inline]] static void writeRaw(uint32_t value)
        requires (A != Access::ReadOnly)
    {
        ref() = value;
    }

    /// Escape hatch: access with a smaller width (little endian: lowest byte
    /// at Addr). Needed where the access width has a meaning, e.g. SPI_TXDR/
    /// SPI_RXDR, where a 32-bit access moves up to four 8-bit frames.
    template<typename U>
    [[gnu::always_inline]] static volatile U & refAs()
    {
        static_assert(std::is_unsigned_v<U> && sizeof(U) <= 4, "hwreg: refAs needs uint8_t, uint16_t or uint32_t");
        return *reinterpret_cast<volatile U *>(Addr);
    }
};

/**
 * Bit field of register R.
 *
 * \tparam R      register type
 * \tparam Msk    field mask (contiguous)
 * \tparam T      logical value type (bool, enum class or unsigned integer)
 * \tparam FA     access rights of the field
 * \tparam Check  value check on the logical value (AnyValue, Range, ...)
 * \tparam Bias   raw = logical + Bias (e.g. -1 for "value 0 means divide by 1")
 *
 * R may be incomplete when the field is declared (fields are nested inside
 * their register). Members of R are therefore only used in function bodies.
 */
template<typename R, uint32_t Msk, typename T, Access FA, typename Check = AnyValue, int32_t Bias = 0>
struct Field
{
    static_assert(detail::isContiguous(Msk), "hwreg: field mask must be non-zero and contiguous");

    using reg = R;
    using value_type = T;
    static constexpr uint32_t mask = Msk;
    static constexpr uint8_t pos = static_cast<uint8_t>(std::countr_zero(Msk));
    static constexpr uint8_t width = static_cast<uint8_t>(std::popcount(Msk));
    static constexpr uint32_t maxRaw = Msk >> pos;

    /// Compile-time checked value for write()/modify().
    [[nodiscard]] static HWREG_CONSTEVAL Val<R, Msk> val(T x)
        requires (FA != Access::ReadOnly)
    {
        return { encodeChecked(x) << pos };
    }

    /// Runtime value: not checked, only masked. Prefer val() wherever possible.
    [[nodiscard, gnu::always_inline]] static constexpr Val<R, Msk> valUnchecked(T x)
        requires (FA != Access::ReadOnly)
    {
        return { (static_cast<uint32_t>(detail::toLogical(x) + Bias) << pos) & Msk };
    }

    /// Compile-time checked pattern for test()/waitUntil().
    [[nodiscard]] static HWREG_CONSTEVAL Pattern<R, Msk> is(T x)
        requires (FA != Access::WriteOnly)
    {
        return { encodeChecked(x) << pos };
    }

    /// Reads the field and returns its logical value.
    [[nodiscard, gnu::always_inline]] static T read()
        requires (FA != Access::WriteOnly)
    {
        static_assert(R::access != Access::WriteOnly, "hwreg: register is write-only");
        const uint32_t raw = (R::ref() & Msk) >> pos;
        return static_cast<T>(static_cast<int64_t>(raw) - Bias);
    }

private:
    static HWREG_CONSTEVAL uint32_t encodeChecked(T x)
    {
        return detail::encode<T, Check, Bias, maxRaw>(x);
    }
};

/**
 * Group of equally built fields Name<First>..Name<First+Count-1> of register R,
 * e.g. GPIOx_MODER.MODE0..15. Element i has mask Msk0 << ((i - First) * Stride).
 *
 * Two ways of access:
 *   - compile-time index: Name::at<5>::val(...) / constants - a normal Field
 *     (declared by the generated header in the derived struct)
 *   - index from a loop or variable: Name::val(i, x) returns a DynVal. Index
 *     and value are checked; evaluated at compile time (e.g. in a constexpr
 *     variable) a violation is a build error, at runtime it traps.
 */
template<typename R, uint32_t Msk0, uint8_t Stride, uint8_t Count, uint8_t First, typename T, Access FA,
         typename Check = AnyValue, int32_t Bias = 0>
struct IndexedField
{
    static_assert(detail::isContiguous(Msk0), "hwreg: field mask must be non-zero and contiguous");

    using reg = R;
    using value_type = T;
    static constexpr uint8_t first = First;
    static constexpr uint8_t count = Count;
    static constexpr uint8_t stride = Stride;
    static constexpr uint8_t pos0 = static_cast<uint8_t>(std::countr_zero(Msk0));
    static constexpr uint32_t maxRaw = Msk0 >> pos0;

    /// Mask of element i.
    [[nodiscard]] static constexpr uint32_t maskOf(uint8_t i)
    {
        return Msk0 << shiftOf(i);
    }

    /// Value of element i for write()/modify().
    [[nodiscard]] static constexpr DynVal<R> val(uint8_t i, T x)
        requires (FA != Access::ReadOnly)
    {
        const uint8_t shift = shiftOf(i);
        return { Msk0 << shift, detail::encode<T, Check, Bias, maxRaw>(x) << (pos0 + shift) };
    }

    /// Reads element i and returns its logical value.
    [[nodiscard, gnu::always_inline]] static T read(uint8_t i)
        requires (FA != Access::WriteOnly)
    {
        static_assert(R::access != Access::WriteOnly, "hwreg: register is write-only");
        const uint32_t raw = (R::ref() >> (pos0 + shiftOf(i))) & maxRaw;
        return static_cast<T>(static_cast<int64_t>(raw) - Bias);
    }

private:
    static constexpr uint8_t shiftOf(uint8_t i)
    {
        if (i < First || i >= First + Count)
        {
            detail::error_index_out_of_range();
        }
        return static_cast<uint8_t>((i - First) * Stride);
    }
};

/*******************************************************************************
 *  Access functions
 *
 *  All of them take one or more values of the SAME register. Mixing registers,
 *  setting a field twice or writing read-only fields does not compile.
 ******************************************************************************/

/**
 * Writes the register in one store. Fields that are not given get their reset
 * value, so reserved bits are kept at reset value as required by the RM.
 * Exception: in registers with rc_w0 flags, flags that are not given are
 * written as 1 (no effect), see Reg::writeDefault.
 */
template<typename R, uint32_t M, typename... Rest>
[[gnu::always_inline]] inline void write(Val<R, M> first, Rest... rest)
{
    static_assert(R::access != Access::ReadOnly, "hwreg: register is read-only");
    const auto all = (first | ... | rest);
    constexpr uint32_t m = std::remove_cv_t<decltype(all)>::fieldMask;
    R::ref() = (R::writeDefault & ~m) | all.v;
}

/**
 * Read-modify-write: changes only the given fields, in one load and one store.
 * Not atomic with respect to interrupts touching the same register.
 */
template<typename R, uint32_t M, typename... Rest>
[[gnu::always_inline]] inline void modify(Val<R, M> first, Rest... rest)
{
    static_assert(R::access == Access::ReadWrite, "hwreg: modify() needs a read-write register");
    static_assert(!R::clearOnWrite, "hwreg: register has flags cleared by writing, use write()");
    const auto all = (first | ... | rest);
    constexpr uint32_t m = std::remove_cv_t<decltype(all)>::fieldMask;
    if constexpr (m == 0xFFFFFFFFu)
    {
        R::ref() = all.v;
    }
    else
    {
        R::ref() = (R::ref() & ~m) | all.v;
    }
}

/// write() for a value with run-time mask (see DynVal). Taken by reference:
/// passing the struct by value leaves a dead stack copy at -Og.
template<typename R>
[[gnu::always_inline]] inline void write(const DynVal<R> & d)
{
    static_assert(R::access != Access::ReadOnly, "hwreg: register is read-only");
    R::ref() = (R::writeDefault & ~d.m) | d.v;
}

/// modify() for a value with run-time mask (see DynVal).
template<typename R>
[[gnu::always_inline]] inline void modify(const DynVal<R> & d)
{
    static_assert(R::access == Access::ReadWrite, "hwreg: modify() needs a read-write register");
    static_assert(!R::clearOnWrite, "hwreg: register has flags cleared by writing, use write()");
    R::ref() = (R::ref() & ~d.m) | d.v;
}

/// True if all given fields currently have the given values.
template<typename R, uint32_t M>
[[nodiscard, gnu::always_inline]] inline bool test(Pattern<R, M> p)
{
    static_assert(R::access != Access::WriteOnly, "hwreg: register is write-only");
    return (R::ref() & M) == p.v;
}

template<typename R, uint32_t M>
[[nodiscard, gnu::always_inline]] inline bool test(Val<R, M> v)
{
    return test(Pattern<R, M>(v));
}

/// Busy-waits until all given fields have the given values.
/// (Implemented directly instead of via test(): one inlining level less lets
/// GCC fold the pattern into an immediate even at -Og.)
template<typename R, uint32_t M>
[[gnu::always_inline]] inline void waitUntil(Pattern<R, M> p)
{
    static_assert(R::access != Access::WriteOnly, "hwreg: register is write-only");
    while ((R::ref() & M) != p.v)
    {
    }
}

template<typename R, uint32_t M>
[[gnu::always_inline]] inline void waitUntil(Val<R, M> v)
{
    static_assert(R::access != Access::WriteOnly, "hwreg: register is write-only");
    while ((R::ref() & M) != v.v)
    {
    }
}

/*******************************************************************************
 *  Runtime bit helpers (for values computed at runtime, e.g. indexed fields)
 ******************************************************************************/

/// Mask with width set bits starting at pos. width may be 0..32.
[[nodiscard]] constexpr uint32_t mask(uint8_t width, uint8_t pos)
{
    return (width >= 32u ? 0xFFFFFFFFu : ((1u << width) - 1u)) << pos;
}

/// Replaces the bits selected by m in reg with value (value already shifted).
[[nodiscard]] constexpr uint32_t insert(uint32_t reg, uint32_t m, uint32_t value)
{
    return (reg & ~m) | (value & m);
}

/// Extracts width bits at pos, right aligned.
[[nodiscard]] constexpr uint32_t extract(uint32_t reg, uint8_t width, uint8_t pos)
{
    return (reg >> pos) & mask(width, 0);
}

// Compile-time self test
static_assert(mask(0, 0) == 0u);
static_assert(mask(31, 0) == 0x7FFFFFFFu);
static_assert(mask(32, 0) == 0xFFFFFFFFu);
static_assert(mask(3, 4) == 0x70u);
static_assert(insert(0xFFu, 0x0Fu, 0x05u) == 0xF5u);
static_assert(extract(0xABCDu, 4, 4) == 0xCu);
static_assert(detail::isContiguous(0x00000F00u));
static_assert(detail::isContiguous(0xFFFFFFFFu));
static_assert(detail::isContiguous(0x80000000u));
static_assert(!detail::isContiguous(0x00000005u));

} // namespace hwreg

#endif /* HWREG_HWREG_HPP_ */

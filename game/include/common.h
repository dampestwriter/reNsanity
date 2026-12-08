#pragma once

#include <stddef.h>
#include <tamtypes.h>

typedef float f32;

consteval f32 Rounded(double value)
{
    constexpr unsigned int DoubleFractionBits = 52;
    constexpr unsigned int FloatFractionBits = 23;
    constexpr unsigned int DroppedBits = DoubleFractionBits - FloatFractionBits;
    constexpr unsigned int DoubleExponentMask = 0x7FF;
    constexpr unsigned int DoubleBias = 1023;
    constexpr unsigned int FloatBias = 127;
    constexpr unsigned int SignBit = 0x80000000u;
    unsigned long long bits = __builtin_bit_cast(unsigned long long, value);
    unsigned int sign = static_cast<unsigned int>(bits >> 32) & SignBit;
    unsigned int exponent =
        static_cast<unsigned int>((bits >> DoubleFractionBits) & DoubleExponentMask) - DoubleBias + FloatBias;
    unsigned long long mantissa = bits & ((1ull << DoubleFractionBits) - 1);
    unsigned int kept = static_cast<unsigned int>(mantissa >> DroppedBits);
    unsigned long long rest = mantissa & ((1ull << DroppedBits) - 1);
    constexpr unsigned long long Half = 1ull << (DroppedBits - 1);
    if (rest > Half || (rest == Half && (kept & 1) != 0))
    {
        kept++;
    }

    return __builtin_bit_cast(f32, (sign | exponent << FloatFractionBits) + kept);
}

constexpr u32 ShiftMask = 0x1F;

#define RETAIL(name) asm(#name)

#ifdef __INTELLISENSE__
#define CHECK_SIZE(type, size)
#define CHECK_OFFSET(type, member, offset)
#else
#define CHECK_SIZE(type, size) static_assert(sizeof(type) == (size), #type " must be " #size " bytes")
#define CHECK_OFFSET(type, member, offset) static_assert(offsetof(type, member) == (offset), #type "::" #member " must be at " #offset)
#endif

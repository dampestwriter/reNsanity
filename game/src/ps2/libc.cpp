#include "common.h"
#include "retail/libc.h"

#include <kernel.h>
#include <stdio.h>

namespace
{
using RetailLibc::AtExitBlock;
using RetailLibc::AtExitBlockSize;
using RetailLibc::CasingLowerCase;
using RetailLibc::CasingUpperCase;

constexpr s32 CaseDistance = 'a' - 'A';

constexpr u32 RandomMultiplier = 1103515245;
constexpr u32 RandomIncrement = 12345;
constexpr u32 RandomMax = 0x7FFFFFFF;

constexpr u32 InsertionSortBelow = 7;
constexpr u32 MedianOfThreeAbove = 7;
constexpr u32 NintherAbove = 40;

}

extern "C"
{
    extern const u8 g_CasingTable[] RETAIL(CasingTable);

    int kputs(char* text);

    [[noreturn]] void RetailExit(s32 status) RETAIL(FUN_001000e0);
    [[noreturn]] void ProgramExit(int status);

    s32* ErrorNumber() RETAIL(FUN_002c7040);
    s32 CompareStrings(const char* first, const char* second, u32 count) RETAIL(CompareStrings);
    s32 GetRand();
    [[noreturn]] void Abort() RETAIL(FUN_002c79d8);
}

namespace
{
u8 Casing(s32 character)
{
    return *reinterpret_cast<const u8*>(reinterpret_cast<u32>(g_CasingTable) + character);
}

using Compare = s32 (*)(const void*, const void*);

enum SwapKind : s32
{
    SwapLong = 0,
    SwapLongs = 1,
    SwapBytes = 2,
};

void SwapRange(u8* first, u8* second, s32 size, s32 kind)
{
    if (kind <= SwapLongs)
    {
        u64* firstLong = reinterpret_cast<u64*>(first);
        u64* secondLong = reinterpret_cast<u64*>(second);
        s64 count = static_cast<u32>(size) / sizeof(u64);
        do
        {
            u64 kept = *firstLong;
            *firstLong++ = *secondLong;
            *secondLong++ = kept;
        } while (--count > 0);
    }
    else
    {
        s64 count = static_cast<u32>(size);
        do
        {
            u8 kept = *first;
            *first++ = *second;
            *second++ = kept;
        } while (--count > 0);
    }
}

void Swap(u8* first, u8* second, u32 size, s32 kind)
{
    if (kind == SwapLong)
    {
        u64 kept = *reinterpret_cast<u64*>(first);
        *reinterpret_cast<u64*>(first) = *reinterpret_cast<u64*>(second);
        *reinterpret_cast<u64*>(second) = kept;
    }
    else
    {
        SwapRange(first, second, static_cast<s32>(size), kind);
    }
}

u8* MedianOfThree(u8* a, u8* b, u8* c, Compare compare)
{
    return compare(a, b) < 0 ? (compare(b, c) < 0 ? b : (compare(a, c) < 0 ? c : a))
                             : (compare(b, c) > 0 ? b : (compare(a, c) < 0 ? a : c));
}

void InsertionSort(u8* items, u32 count, u32 size, Compare compare, s32 kind)
{
    for (u8* placed = items + size; placed < items + count * size; placed += size)
    {
        for (u8* item = placed; item > items && compare(item - size, item) > 0; item -= size)
        {
            Swap(item, item - size, size, kind);
        }
    }
}

}

s32* ErrorNumber()
{
    return &g_Impure->errorNumber;
}

s32 RetailLibc::ToUpper(s32 character)
{
    return (Casing(character) & CasingLowerCase) != 0 ? character - CaseDistance : character;
}

s32 RetailLibc::ToLower(s32 character)
{
    return (Casing(character) & CasingUpperCase) != 0 ? character + CaseDistance : character;
}

s32 CompareStrings(const char* first, const char* second, u32 count)
{
    if (count == 0)
    {
        return 0;
    }

    while (count-- != 0 && RetailLibc::ToLower(static_cast<s8>(*first)) == RetailLibc::ToLower(static_cast<s8>(*second)))
    {
        if (count == 0 || *first == '\0' || *second == '\0')
        {
            break;
        }

        first++;
        second++;
    }

    return RetailLibc::ToLower(static_cast<u8>(*first)) - RetailLibc::ToLower(static_cast<u8>(*second));
}

s32 GetRand()
{
    u32 next = g_Impure->randomNext * RandomMultiplier + RandomIncrement;
    g_Impure->randomNext = next;
    return static_cast<s32>(next & RandomMax);
}

void Abort()
{
    RetailExit(1);
}

void RetailExit(s32)
{
    ProgramExit(0);
}

int RetailLibc::AtExit(void (*function)())
{
    AtExitBlock* block = g_Impure->atExit;
    if (block == nullptr)
    {
        block = &g_Impure->atExit0;
        g_Impure->atExit = block;
    }

    if (block->count >= AtExitBlockSize)
    {
        block = static_cast<AtExitBlock*>(Malloc(sizeof(AtExitBlock)));
        if (block == nullptr)
        {
            return -1;
        }

        block->count = 0;
        block->next = g_Impure->atExit;
        g_Impure->atExit = block;
    }

    s32 index = block->count;
    *reinterpret_cast<void (**)()>(reinterpret_cast<u32>(block->functions) + sizeof(block->functions[0]) * index) = function;
    block->count = index + 1;
    return 0;
}

void RetailLibc::QuickSort(void* items, u32 count, u32 size, Compare compare)
{
    u8* base = static_cast<u8*>(items);
    for (;;)
    {
        s32 kind = (reinterpret_cast<u32>(base) % sizeof(u64) != 0 || size % sizeof(u64) != 0) ? SwapBytes
                   : size == sizeof(u64)                                                       ? SwapLong
                                                                                               : SwapLongs;
        bool swapped = false;
        if (count < InsertionSortBelow)
        {
            InsertionSort(base, count, size, compare, kind);
            return;
        }

        u8* middle = base + (count / 2) * size;
        if (count > MedianOfThreeAbove)
        {
            u8* low = base;
            u8* high = base + (count - 1) * size;
            if (count > NintherAbove)
            {
                s32 step = static_cast<s32>((count / 8) * size);
                low = MedianOfThree(low, low + step, low + 2 * step, compare);
                middle = MedianOfThree(middle - step, middle, middle + step, compare);
                high = MedianOfThree(high - 2 * step, high - step, high, compare);
            }

            middle = MedianOfThree(low, middle, high, compare);
        }

        Swap(base, middle, size, kind);
        u8* lessEnd = base + size;
        u8* left = lessEnd;
        u8* right = base + (count - 1) * size;
        u8* greaterStart = right;
        for (;;)
        {
            s32 order;
            while (left <= right && (order = compare(left, base)) <= 0)
            {
                if (order == 0)
                {
                    swapped = true;
                    Swap(lessEnd, left, size, kind);
                    lessEnd += size;
                }

                left += size;
            }

            while (left <= right && (order = compare(right, base)) >= 0)
            {
                if (order == 0)
                {
                    swapped = true;
                    Swap(right, greaterStart, size, kind);
                    greaterStart -= size;
                }

                right -= size;
            }

            if (left > right)
            {
                break;
            }

            Swap(left, right, size, kind);
            swapped = true;
            left += size;
            right -= size;
        }

        if (!swapped)
        {
            InsertionSort(base, count, size, compare, kind);
            return;
        }

        u8* end = base + count * size;
        s32 moved = lessEnd - base < left - lessEnd ? lessEnd - base : left - lessEnd;
        if (moved > 0)
        {
            SwapRange(base, left - moved, moved, kind);
        }

        u32 equalHigh = greaterStart - right;
        u32 rest = static_cast<u32>(end - greaterStart) - size;
        moved = static_cast<s32>(equalHigh < rest ? equalHigh : rest);
        if (moved > 0)
        {
            SwapRange(left, end - moved, moved, kind);
        }

        s32 part = left - lessEnd;
        if (static_cast<u32>(part) > size)
        {
            QuickSort(base, static_cast<u32>(part) / size, size, compare);
        }

        part = greaterStart - right;
        if (static_cast<u32>(part) <= size)
        {
            return;
        }

        base = end - part;
        count = static_cast<u32>(part) / size;
    }
}

extern "C"
{
    void* memmove(void* destination, const void* source,
                                                                                size_t size)
    {
        u32 from = reinterpret_cast<u32>(source);
        u32 to = reinterpret_cast<u32>(destination);
        if (from < to && to < from + size)
        {
            u8* end = static_cast<u8*>(destination) + size;
            const u8* sourceEnd = static_cast<const u8*>(source) + size;
            while (size-- != 0)
            {
                *--end = *--sourceEnd;
            }

            return destination;
        }

        return RetailLibc::MemoryCopy(destination, source, size);
    }
}

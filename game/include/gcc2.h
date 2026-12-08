#pragma once

#include "abi.h"
#include "common.h"

struct GccVTableEntry
{
    s16 delta;
    s16 index;
    void* function;
};
CHECK_SIZE(GccVTableEntry, 8);

template <typename Result, typename... Args>
inline Result CallVirtual(const void* object, const GccVTableEntry* vtable, u32 slot, Args... args)
{
    const GccVTableEntry& entry = vtable[slot];
    void* self = const_cast<u8*>(static_cast<const u8*>(object)) + entry.delta;
    if constexpr (Abi::IsMixed<void*, Args...>)
    {
        return Abi::CallEabi<Result>(entry.function, self, args...);
    }
    else
    {
        return reinterpret_cast<Result (*)(void*, Args...)>(entry.function)(self, args...);
    }
}

#define GCC2_MEMBER_POINTER(type, member) (static_cast<u32>(offsetof(type, member)) + 1)

enum DestructorFlags : u32
{
    DestroyElement = 0,
    DestroyOnly = 2,
    DestroyAndFree = 3,
};

extern "C" void RunStaticConstructors() RETAIL(FUN_002d6dc8);

constexpr u32 DefaultInitPriority = 0xFFFF;

#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/memory.h"
#include "game/reference.h"

constexpr u16 NoMessage = 0xFFFF;

struct GameEvent
{
    enum Slot : u32
    {
        DestroySlot = 1,
        ApplySlot = 2,
    };

    static constexpr u16 EventId = 0x103;

    Reference* reference;
    u16 id;
    u16 message;
    u32 kinds;
    Reference* argument;
    const GccVTableEntry* vtable;

    static GameEvent* Construct(GameEvent* event, u32 message, Reference** argument, u32 kinds) RETAIL(InitTriggerEvent);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00123068);
    void ArgumentEventDestroy(u32 destroyFlags) RETAIL(FUN_00123008);
    void EventCallerDestroy(u32 destroyFlags) RETAIL(FUN_00122fa0);
    void ApplyNothing() RETAIL(FUN_00123000);
};
CHECK_SIZE(GameEvent, 0x14);

struct CameraNode;

struct CameraEvent : GameEvent
{
    static constexpr u16 EventId = 0x900;

    CameraNode* node;

    static CameraEvent* Construct(CameraEvent* event, Reference** argument, u32 kinds, CameraNode* node) RETAIL(FUN_0027e298);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027e998);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_0027e938);
};
CHECK_SIZE(CameraEvent, 0x18);

struct GameResources;
struct InstanceContext;
struct ObjectNodeBase;

union ScriptEventBits
{
    u8 value;
    struct
    {
        u8 forced : 1;
        u8 unused1 : 7;
    };
};
CHECK_SIZE(ScriptEventBits, 1);

struct ScriptEvent : GameEvent
{
    static constexpr u16 EventId = 0x100;

    u16 starter;
    u8 slot;
    ScriptEventBits bits;
    InstanceContext* originator;

    static ScriptEvent* Construct(ScriptEvent* event, const u16* starter, u32 slot, u32 force, Reference** argument,
                                  InstanceContext* originator, u32 kinds) RETAIL(FUN_0020a5a0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0020ecd8);
    void Apply(ObjectNodeBase* node, GameResources* resources) RETAIL(FUN_0020ed38);
};
CHECK_SIZE(ScriptEvent, 0x1C);

struct NoiseEvent : GameEvent
{
    static constexpr u16 EventId = 0x101;

    f32 loudness;

    static NoiseEvent* Construct(NoiseEvent* event, f32 loudness, Reference** argument, u32 kinds) RETAIL_N32(FUN_0020a090);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0020ec68);
    void Apply(ObjectNodeBase* node, GameResources* resources) RETAIL(FUN_0020a1c0);
};
CHECK_SIZE(NoiseEvent, 0x18);

extern "C"
{
    extern const GccVTableEntry g_GameEventVTable[] RETAIL(EventCaller_interface_);
    extern const GccVTableEntry g_CameraEventBaseVTable[] RETAIL(D_003052F8);
    extern const GccVTableEntry g_CameraEventVTable[] RETAIL(D_003052E0);

    void QueueEvent(ReferencedObject* instance, Reference** event) RETAIL(FUN_001981c0);
}

inline Reference* AddEventReference(GameEvent* event)
{
    if (event->reference == nullptr)
    {
        auto* block = static_cast<Reference*>(MemoryAllocate(sizeof(Reference)));
        ReferenceBits leftover = block->bits;
        block->object = reinterpret_cast<ReferencedObject*>(event);
        leftover.count = 0;
        leftover.owns = 1;
        block->bits = leftover;
        event->reference = block;
    }

    Reference* block = event->reference;
    block->bits.count++;
    return block;
}

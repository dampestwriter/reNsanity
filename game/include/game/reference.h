#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/math.h"
#include "game/objectcollision.h"

struct ReferencedObject;

union ReferenceBits
{
    u32 value;
    struct
    {
        u32 count : 24;
        u32 owns : 1;
        u32 unused25 : 7;
    };
};
CHECK_SIZE(ReferenceBits, 4);

struct Reference
{
    ReferencedObject* object;
    ReferenceBits bits;
};
CHECK_SIZE(Reference, 8);

struct ObjectPlace;

union ReferencedObjectFlags
{
    u32 value;
    struct
    {
        u32 asleep : 1;
        u32 queued : 1;
        u32 released : 1;
        u32 receivesTriggerSignals : 1;
        u32 collisionActive : 1;
        u32 unused5 : 1;
        u32 attached : 1;
        u32 hasAttachment : 1;
        u32 busy : 1;
        u32 inDrawnCell : 1;
        u32 visible : 1;
        u32 unused11 : 1;
        u32 shadowActive : 1;
        u32 unused13 : 1;
        u32 carriesRiders : 1;
        u32 physicsBody : 1;
        u32 unused16 : 1;
        u32 movesBetweenChunks : 1;
        u32 dynamicScenery : 1;
        u32 solidModel : 1;
        u32 unused20 : 12;
    };

    enum Mask : u32
    {
        Asleep = 0x1,
        Queued = 0x2,
        Released = 0x4,
        ReceivesTriggerSignals = 0x8,
        CollisionActive = 0x10,
        Attached = 0x40,
        HasAttachment = 0x80,
        Busy = 0x100,
        InDrawnCell = 0x200,
        Visible = 0x400,
        ShadowActive = 0x1000,
        CarriesRiders = 0x4000,
        PhysicsBody = 0x8000,
        MovesBetweenChunks = 0x20000,
        DynamicScenery = 0x40000,
        SolidModel = 0x80000,
    };
};
CHECK_SIZE(ReferencedObjectFlags, 4);

struct ReferencedObject
{
    enum Slot : u32
    {
        DestroySlot = 1,
        WakeSlot = 2,
        SleepSlot = 3,
        ReleaseSlot = 4,
        StepQueuedSlot = 5,
    };

    u32 unused00;
    ReferencedObjectFlags flags;
    ObjectPlace* place;
    u32 unused0C;
    ObjectCollision collision;
    struct ChunkData* chunk;
    const GccVTableEntry* vtable;
    u8 unusedA8[0xB0 - 0xA8];
    Reference* reference;

    static ReferencedObject* Construct(ReferencedObject* object) RETAIL(FUN_001976a8);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_00197720);
    u32 Wake() RETAIL(FUN_00197780);
    u32 Sleep() RETAIL(FUN_00197798);
    u32 Release() RETAIL(FUN_001977b0);
    void StepQueued() RETAIL(FUN_00197898);

    void Destroy(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, destroyFlags);
    }

    const Box* CollisionBox() const
    {
        return &collision.box;
    }
};
CHECK_OFFSET(ReferencedObject, flags, 4);
CHECK_OFFSET(ReferencedObject, unused0C, 0xC);
CHECK_OFFSET(ReferencedObject, chunk, 0xA0);
CHECK_OFFSET(ReferencedObject, reference, 0xB0);

struct ReferenceArray
{
    Reference** data;
    u32 count;
    u32 capacity;
    u32 growth;
};

extern "C"
{
    void RemoveReference(Reference** handle);
    u32 ReferenceArrayAppend(ReferenceArray* array, Reference** handle) RETAIL(FUN_0019a840);
    extern ReferenceArray g_QueuedObjects RETAIL(G_InstCxtRefCountersTable_);
    extern const GccVTableEntry g_ReferencedObjectVTable[] RETAIL(InstanceContextUnkParent_methods);
    void QueueObject(ReferencedObject* object) RETAIL(CreateContextRef);
}

struct ReferenceSet
{
    static constexpr u32 MostHandles = 32;

    u32 count;
    Reference* handles[MostHandles];

    static ReferenceSet* Construct(ReferenceSet* set, ReferencedObject* first) RETAIL(FUN_001f4bc0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001f5e58);
    ReferenceSet* Assign(const ReferenceSet* other) RETAIL(FUN_001f5ed8);
    void Clear() RETAIL(FUN_001f5fa0);
    void Sort() RETAIL(FUN_001f5fa8);
};
CHECK_SIZE(ReferenceSet, 0x84);

extern "C"
{
    s32 CompareHandles(const Reference* const* first, const Reference* const* second) RETAIL(func_001F5E30);
}

class HandleWalk
{
public:
    enum Slot : u32
    {
        SlotIsDone = 3,
        SlotCurrent = 4,
    };

    const GccVTableEntry* vtable;
    u32 index;
    const ReferenceSet* set;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0013e468);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_0013e438);
    void First() RETAIL(FUN_0013e498);
    u32 IsDone() RETAIL(FUN_0013e4a0);
    Reference* const* Current() RETAIL(FUN_0013e4b8);
    void Next() RETAIL(FUN_0013e4d0);

    bool AtEnd()
    {
        return (CallVirtual<u32>(this, vtable, SlotIsDone) & 0xFF) != 0;
    }

    ReferencedObject* Object()
    {
        Reference* const* handle = CallVirtual<Reference* const*>(this, vtable, SlotCurrent);
        return *handle != nullptr ? (*handle)->object : nullptr;
    }

    void Step()
    {
        if (index < set->count)
        {
            index++;
        }
    }
};
CHECK_SIZE(HandleWalk, 0xC);

extern "C"
{
    extern const GccVTableEntry g_HandleWalkVTable[] RETAIL(D_002F2DA8);
    extern const GccVTableEntry g_HandleWalkBaseVTable[] RETAIL(D_002F2DE0);
}

Reference* AddReference(ReferencedObject* object);

inline void AssignReference(Reference** handle, ReferencedObject* object)
{
    ReferencedObject* current = *handle != nullptr ? (*handle)->object : nullptr;
    if (current == object)
    {
        return;
    }

    RemoveReference(handle);
    *handle = object != nullptr ? AddReference(object) : nullptr;
}

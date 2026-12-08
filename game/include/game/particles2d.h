#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/math.h"

class Shape2D;

class SlotPool
{
public:
    s16 capacity;
    s16 growth;
    s16 count;
    s16 firstFree;
    s16* links;
    Vector4* items;
    const GccVTableEntry* vtable;

    static SlotPool* Construct(SlotPool* pool) RETAIL(FUN_001ad270);
    void Destroy(u32 flags) RETAIL(FUN_001ad2a8);
    s16 Allocate() RETAIL(FUN_001ad008);
    void Free(s16 slot) RETAIL(FUN_001ad080);
    void Reserve(u32 size) RETAIL(FUN_001ad318);
    void Clear() RETAIL(FUN_0017c418);
    void Grow() RETAIL(FUN_001ab268);
};
CHECK_SIZE(SlotPool, 0x14);

class SlotIterator
{
public:
    const GccVTableEntry* vtable;
    s16 slot;
    s16 passed;
    SlotPool* pool;

    void Destroy(u32 flags) RETAIL(FUN_001abd98);
    void BaseDestroy(u32 flags) RETAIL(FUN_001abdc8);
    void First() RETAIL(func_001ABDF8);
    u32 IsDone() RETAIL(FUN_001ad1a8);
    Vector4* Current() RETAIL(FUN_001abe70);
    void Next() RETAIL(FUN_001abe88);
    SlotIterator* Assign(const SlotIterator* other) RETAIL(func_001AD1C0);
    s32 Slot() RETAIL(FUN_001ad1e0);
    s32 Count() RETAIL(FUN_001ad1e8);

    void OtherDestroy(u32 flags) RETAIL(FUN_001abfa0);
    void OtherBaseDestroy(u32 flags) RETAIL(FUN_001abfd0);
    void OtherFirst() RETAIL(func_001AC000);
    u32 OtherIsDone() RETAIL(FUN_001ad158);
    Vector4* OtherCurrent() RETAIL(FUN_001ac0f8);
    void OtherNext() RETAIL(func_001AC078);
    SlotIterator* OtherAssign(const SlotIterator* other) RETAIL(func_001AD170);
    s32 OtherSlot() RETAIL(FUN_001ad190);
    s32 OtherCount() RETAIL(FUN_001ad198);
};
CHECK_SIZE(SlotIterator, 0xC);

struct FloatCurve
{
    u32 count;
    f32* values;
};

class Emitter2D
{
public:
    enum Slot : u32
    {
        SpawnSlot = 1,
        StepSlot = 2,
        DestroySlot = 3,
        DrawPlacedSlot = 4,
    };

    SlotPool particles;
    Vector2 size;
    Vector2 spread;
    Vector2 offset;
    Shape2D* sprite;
    f32 lifetime;
    f32 chance;
    u32 tries;
    Vector4Curve* colours;
    Vector2Curve* sizes;
    FloatCurve* turns;
    const GccVTableEntry* vtable;

    static Emitter2D* Construct(Emitter2D* emitter) RETAIL(FUN_001abcc8);
    void Destroy(u32 flags) RETAIL(FUN_001abd20);
    void SetSprite(Shape2D* newSprite, u32 room) RETAIL(FUN_001abd78);
    void Spawn(const Vector2* start, const Vector2* end) RETAIL(FUN_001a7418);
    void Step(f32 seconds) RETAIL_N32(FUN_001a7528);
    void Draw(const Matrix4x4* placed) RETAIL(FUN_001a76f0);
};
CHECK_SIZE(Emitter2D, 0x4C);

class RadialEmitter2D : public Emitter2D
{
public:
    u32 unused4C;
    Vector4 colour;

    void Destroy(u32 flags) RETAIL(FUN_001ac268);
    void Spawn(const Vector2* start, const Vector2* end) RETAIL(FUN_001a7a88);
    void Step(f32 seconds) RETAIL_N32(FUN_001a7c20);
    void Draw(const Matrix4x4* placed) RETAIL(FUN_001a7e40);
};
CHECK_SIZE(RadialEmitter2D, 0x60);

extern "C"
{
    extern const GccVTableEntry g_SlotPoolVTable[] RETAIL(D_002F6FB0);
    extern const GccVTableEntry g_Emitter2DVTable[] RETAIL(D_002F6EA0);
    extern const GccVTableEntry g_SlotIteratorBaseVTable[] RETAIL(D_002F6E68);
    extern const GccVTableEntry g_OtherSlotIteratorBaseVTable[] RETAIL(D_002F6DE0);

    s32 Emitter2DStep(Emitter2D* emitter, f32 seconds, const Vector2* start, const Vector2* end) RETAIL_N32(FUN_001abf08);
}

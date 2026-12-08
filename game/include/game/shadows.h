#pragma once

#include "common.h"
#include "game/instances.h"
#include "game/math.h"

struct ChunkData;
struct RigidModel;

enum ShadowShape : u8
{
    ShadowCylinder = 0,
    ShadowCube = 1,
    ShadowRoundedCube = 2,
    ShadowOctagon = 3,
    ShadowTaperedCylinder = 4,
    ShadowTaperedCube = 5,
    ShadowTaperedRoundedCube = 6,
    ShadowTaperedOctagon = 7,
    ShadowShapeCount = 8,
};

struct ShadowCircle
{
    Vector4 offset;
    u8 kind;
    u8 joint;
    u8 unused12[2];
    f32 radius;
    f32 height;
    ShadowCircle* next;

    static ShadowCircle* Construct(f32 radius, f32 height, ShadowCircle* circle, u8 kind, u8 joint) RETAIL_N32(FUN_001ccbb8);
};
CHECK_SIZE(ShadowCircle, 0x20);

struct ShadowCapsule
{
    Vector4 offset;
    u8 kind;
    u8 joint;
    u8 secondJoint;
    u8 unused13;
    f32 radius;
    ShadowCapsule* next;

    static ShadowCapsule* Construct(f32 radius, ShadowCapsule* capsule, u8 kind, u8 joint, u8 secondJoint)
        RETAIL_N32(FUN_001cc018);
};
CHECK_OFFSET(ShadowCapsule, next, 0x18);

struct ShadowPlain
{
    Vector4 offset;
    u8 kind;
    u8 unused11[3];
    f32 width;
    f32 depth;

    static ShadowPlain* Construct(f32 width, f32 depth, ShadowPlain* plain, u8 kind) RETAIL_N32(FUN_001cc158);
    static ShadowPlain* ConstructSquare(f32 size, ShadowPlain* plain, u8 kind) RETAIL_N32(FUN_001cc0f0);
};
CHECK_OFFSET(ShadowPlain, depth, 0x18);

union ShadowReach
{
    u32 value;
    struct
    {
        u32 distance : 10;
        u32 squared : 20;
        u32 unused30 : 2;
    };
};
CHECK_SIZE(ShadowReach, 4);

struct ShadowShapes
{
    u64 joints;
    ShadowReach reach;
    f32 strength;
    ShadowPlain* plain;
    ShadowCircle* circles;
    ShadowCapsule* capsules;
    ShadowShapes* next;

    static ShadowShapes* Construct(f32 distance, f32 strength, ShadowShapes* shapes) RETAIL_N32(FUN_001cbde0);
    static ShadowShapes* ConstructPlain(f32 distance, f32 strength, ShadowShapes* shapes, ShadowPlain* plain)
        RETAIL_N32(FUN_001cbe80);
    void Clear() RETAIL(FUN_001cbf90);
    void SetPlain(ShadowPlain* plain) RETAIL(FUN_001cbf28);
    void AddCircle(ShadowCircle* circle) RETAIL(FUN_001cbf30);
    void AddCapsule(ShadowCapsule* capsule) RETAIL(FUN_001cbf58);
};
CHECK_SIZE(ShadowShapes, 0x20);

struct ShadowSlot
{
    f32 strength;
    u32 reachSquared;
    ShadowShapes* shapes;

    static ShadowSlot* Construct(f32 strength, ShadowSlot* slot, ShadowShapes* shapes) RETAIL_N32(FUN_001cc2c8);
};
CHECK_SIZE(ShadowSlot, 0xC);

union ShadowNodeBits
{
    u32 value;
    struct
    {
        u32 slot : 8;
        u32 unused8 : 24;
    };
};
CHECK_SIZE(ShadowNodeBits, 4);

struct ShadowNode : GameNode
{
    static constexpr u32 ClassId = 0x1428;
    static constexpr u32 Slots = 4;

    ShadowNodeBits bits;
    ShadowSlot* slots[Slots];

    static ShadowNode* Construct(ShadowNode* node) RETAIL(InitUnkNode);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001cc590);
    u32 Kind() RETAIL(GetNodeIndex_001CC518);
    u32 Update(TimeClock* clock) RETAIL(FUN_001caba0);
    u32 GetClassId() RETAIL(FUN_001cc520);
    void ClearSlot(u32 slot) RETAIL(FUN_001cc640);
    void SetSlot(u32 slot, ShadowSlot* shadow) RETAIL(FUN_001cc6c0);
};
CHECK_SIZE(ShadowNode, 0x2C);

struct ShadowEntry
{
    Matrix4x4 frame;
    f32 offset[3];
    u8 kind;
    u8 unused4D[3];
    f32 size[3];
    u32 unused5C;
};
CHECK_SIZE(ShadowEntry, 0x60);

struct ChunkShadows
{
    ShadowEntry* first;
    ShadowEntry* second;
    u32 firstCount;
    u32 secondCount;
    ShadowEntry* current;
    u32* currentCount;
    u32 capacity;

    static ChunkShadows* Construct(ChunkShadows* shadows, s32 capacity) RETAIL(FUN_001cc310);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001cc3f8);
    void Swap() RETAIL(FUN_001cc4e0);
    ShadowEntry* Add(u8 kind, const f32* offset, const f32* size) RETAIL(FUN_001cc460);
    void Draw(const Vector4* planes, const Matrix4x4* unused, const Matrix4x4* view) RETAIL(FUN_001ca788);
};
CHECK_SIZE(ChunkShadows, 0x1C);

extern "C"
{
    ShadowEntry* ConstructShadowEntry(ShadowEntry* entry) RETAIL(FUN_001cc748);
    void CastShadow(f32 strength, ShadowShapes* shapes, InstanceContext* instance) RETAIL_N32(FUN_001c9130);
    void CastCircleShadows(ShadowCircle* circle, const Vector4* from, const Matrix4x4* joints, ChunkShadows* shadows)
        RETAIL(FUN_001cb158);
    void CastCapsuleShadows(ShadowCapsule* capsule, const Vector4* from, const Matrix4x4* joints, ChunkShadows* shadows)
        RETAIL(FUN_001c9328);
    void CastPlainShadow(ShadowPlain* plain, const Vector4* from, const Matrix4x4* place, ChunkShadows* shadows)
        RETAIL(FUN_001cc1c0);
    void DrawShadowEntry(const ShadowEntry* entry, const Matrix4x4* toScreen, const Matrix4x4* toCamera, const Matrix4x4* world)
        RETAIL(FUN_001cb048);
    s32 ShadowShapeOfToken(u32 keyword) RETAIL(FUN_001ccaf0);
    void LightingConstantsStaticInit() RETAIL(FUN_001cccf0);
    void InitShadows(u32 fromFiles) RETAIL(FUN_001c9668);
    void LoadShadowMeshes(u32 fromFiles) RETAIL(FUN_001cad10);
    extern RigidModel* g_ShadowMeshes[ShadowShapeCount] RETAIL(G_DefaultMeshIDs);
    u32 ClipSegmentToPlanes(const Vector4* planes, const Vector4* segment, Vector4* clipped) RETAIL(FUN_001fdf90);
    extern Matrix4x4 g_ShadowToCamera RETAIL(D_003B0770);
    extern Matrix4x4 g_ShadowToScreen RETAIL(D_003B07B0);
}

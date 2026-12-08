#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/math.h"

class Stream;
struct ChunkData;

union LightHeader
{
    u32 value;
    struct
    {
        u32 kind : 8;
        u32 enabled : 1;
        u32 unused9 : 23;
    };
};
CHECK_SIZE(LightHeader, 4);

struct Light
{
    enum Kind : u8
    {
        KindAmbient = 0,
        KindDirectional = 1,
        KindPoint = 2,
        KindSpot = 3,
        KindNone = 4,
        KindAttachedAmbient = 5,
        KindAttachedDirectional = 6,
        KindAttachedPoint = 7,
        KindAttachedSpot = 8,
    };

    enum Slot : u32
    {
        SlotDestroy = 1,
        SlotKind = 6,
        SlotAssignBase = 7,
        SlotLightAt = 8,
        SlotRead = 10,
    };

    LightHeader header;
    f32 intensity;
    Vector4 colour;
    Vector4 position;
    Vector4 boundsMin;
    Vector4 boundsMax;
    const GccVTableEntry* vtable;

    void Destroy(u32 destroyFlags) RETAIL(FUN_001cb420);
    void Enable() RETAIL(FUN_001cb470);
    void Disable() RETAIL(FUN_001cb488);
    void SetOwnKind() RETAIL(FUN_001cb4a0);
    void SetKind(u32 kind) RETAIL(FUN_001cb4b0);
    u32 GetKind() const RETAIL(GetLightType);
    Light* AssignBase(const Light* other) RETAIL(FUN_001cb540);
    void Read(Stream* stream) RETAIL(ReadBaseLight);
    void Follow() RETAIL(FUN_001cb4c0);

    u32 Kind() const
    {
        return CallVirtual<u32>(this, vtable, SlotKind);
    }

    void LightAt(const Vector4* at, Vector4* direction, f32* strength, const Vector4* position, const Vector4* towards) const
    {
        CallVirtual<void>(this, vtable, SlotLightAt, at, direction, strength, position, towards);
    }

    void ReadVirtual(Stream* stream)
    {
        CallVirtual<void>(this, vtable, SlotRead, stream);
    }
};
CHECK_OFFSET(Light, vtable, 0x50);

struct AmbientLight : Light
{
    void Destroy(u32 destroyFlags) RETAIL(FUN_001cb4c8);
    void SetOwnKind() RETAIL(FUN_001cb4f8);
    void LightAt(const Vector4* at, Vector4* direction, f32* strength, const Vector4* position, const Vector4* towards) const
        RETAIL(FUN_001cb500);
    void ComputeBounds() RETAIL(ComputeAmbientLightBounds);
    AmbientLight* Assign(const AmbientLight* other) RETAIL(FUN_001cb508);
};
CHECK_SIZE(AmbientLight, 0x60);

struct DirectionalLight : Light
{
    Vector4 direction;
    s16 leftover;

    void Destroy(u32 destroyFlags) RETAIL(FUN_001cb578);
    void SetOwnKind() RETAIL(FUN_001cb5b0);
    void LightAt(const Vector4* at, Vector4* direction, f32* strength, const Vector4* position, const Vector4* towards) const
        RETAIL(DirectionalLightAt);
    void ComputeBounds() RETAIL(ComputeDirectionalLightBounds);
    void Read(Stream* stream) RETAIL(ReadDirectionalLight);
    DirectionalLight* Assign(const DirectionalLight* other) RETAIL(FUN_001cb5c0);
};
CHECK_OFFSET(DirectionalLight, direction, 0x60);
CHECK_SIZE(DirectionalLight, 0x80);

struct PointLight : Light
{
    s16 attenuationPower;

    void Destroy(u32 destroyFlags) RETAIL(FUN_001cb698);
    void SetOwnKind() RETAIL(FUN_001cb6d0);
    void LightAt(const Vector4* at, Vector4* direction, f32* strength, const Vector4* position, const Vector4* towards) const
        RETAIL(PointLightAt);
    void ComputeBounds() RETAIL(ComputePointLightBounds);
    void Read(Stream* stream) RETAIL(ReadPointLight);
    PointLight* Assign(const PointLight* other) RETAIL(FUN_001cb968);
};
CHECK_OFFSET(PointLight, attenuationPower, 0x60);
CHECK_SIZE(PointLight, 0x70);

struct SpotLight : Light
{
    Vector4 direction;
    f32 innerConeCosine;
    f32 outerConeCosine;
    s32 coneAngle;
    s32 falloffAngle;
    s16 attenuationPower;
    u16 spotExponent;

    void Destroy(u32 destroyFlags) RETAIL(FUN_001cb6e0);
    void SetOwnKind() RETAIL(FUN_001cb738);
    void LightAt(const Vector4* at, Vector4* direction, f32* strength, const Vector4* position, const Vector4* towards) const
        RETAIL(SpotLightAt);
    void Read(Stream* stream) RETAIL(ReadNegativeLight);
    SpotLight* Assign(const SpotLight* other) RETAIL(FUN_001cbca0);
};
CHECK_OFFSET(SpotLight, attenuationPower, 0x80);
CHECK_SIZE(SpotLight, 0x90);

struct AttachedAmbientLight : AmbientLight
{
    alignas(16) struct InstanceContext* instance;
    Vector4 worldPosition;

    void Destroy(u32 destroyFlags) RETAIL(FUN_001cb7a0);
    void SetOwnKind() RETAIL(func_001CB7D0);
    void LightAt(const Vector4* at, Vector4* direction, f32* strength, const Vector4* position, const Vector4* towards) const
        RETAIL(func_001CBA40);
    void ComputeBounds() RETAIL(FUN_001cb7e0);
    void Follow() RETAIL(FUN_001cb9f0);
    u32 Unused13() RETAIL(FUN_001cb7e8);
};
CHECK_OFFSET(AttachedAmbientLight, instance, 0x60);
CHECK_OFFSET(AttachedAmbientLight, worldPosition, 0x70);
CHECK_SIZE(AttachedAmbientLight, 0x80);

struct AttachedDirectionalLight : DirectionalLight
{
    alignas(16) struct InstanceContext* instance;
    Vector4 worldPosition;
    Vector4 worldDirection;

    void Destroy(u32 destroyFlags) RETAIL(FUN_001cb7f8);
    void SetOwnKind() RETAIL(func_001CB828);
    void LightAt(const Vector4* at, Vector4* direction, f32* strength, const Vector4* position, const Vector4* towards) const
        RETAIL(func_001CBB50);
    void ComputeBounds() RETAIL(FUN_001cb838);
    void Follow() RETAIL(FUN_001cbaf0);
    u32 Unused13() RETAIL(FUN_001cb840);
};
CHECK_OFFSET(AttachedDirectionalLight, instance, 0x80);
CHECK_OFFSET(AttachedDirectionalLight, worldPosition, 0x90);
CHECK_SIZE(AttachedDirectionalLight, 0xB0);

struct AttachedPointLight : PointLight
{
    alignas(16) struct InstanceContext* instance;
    Vector4 worldPosition;

    void Destroy(u32 destroyFlags) RETAIL(FUN_001cb748);
    void SetOwnKind() RETAIL(func_001CB778);
    void LightAt(const Vector4* at, Vector4* direction, f32* strength, const Vector4* position, const Vector4* towards) const
        RETAIL(func_001C88D0);
    void ComputeBounds() RETAIL(FUN_001cb788);
    void Follow() RETAIL(FUN_001cbbf0);
    u32 Unused13() RETAIL(FUN_001cb790);
};
CHECK_OFFSET(AttachedPointLight, instance, 0x70);
CHECK_OFFSET(AttachedPointLight, worldPosition, 0x80);
CHECK_SIZE(AttachedPointLight, 0x90);

struct AttachedSpotLight : SpotLight
{
    alignas(16) struct InstanceContext* instance;
    Vector4 worldPosition;
    Vector4 worldDirection;

    void Destroy(u32 destroyFlags) RETAIL(FUN_001cb850);
    void SetOwnKind() RETAIL(FUN_001cb880);
    void LightAt(const Vector4* at, Vector4* direction, f32* strength, const Vector4* position, const Vector4* towards) const
        RETAIL(FUN_001c89a8);
    void ComputeBounds() RETAIL(FUN_001cb890);
    void Follow() RETAIL(FUN_001cbc40);
    u32 Unused13() RETAIL(FUN_001cb898);
};
CHECK_OFFSET(AttachedSpotLight, instance, 0x90);
CHECK_OFFSET(AttachedSpotLight, worldPosition, 0xA0);
CHECK_SIZE(AttachedSpotLight, 0xC0);

struct LightReference
{
    s32 index;
    s32 kind;
};

struct ChunkLights
{
    static constexpr u32 Strongest = 3;
    static constexpr u32 OwnSlot = 2;

    ChunkData* chunk;
    AmbientLight* ambientLights;
    DirectionalLight* directionalLights;
    PointLight* pointLights;
    SpotLight* spotLights;
    LightReference references[128];
    s32 lightCount;
    s32 ambientCount;
    s32 directionalCount;
    s32 pointCount;
    s32 spotCount;
    u8 unused428[0x430 - 0x428];
    Vector4 position;
    Vector4 colours[Strongest];
    Vector4 directions[Strongest];
    f32 strengths[4];
    Vector4 ambient;
    Light* extraLights[16];
};
CHECK_OFFSET(ChunkLights, lightCount, 0x414);
CHECK_OFFSET(ChunkLights, colours, 0x440);
CHECK_OFFSET(ChunkLights, directions, 0x470);
CHECK_OFFSET(ChunkLights, strengths, 0x4A0);
CHECK_OFFSET(ChunkLights, ambient, 0x4B0);
CHECK_SIZE(ChunkLights, 0x500);

enum LightingConstant : u32
{
    FalloffConstant = 3,
    ShadowDirection = 0x20,
    LightingConstantCount = 36,
};

extern "C"
{
    extern const GccVTableEntry g_LightVTable[] RETAIL(LightBase_Methods);
    extern const GccVTableEntry g_AmbientLightVTable[] RETAIL(AmbientLight_Methods);
    extern const GccVTableEntry g_DirectionalLightVTable[] RETAIL(DirectionalLight_Methods);
    extern const GccVTableEntry g_PointLightVTable[] RETAIL(PointLight_Methods);
    extern const GccVTableEntry g_SpotLightVTable[] RETAIL(NegativeLight_Methods);
    extern f32 g_LightingConstants[LightingConstantCount] RETAIL(LightingConstants);
    extern s32 g_LightGathers RETAIL(D_00309D84);
    void InitLightingConstants(u32 initialise, u32 priority) RETAIL(InitLightingConstants);
    extern u8 g_LightingUnused RETAIL(D_00309D88);
    void ClearLightingUnused() RETAIL(FUN_001cb8b0);

    void ComputeSpotLightBounds(SpotLight* light);

    ChunkLights* ConstructChunkLights(ChunkLights* lights, ChunkData* chunk) RETAIL(CreateChunkLightController);
    void DestroyLights(ChunkLights* lights, u32 destroyFlags) RETAIL(FUN_001c78b0);
    void MakeChunkLights(ChunkLights* lights) RETAIL(FUN_001c7b00);
    void ReadSceneryLights(ChunkLights* lights, Stream* stream);
    void ClearGatheredLights(ChunkLights* lights) RETAIL(FUN_001cb8b8);
    void FinishGatheredLights(ChunkLights* lights, const Matrix4x4* chunkMatrix, u32 ownLight) RETAIL(FUN_001c7d50);
    void GatherStrongestLights(ChunkLights* lights, const Matrix4x4* chunkMatrix, Light* ownLight);
}

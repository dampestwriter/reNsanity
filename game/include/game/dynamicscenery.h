#pragma once

#include "common.h"
#include "game/animation.h"
#include "game/hull.h"
#include "game/instances.h"
#include "game/math.h"

class Stream;
struct ChunkData;
struct ChunkView;
struct SceneryMeshes;
struct TimeClock;

struct DynamicSceneryModel
{
    static constexpr u32 NoMesh = 0xFFFFFFFF;

    s32 leftover;
    u32 hullCount;
    CollisionHull* hulls;
    u32 frames;
    AnimationDataInformation animation;
    bool usesLod;
    u32 meshId;
    u8 unused24[0x30 - 0x24];
    Box bounds;
};
CHECK_OFFSET(DynamicSceneryModel, animation, 0x10);
CHECK_OFFSET(DynamicSceneryModel, bounds, 0x30);
CHECK_SIZE(DynamicSceneryModel, 0x50);

struct DynamicSceneryData
{
    static constexpr u32 Version = 0x10009;

    u32 version;
    u16 modelCount;
    DynamicSceneryModel* models;
};
CHECK_SIZE(DynamicSceneryData, 0xC);

extern "C"
{
    DynamicSceneryData* ConstructDynamicSceneryData(DynamicSceneryData* scenery) RETAIL(FUN_00299748);
    void DestroyDynamicSceneryData(DynamicSceneryData* scenery, u32 destroyFlags) RETAIL(FUN_00299760);
    void ReadDynamicScenery(DynamicSceneryData* scenery, Stream* stream);
    DynamicSceneryModel* ConstructDynamicSceneryModel(DynamicSceneryModel* model) RETAIL(FUN_00299900);
    void DestroyDynamicSceneryModel(DynamicSceneryModel* model, u32 destroyFlags) RETAIL(FUN_00299930);
    void ReadDynamicSceneryModel(DynamicSceneryModel* model, Stream* stream) RETAIL(FUN_00297a38);
}

struct ChunkDynamicScenery
{
    ChunkData* chunk;
    u32 unused04;
    DynamicSceneryData data;
};
CHECK_SIZE(ChunkDynamicScenery, 0x14);

struct DynamicAnimationData
{
    static constexpr u32 StaticBytesShift = 9;
    static constexpr u32 StaticBytesMask = 0x1FFC;

    AnimationDataInformation* information;
    const JointTrackSettings* settings;
    const f32* statics;
    const f32* current;
    const f32* next;
};
CHECK_SIZE(DynamicAnimationData, 0x14);

struct DynamicTrackReader
{
    u16 statics;
    u16 channels;
    const f32* staticValues;
    const f32* current;
    const f32* next;
};
CHECK_SIZE(DynamicTrackReader, 0x10);

constexpr f32 ShownAbove = 0.5f;

struct DynamicSceneryNode : GameNode
{
    static constexpr u32 ClassId = 0x1617;

    DynamicSceneryModel* model;
    u32 unused1C;
    u32 unused20;
    f32 time;
    DynamicAnimationData* animation;
    SceneryMeshes* meshes;

    void Destroy(u32 destroyFlags) RETAIL(FUN_002017c0);
    void SetOwner(InstanceContext* instance) RETAIL(FUN_002019a8);
    u32 Kind() RETAIL(GetNodeIndex_002017A8);
    u32 Update(TimeClock* clock) RETAIL(AnimateDynamicScenery);
    u32 GetClassId() RETAIL(FUN_002017b0);
    void SetModel(DynamicSceneryModel* model) RETAIL(FUN_001fe4d0);
    u32 Animate(f32 seconds) RETAIL_N32(DoDynamicSceneryAnimation);
    void PlaceMeshes() RETAIL(FUN_00201a18);
    u32 Draw(ChunkView* view) RETAIL(FUN_00201a60);
    u32 DrawCulled(ChunkView* view) RETAIL(FUN_00201a80);
};
CHECK_OFFSET(DynamicSceneryNode, model, 0x18);
CHECK_OFFSET(DynamicSceneryNode, time, 0x24);
CHECK_SIZE(DynamicSceneryNode, 0x30);

extern "C"
{
    extern const GccVTableEntry g_DynamicSceneryNodeVTable[] RETAIL(D_002FC430);
    extern u32 g_DynamicSceneryClockIndex RETAIL(G_DynamicSceneryClockIndex);

    ChunkDynamicScenery* ConstructDynamicScenery(ChunkDynamicScenery* scenery, ChunkData* chunk) RETAIL(FUN_00201aa0);
    void DestroyDynamicScenery(ChunkDynamicScenery* scenery, u32 destroyFlags) RETAIL(FUN_00201ad8);
    u32 LoadDynamicScenery(ChunkDynamicScenery* scenery, Stream* stream);
    s32* ReadTrackAngle(s32* angle, DynamicTrackReader* reader, f32 share) RETAIL_N32(GetDynamicSceneryRotationResult);
}

#pragma once

#include "common.h"
#include "game/math.h"
#include "game/reference.h"
#include "game/string.h"

struct ChunkData;
struct ChunkList;
struct ChunkShadows;
struct GameTimeController;

struct ChunkDataReference
{
    ChunkData* chunk;
    ReferenceBits bits;
};

union ChunkLinkFlags
{
    u32 value;
    struct
    {
        u32 visibility : 7;
        u32 keep : 7;
        u32 wallView : 2;
        u32 inList : 1;
        u32 hasLinkedData : 1;
        u32 linkedRm2Loaded : 1;
        u32 hasLoadWall : 1;
        u32 unused20 : 12;
    };
};
CHECK_SIZE(ChunkLinkFlags, 4);

struct ChunkLinkData
{
    enum Visibility : u32
    {
        VisibilityHidden = 0,
        VisibilityAlways = 1,
        VisibilityThroughWall = 2,
    };

    ChunkLinkFlags flags;
    ChunkData* linkedData;
    ChunkLinkData* next;
    ChunkLinkData* previous;
    Matrix4x4 objectMatrix;
    Matrix4x4 chunkMatrix;
    struct LoadWall* loadWall;
    u8 unused94[0xA0 - 0x94];
};
CHECK_OFFSET(ChunkLinkData, objectMatrix, 0x10);
CHECK_OFFSET(ChunkLinkData, loadWall, 0x90);
CHECK_SIZE(ChunkLinkData, 0xA0);

struct alignas(16) LoadWall
{
    Vector4 corners[4];
    Vector4 plane;
    Matrix4x4 edges;
};
CHECK_SIZE(LoadWall, 0x90);

union ReverbBits
{
    u32 value;
    struct
    {
        u32 type : 8;
        u32 unused8 : 1;
        u32 unused9 : 1;
        u32 unused10 : 22;
    };
};
CHECK_SIZE(ReverbBits, 4);

struct ReverbSettings
{
    static constexpr u8 NoReverb = 0xFF;

    ReverbBits bits;
    f32 delay;
    f32 feedback;
    f32 depth;
    u32 unused10;
    u32 unused14;
};
CHECK_SIZE(ReverbSettings, 0x18);

enum ChunkState : u32
{
    ChunkHidden = 0,
    ChunkShown = 1,
    ChunkReleasing = 2,
    ChunkReleased = 3,
};

union ChunkFlags
{
    u32 value;
    struct
    {
        u32 drawStamp : 16;
        u32 hasSky : 1;
        u32 hasLights : 1;
        u32 state : 4;
        u32 hasRoot : 1;
        u32 drawn : 1;
        u32 releasesInSteps : 1;
        u32 unused25 : 7;
    };
};
CHECK_SIZE(ChunkFlags, 4);

struct ChunkData
{
    enum Part : u32
    {
        PartAddHold = 0,
        PartDropHold = 1,
        PartCollision = 3,
        PartLights = 4,
        PartShadows = 5,
        PartParticles = 6,
        PartSceneryInstances = 8,
        PartScenery = 9,
        PartClocks = 10,
    };

    static constexpr u32 MostSoundBoxes = 7;
    static constexpr u32 InstanceCells = 0x301;
    static constexpr s32 NoParticles = -1;
    static constexpr s32 NoParticleView = -1;
    static constexpr s32 EveryKindStepped = -1;

    ChunkDataReference* self;
    u8 unused004[0xC];
    Matrix4x4 matrix;
    Matrix4x4 toScreen;
    Matrix4x4 drawMatrix;
    Matrix4x4 drawInverse;
    s32 particleView;
    u32 drawnFrame;
    u8 unused118[0x8];
    ChunkFlags flags;
    u32 holds;
    ChunkList* list;
    String name;
    String path;
    struct SceneryCell* scenery;
    ChunkData* next;
    ChunkData* previous;
    ChunkLinkData* links;
    struct TimeClock* clocks;
    s32 steppedKinds;
    struct ChunkInstances* instances;
    struct InstanceContext** instanceCells;
    struct ChunkRigidBodies* rigidBodies;
    ReverbSettings reverb;
    ReverbSettings boxReverb;
    struct SoundBox* soundBoxes[8];
    u32 soundBoxCount;
    struct CollisionData* collision;
    struct ChunkLights* lights;
    String unused1C4;
    u32 skyId;
    struct Sky* sky;
    struct ChunkWind* wind;
    struct ChunkShadows* shadows;
    s32 particles;
    struct ChunkDynamicScenery* dynamicScenery;
    u32 colourFilterPalette;
    u8 unusedByte;
    u8 unused1ED[3];

    static u32 AddSoundBox(ChunkData* chunk, struct SoundBox* box) RETAIL(FUN_001f25c0);
    u32 InSoundBox(const Vector4* point) RETAIL(FUN_001f25f8);
    static u32 AddInstance(ChunkData* chunk, struct InstanceContext* instance) RETAIL(FUN_001f20d0);
};
CHECK_SIZE(ChunkData, 0x1F0);

struct ChunkWind
{
    f32 seconds;
    f32 directionX;
    f32 directionZ;
    u32 unused0C;
    Vector4 sway[16];
};
CHECK_SIZE(ChunkWind, 0x110);
CHECK_OFFSET(ChunkData, toScreen, 0x50);
CHECK_OFFSET(ChunkData, drawInverse, 0xD0);
CHECK_OFFSET(ChunkData, flags, 0x120);
CHECK_OFFSET(ChunkData, path, 0x138);
CHECK_OFFSET(ChunkData, scenery, 0x144);
CHECK_OFFSET(ChunkData, steppedKinds, 0x158);
CHECK_OFFSET(ChunkData, rigidBodies, 0x164);
CHECK_OFFSET(ChunkData, collision, 0x1BC);
CHECK_OFFSET(ChunkData, unused1C4, 0x1C4);
CHECK_OFFSET(ChunkData, particles, 0x1E0);

extern "C"
{
    extern ChunkData* g_DrawnChunk RETAIL(G_UnkChunkData_);
    void TransformThroughLink(const ChunkLinkData* link, Matrix4x4* matrix, u32 whole) RETAIL(FUN_001ea138);
    void TransformVectorThroughLink(const ChunkLinkData* link, Vector4* vector, u32 whole) RETAIL(FUN_001ea1f0);
    void TransformRotationThroughLink(const ChunkLinkData* link, Vector4* rotation) RETAIL(FUN_001f01d0);
    ChunkLinkData* ConstructChunkLinkData(ChunkLinkData* link) RETAIL(FUN_001f00b8);
    void DestroyChunkLinkData(ChunkLinkData* link, u32 destroyFlags) RETAIL(FUN_001f00e0);
    void ReadChunkLinkData(ChunkLinkData* link, class Stream* reader) RETAIL(FUN_001f0260);
    LoadWall* LoadLoadWall(LoadWall* wall, class Stream* reader) RETAIL(LoadLoadWall);
    void ReadLoadWall(LoadWall* wall, class Stream* reader) RETAIL(FUN_001f1518);
    void BuildLoadWall(LoadWall* wall, const Vector4* corners) RETAIL(FUN_001ec470);
    LoadWall* LoadWallConstruct(LoadWall* wall) RETAIL(FUN_001f14c0);
    void LoadWallDestroy(LoadWall* wall, u32 destroyFlags) RETAIL(FUN_001f14f0);
    void WallMiddle(const Vector4* corners, Vector4* middle) RETAIL(FUN_001f1568);
    u32 LoadWallHolds(const LoadWall* wall, const Vector4* point) RETAIL(FUN_001ec858);
    void PortalPlanes(const LoadWall* wall, Vector4* planes, const Vector4* eye) RETAIL(FUN_001ec6c8);
    void SetChunkReverb(ChunkData* chunk, const void* arguments) RETAIL(FUN_001f2500);
    void SetChunkBoxReverb(ChunkData* chunk, const void* arguments) RETAIL(FUN_001f2560);
    ChunkLinkData* FindLinkTo(ChunkData* chunk, ChunkData* linked) RETAIL(FUN_001f2450);
    void UpdateChunkWind(ChunkWind* wind, struct GameTimeController* time) RETAIL(FUN_0019f5e0);
    void DestroyChunkWind(ChunkWind* wind, u32 destroyFlags) RETAIL(FUN_001a2430);
    ChunkData* ConstructChunkData(ChunkData* chunk, ChunkList* list, const char* path) RETAIL(CreateChunkData);
    void DestroyChunkData(ChunkData* chunk, u32 destroyFlags) RETAIL(FUN_001ecfc0);
    u32 ReleaseChunkData(ChunkData* chunk, bool unload, bool start, bool inSteps) RETAIL(FUN_001ee130);
    u32 StepChunkData(ChunkData* chunk, bool paused, GameTimeController* clock) RETAIL(FUN_001edbd8);
    void QueueChunkPartRelease(ChunkData* chunk, u32 part) RETAIL(FUN_001ecd30);
    void ReleaseChunkScenery(ChunkData* chunk, bool releaseInstances, bool destroy, bool inSteps) RETAIL(FUN_001ecc60);

    struct ChunkLights* ChunkDataLights(ChunkData* chunk) RETAIL(FUN_001f1b60);
    struct ChunkDynamicScenery* ChunkDataDynamicScenery(ChunkData* chunk) RETAIL(FUN_001f1bc8);
    struct ChunkInstances* ChunkDataInstances(ChunkData* chunk) RETAIL(FUN_001f1ca8);
    ChunkShadows* ChunkShadowsOf(ChunkData* chunk, s32 count) RETAIL(FUN_001f1cf0);
    void* ChunkDataCollision(ChunkData* chunk) RETAIL(FUN_001f1dc0);
    void DestroyChunkClocks(ChunkData* chunk) RETAIL(FUN_001f1b28);
    void DestroyChunkLights(ChunkData* chunk) RETAIL(FUN_001f1c10);
    void DestroyChunkDynamicScenery(ChunkData* chunk) RETAIL(FUN_001f1c70);
    void DestroyChunkShadows(ChunkData* chunk) RETAIL(FUN_001f1d40);
    void DestroyChunkParticles(ChunkData* chunk) RETAIL(FUN_001f1d78);
    void DestroyChunkCollision(ChunkData* chunk) RETAIL(FUN_001f1e08);
    void DestroyChunkDataRigidBodies(ChunkData* chunk) RETAIL(FUN_001f24c8);

    ChunkDataReference** AssignChunkData(ChunkDataReference** reference, ChunkData* chunk) RETAIL(FUN_00101248);
    void ReleaseChunkDataReference(ChunkDataReference** reference);

    ChunkList* GetChunkList() RETAIL(GetChunkListData_);
    void DestroyChunkList(ChunkList* list, u32 destroyFlags) RETAIL(FUN_001ec968);
    void UpdateChunks(ChunkList* list, bool paused, GameTimeController* clock) RETAIL(FUN_001ecae0);
    ChunkList* InitChunkList(ChunkList* list) RETAIL(InitChunkListData_);
    void ChunkListAdd(ChunkList* list, ChunkData* chunk) RETAIL(FUN_001f1648);
    void ChunkListRemove(ChunkList* list, ChunkData* removed) RETAIL(FUN_001f1678);
    ChunkData* FindChunkData(ChunkList* list, String* path) RETAIL(GetChunkData_);
    void ChunkDataLink(ChunkData* chunk, ChunkLinkData* link) RETAIL(FUN_001f18a0);
    void ChunkDataUnlink(ChunkData* chunk, ChunkLinkData* link) RETAIL(FUN_001f1908);
    void ChunkDataForgetLinksTo(ChunkData* chunk, ChunkData* gone) RETAIL(FUN_001f1a80);

    void ChunkListPushFront(ChunkData* chunk, ChunkData** head, s32 previous, s32 next) RETAIL(FUN_001f4198);
    void ChunkListTakeOut(ChunkData* chunk, ChunkData** head, s32 previous, s32 next) RETAIL(UnloadChunk_);
    void LinkListPushFrontData(ChunkLinkData* link, ChunkLinkData** head, s32 previous, s32 next) RETAIL(FUN_001f41d8);
    void LinkListRemoveData(ChunkLinkData* link, ChunkLinkData** head, s32 previous, s32 next) RETAIL(FUN_001f4218);
}

ChunkDataReference* AddChunkDataReference(ChunkData* chunk);

struct ChunkList
{
    ChunkData* first;
    ChunkDataReference* current;
};
CHECK_SIZE(ChunkList, 0x8);

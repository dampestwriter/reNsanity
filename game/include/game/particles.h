#pragma once

#include "abi.h"
#include "common.h"
#include "game/math.h"

class Stream;
struct ChunkData;

enum ParticleGenSort : u8
{
    GenSortBox = 0,
    GenSortBox2 = 1,
    GenSortRanges = 2,
    GenSortLine = 3,
    GenSortReuse = 4,
    GenSortRangesRandomLife = 5,
    GenSortRadial = 6,
    GenSortRadialRotor = 7,
    GenSortSpheroid = 8,
    GenSortBounce = 9,
    GenSortBounceXZ = 10,
    GenSortSphere = 11,
    GenSortStar = 12,
};

enum ParticleBlendMode : u8
{
    BlendAdditive = 0,
    BlendSubtractive = 1,
    BlendPageMaterial = 2,
    BlendCutout = 3,
    BlendDistortion = 7,
};

enum ParticleDrawList : u8
{
    DrawListParticles = 0,
    DrawListDistortion = 2,
};
constexpr u32 ParticleDrawListCount = 4;

constexpr u32 SystemEmitterSlots = 4;

struct ParticleKey
{
    f32 time;
    f32 value;
};
constexpr u32 ParticleCurveKeys = 8;

struct ParticleColourKey
{
    f32 time;
    f32 red;
    f32 green;
    f32 blue;
};
CHECK_SIZE(ParticleColourKey, 0x10);

constexpr u16 NoParticleSystem = 0xFFFF;

struct ParticleSystem
{
    char name[16];
    u8 unused10;
    u8 sectionSlot;
    s16 genRate;
    u16 maxParticles;
    u16 timingOffset;
    u16 onTime;
    u16 onTimeRandom;
    u16 offTime;
    u16 offTimeRandom;
    u8 genSort;
    u8 genCode;
    u8 blendMode;
    u8 unusedByte;
    f32 unusedFloat1;
    f32 cutOnRadius;
    f32 cutOffRadius;
    f32 drawCutOff;
    f32 unusedFloat5;
    f32 unusedFloat6;
    f32 velocity;
    f32 randomEmit[3];
    f32 randomStart[3];
    f32 startRandomScale[3];
    f32 startBase[3];
    f32 velocityRandomScale[3];
    f32 velocityBase[3];
    f32 gravity;
    f32 lifeTime;
    u16 textureFrameCount;
    u8 textureFrameStart;
    u8 textureFrameHold;
    f32 textureFrameRate;
    f32 jibberXFreq;
    f32 jibberXAmp;
    f32 jibberYFreq;
    f32 jibberYAmp;
    ParticleColourKey colourKeys[ParticleCurveKeys];
    ParticleKey alphaKeys[ParticleCurveKeys];
    f32 distortionX;
    f32 distortionY;
    f32 minSize;
    f32 maxSize;
    ParticleKey widthKeys[ParticleCurveKeys];
    ParticleKey heightKeys[ParticleCurveKeys];
    f32 minRotation;
    f32 maxRotation;
    ParticleKey rotationKeys[ParticleCurveKeys];
    ParticleKey unusedKeys1[ParticleCurveKeys];
    ParticleKey unusedKeys2[ParticleCurveKeys];
    f32 textureStartX;
    f32 textureStartY;
    f32 textureEndX;
    f32 textureEndY;
    u8* renderTable;
    ParticleKey collisionRadiusKeys[ParticleCurveKeys];
    u8 collisionSpheres;
    u8 drawList;
    s16 emitterSlots[SystemEmitterSlots];
    s16 ghosts;
    s16 starPoints;
    s16 pad322;
    f32 ghostSeparation;
    f32 rampTime;
    f32 starRadiusRatio;
    s32 texturePage;
    f32 scaleFactor;
    u8 unused338[8];
    f32 boundingExtents[4];
};
CHECK_OFFSET(ParticleSystem, genSort, 0x20);
CHECK_OFFSET(ParticleSystem, colourKeys, 0xA8);
CHECK_OFFSET(ParticleSystem, alphaKeys, 0x128);
CHECK_OFFSET(ParticleSystem, widthKeys, 0x178);
CHECK_OFFSET(ParticleSystem, rotationKeys, 0x200);
CHECK_OFFSET(ParticleSystem, textureStartX, 0x2C0);
CHECK_OFFSET(ParticleSystem, renderTable, 0x2D0);
CHECK_OFFSET(ParticleSystem, collisionSpheres, 0x314);
CHECK_OFFSET(ParticleSystem, ghosts, 0x31E);
CHECK_OFFSET(ParticleSystem, texturePage, 0x330);
CHECK_OFFSET(ParticleSystem, boundingExtents, 0x340);
CHECK_SIZE(ParticleSystem, 0x350);

struct ParticleEmitter
{
    f32 position[3];
    s32 system;
    s32 runtime;
    s16 gravityTilt;
    s16 gravityYaw;
    s16 emitTilt;
    s16 emitYaw;
    s16 emitRoll;
    s16 pad1E;
    s32 timingOffset;
    char name[16];
    s32 switchType;
    s32 switchId;
    f32 switchValue;
    s16 unusedShort;
    s16 bouncePlaneAngle;
    f32 planeOffset;
    f32 bounceFactor;
    s16 groupId;
    u8 sectionSlot;
    u8 pad4F;
};
CHECK_OFFSET(ParticleEmitter, name, 0x24);
CHECK_OFFSET(ParticleEmitter, bounceFactor, 0x48);
CHECK_SIZE(ParticleEmitter, 0x50);

struct CollisionSphere
{
    f32 velocity[3];
    f32 age;
};

constexpr s16 MaxEmitterBlocks = 32;
constexpr u32 EmitterCollisionSpheres = 8;

struct EmitterRuntime;
struct ParticleRecord;

using ParticleGenerator = ParticleRecord* (*)(EmitterRuntime* runtime, ParticleSystem* system);
using ParticleVelocityRule = void (*)(EmitterRuntime* runtime, ParticleSystem* system, ParticleRecord* record);

struct EmitterRuntime
{
    enum State : s16
    {
        StateLoose = -1,
        StateKeptFrom = 100,
        StateOfChunk = 0x65,
    };

    enum CameraSwitch : u8
    {
        CameraNeverOn = 0,
        CameraByDistance = 1,
        CameraAlwaysOn = 2,
    };

    u8* blocks[MaxEmitterBlocks];
    Matrix4x4 gravityMatrix;
    Matrix4x4 emitMatrix;
    s16 blockCount;
    s16 system;
    s16 enabled;
    s16 capacity;
    s16 unused108;
    s16 nextSlot;
    s16 blocksWanted;
    s16 maxParticles;
    f32 position[3];
    f32 startOffset[3];
    f32 velocityOffset[3];
    ParticleGenerator generator;
    ParticleVelocityRule velocityRule;
    EmitterRuntime* next;
    EmitterRuntime* previous;
    s16 rotorYaw;
    s16 rotorTilt;
    u32 cyclesLeft;
    s16 onTimeLeft;
    s16 phase;
    CollisionSphere spheres[EmitterCollisionSpheres];
    s16 nextSphere;
    s16 sphereCountdown;
    s16 unusedShort;
    s16 bouncePlaneAngle;
    f32 planeOffset;
    f32 bounceFactor;
    s16 state;
    u8 cameraSwitch;
    u8 listsDraws;
    u8 keepsEmitTranslation;
    u8 unused1E5[3];
    ChunkData* chunk;
    f32 cameraDistance;
    f32 creationTime;
    u8 unused1F4[0x200 - 0x1F4];
};
CHECK_OFFSET(EmitterRuntime, gravityMatrix, 0x80);
CHECK_OFFSET(EmitterRuntime, blockCount, 0x100);
CHECK_OFFSET(EmitterRuntime, maxParticles, 0x10E);
CHECK_OFFSET(EmitterRuntime, generator, 0x134);
CHECK_OFFSET(EmitterRuntime, next, 0x13C);
CHECK_OFFSET(EmitterRuntime, phase, 0x14E);
CHECK_OFFSET(EmitterRuntime, spheres, 0x150);
CHECK_OFFSET(EmitterRuntime, nextSphere, 0x1D0);
CHECK_OFFSET(EmitterRuntime, bounceFactor, 0x1DC);
CHECK_OFFSET(EmitterRuntime, keepsEmitTranslation, 0x1E4);
CHECK_OFFSET(EmitterRuntime, chunk, 0x1E8);
CHECK_SIZE(EmitterRuntime, 0x200);

constexpr u32 ParticleWheelFrames = 32;

struct ParticleEvent
{
    enum Kind : s32
    {
        DropParticleDraw = 0,
        BlockTaken = 1,
        EndParticleChain = 2,
        FreeParticleBlock = 3,
        PlaneBounce = 5,
        WallBounce = 6,
        DropHexagonDraw = 7,
        FreeHexagonBlock = 8,
        EndHexagonChain = 9,
    };

    u8* block;
    s32 delay;
    s32 kind;
    EmitterRuntime* runtime;
    ParticleEvent* next;
    s32 record;
    f32 time;
    s16 system;
    s16 unused1E;
    s16 planeAngle;
    s16 pad22;
    f32 planeOffset;
    f32 bounceFactor;
};
CHECK_OFFSET(ParticleEvent, record, 0x14);
CHECK_OFFSET(ParticleEvent, planeAngle, 0x20);
CHECK_SIZE(ParticleEvent, 0x2C);

struct ParticleDrawEntry
{
    u8* block;
    ParticleSystem* system;
    EmitterRuntime* owner;
    u32 unused0C;
    Matrix4x4 matrix;
    f32 position[3];
    ParticleDrawEntry* previous;
    ParticleDrawEntry* next;
    ChunkData* chunk;
    s16 texturePage;
    u8 keepsEmitTranslation;
    u8 unused6B[5];
};
CHECK_OFFSET(ParticleDrawEntry, matrix, 0x10);
CHECK_OFFSET(ParticleDrawEntry, previous, 0x5C);
CHECK_OFFSET(ParticleDrawEntry, chunk, 0x64);
CHECK_SIZE(ParticleDrawEntry, 0x70);

struct ParticleRecord
{
    f32 start[3];
    f32 spawnTime;
    f32 velocity[3];
    f32 lifeScale;
};
CHECK_SIZE(ParticleRecord, 0x20);
constexpr u32 ParticleBlockHeader = 0x20;

constexpr u32 MaxParticleSystems = 300;
constexpr u32 MaxParticleEmitters = 0x300;
constexpr u32 MaxEmitterRuntimes = 0x180;
constexpr u32 ParticleSectionSlots = 16;
enum ParticleSectionKind : s8
{
    SectionDefault = 0,
    SectionLevel = 1,
};
constexpr s8 DefaultParticleSlot = 0;
constexpr s8 FirstLevelParticleSlot = 2;
constexpr s32 EmitterNotMade = 99999;

struct ParticlePage
{
    u32 textureId;
    u32 materialId;
    struct MaterialResource* material;
    struct Material* materials[4];
};
CHECK_SIZE(ParticlePage, 0x1C);
constexpr u32 ParticlePageCount = 3;

extern "C"
{
    extern ParticleSystem g_ParticleSystems[MaxParticleSystems] RETAIL(D_00332540);
    extern ParticleSystem* g_LoadedParticleSystems[MaxParticleSystems] RETAIL(G_NullParticlePtr);
    extern s32 g_LoadedParticleSystemCount RETAIL(G_ParticlesAmountLoaded_);
    extern ParticleEmitter g_ParticleEmitters[MaxParticleEmitters] RETAIL(D_003A1520);
    extern s32 g_ParticleEmitterCount RETAIL(G_ParticleInstancesAmount_);
    extern s32 g_UnfoundParticleSystems RETAIL(D_00309C9C);
    extern EmitterRuntime g_EmitterRuntimes[MaxEmitterRuntimes] RETAIL(ParticleEmitterRuntimes);
    extern s32 g_ParticleSlotsUsed[ParticleSectionSlots] RETAIL(D_003A14A0);
    extern ChunkData* g_ParticleSlotChunks[ParticleSectionSlots] RETAIL(D_003B0520);
    extern Stream* g_ParticleReader RETAIL(G_ParticleBinReader);
    extern u8 g_ParticleReaderSet RETAIL(D_00309BC0);
    extern Stream* g_ParticleCopyStream RETAIL(D_00309BB4);
    extern Stream* g_ParticleOtherStream RETAIL(D_00309BB8);
    extern s32 g_ParticleSectionFile RETAIL(D_0030A800);

    void ReadParticleBytes(void* buffer, u32 size) RETAIL(ReadBytesIntoMemWithGlobalBinReader);
    f32 ReadParticleFloat() RETAIL(ReadFloatFromGlobalBinReader);
    u32 ReadParticleWord() RETAIL(ReadUIntFromGlobalBinReader);
    s32 ReadParticleHalf() RETAIL(ReadUShortFromGlobalBinReader);
    s32 ReadParticleByte() RETAIL(ReadByteFromGlobalBinReader);
    u32 SetParticleReader(Stream* stream) RETAIL(SetParticleDataBinReader);

    void ReadParticleSystem(ParticleSystem* system, s32 version, s32 kind) RETAIL(ReadParticleSystem);
    void ComputeParticleMaxCount(ParticleSystem* system) RETAIL(ComputeParticleMaxCount);
    void ComputeParticleBoundingExtents(ParticleSystem* system) RETAIL(ComputeParticleBoundingExtents);
    s32 ReadParticleSection(s8 kind, ChunkData* chunk) RETAIL(ReadMainParticleSection);
    extern f32 g_ParticleTime RETAIL(ParticleTime);
    extern s32 g_ParticleFrameCounter RETAIL(ParticleFrameCounter);
    extern f32 g_ParticleFrameDelta RETAIL(ParticleFrameDelta);
    extern s32 g_ParticlesSetUp RETAIL(D_00309C70);
    extern s32 g_ParticleBlockCount RETAIL(D_00309C68);
    extern s32 g_HexagonBlockCount RETAIL(D_00309C6C);
    extern ParticleEvent* g_ParticleEvents RETAIL(D_0030A858);
    extern ParticleEvent** g_ParticleEventPool RETAIL(D_0030A874);
    extern s32 g_ParticleEventPoolTop RETAIL(D_0030A878);
    extern ParticleEvent* g_ParticleEventWheel[ParticleWheelFrames] RETAIL(ParticleEventWheel);
    extern s32 g_ParticleEventWheelIndex RETAIL(ParticleEventWheelIndex);
    extern ParticleDrawEntry* g_ParticleDrawLists[ParticleDrawListCount] RETAIL(ParticleDrawLists);
    extern u8** g_ParticleBlocks RETAIL(D_0030A860);
    extern u8** g_HexagonBlocks RETAIL(D_0030A864);
    extern ParticleDrawEntry* g_ParticleDrawEntries RETAIL(D_0030A880);
    extern s32 g_UsedParticleBlocks RETAIL(D_0030A868);
    extern s32 g_UsedHexagonBlocks RETAIL(D_0030A86C);
    extern s16 g_FreeEmitterRuntimes[MaxEmitterRuntimes] RETAIL(D_003A1110);
    extern s32 g_TakenEmitterRuntimes RETAIL(D_0030A870);
    extern EmitterRuntime* g_ParticleEmitterWheel[ParticleWheelFrames] RETAIL(ParticleEmitterWheel);
    extern s32 g_ParticleEmitterWheelIndex RETAIL(ParticleEmitterWheelIndex);
    extern struct Material g_DistortionMaterial RETAIL(D_00370758);
    void InitParticleSystemsForLevel(s32 blocks) RETAIL(InitParticleSystemsForLevel);
    void InitParticleBlocks(s32 blocks) RETAIL(FUN_001b3e48);
    extern s32 g_ParticleSlotsMade[ParticleSectionSlots] RETAIL(D_003A14E0);
    extern u8* g_RenderTablePool[] RETAIL(D_003A07D0);
    extern s32 g_RenderTablePoolTop RETAIL(D_0030A84C);
    void CreateLoadedParticleEmitters(s8 slot) RETAIL(CreateLoadedParticleEmitters);
    void UnloadParticleSection(s8 slot) RETAIL(UnloadParticleSection);
    void CreateParticleEmitter(f32 x, f32 y, f32 z, s32* runtime, s32 system, ChunkData* chunk) RETAIL_N32(CreateParticleEmitter);
    void SetParticleEmitterTiming(s32 runtime, s32 timingOffset) RETAIL(SetParticleEmitterTiming);
    void ReleaseParticleEmitter(s32* runtime) RETAIL(ReleaseParticleEmitter);
    void FreeParticleEmitterBlocks(s32* runtime) RETAIL(FreeParticleEmitterBlocks);
    void ForgetParticleSystemDraws(ParticleSystem* system) RETAIL(FUN_001b58a8);
    s16 AllocParticleEmitterSlot() RETAIL(AllocParticleEmitterSlot);
    void DropEmitterBlocks(s32* runtime) RETAIL(FUN_001b5400);
    EmitterRuntime** FindEmitterInWheel(EmitterRuntime* runtime) RETAIL(FUN_001b9f70);
    void UnlinkEmitter(EmitterRuntime* runtime, EmitterRuntime** slot) RETAIL(FUN_001b9fd8);
    void SetEmitterChunk(s32 runtime, ChunkData* chunk) RETAIL(FUN_001b9f40);
    void SetEmitterGravity(s32 runtime, const Matrix4x4* matrix) RETAIL(FUN_001b9e48);
    void SetEmitterEmission(s32 runtime, const Matrix4x4* matrix) RETAIL(FUN_001b9ec0);
    void AppendParticleEvent(ParticleEvent* event, ParticleEvent** list) RETAIL(FUN_001b9df8);
    void StartParticleEmitter(s32* runtime, s32 system, const f32* position, u32 cycles, ChunkData* chunk) RETAIL(FUN_001ba018);
    void UpdateParticleEmitterTiming() RETAIL(UpdateParticleEmitterTiming);
    void RescheduleParticleEmitters() RETAIL(RescheduleParticleEmitters);
    void ProcessParticleBlockEvents() RETAIL(ProcessParticleBlockEvents);
    extern ParticleSystem* g_CollidingSystems[] RETAIL(D_003A0C90);
    extern EmitterRuntime* g_CollidingRuntimes[] RETAIL(D_003A0E90);
    extern s32 g_CollidingCount RETAIL(D_0030A854);
    extern Vector4 g_CollisionSphereCentre RETAIL(D_003A0C80);
    void UpdateParticleCollisionSpheres() RETAIL(UpdateParticleCollisionSpheres);
    s32 TestParticleCollisionSpheres(const f32* point, f32 radius, f32 verticalScale) RETAIL_N32(TestParticleCollisionSpheres);
    s32 TestParticleCollision(const f32* point, f32 radius) RETAIL_N32(FUN_001ba148);
    struct ParticleViews
    {
        static constexpr u32 MostChunks = 18;

        s32 count;
        u32 frame;
        ChunkData* chunks[MostChunks];
    };
    extern s32 g_ParticlesOn RETAIL(D_00309C58);
    s32 GenerateParticles(ParticleViews* views) RETAIL(GenerateParticles);
    s32 DrawParticleList(s32 frozen, s32 list, ParticleViews* views) RETAIL(DrawParticleList);
    extern s32 g_ParticleModeCount RETAIL(D_00309C88);
    extern const s32 g_ParticleModeOrder[4] RETAIL(D_002E78E8);
    extern s32 g_DistortionModeCount RETAIL(D_00309C94);
    extern const s32 g_DistortionModeOrder[1] RETAIL(D_00309C90);
    extern ParticlePage g_ParticlePages[ParticlePageCount] RETAIL(D_00370700);
    struct Material* ParticlePageMaterial(u32 page) RETAIL(FUN_001b9d38);
    void ReadParticlePageAt(u32 page, Stream* stream) RETAIL(FUN_001b9d00);
    void LoadParticlePages(const char* name, s32 blocks) RETAIL(FUN_001b9d58);
    s32 LoadParticles(const char* name) RETAIL(LoadParticles_);
    s32 SetUpDefaultParticles() RETAIL(FUN_0025cf88);
    void ReadParticleData(class Rm2Reader* reader, Stream* stream) RETAIL(ReadParticleData);
    void ParticlesStaticInit() RETAIL(FUN_001ba330);
    void UpdateAndDrawParticles(s32 frozen, f32 delta) RETAIL_N32(UpdateAndDrawParticles);
    extern const ParticleGenerator g_ParticleGenerators[] RETAIL(ParticleGeneratorTable);
    extern const ParticleVelocityRule g_ParticleVelocityRules[] RETAIL(ParticleGenCodeTable);
    extern u64 g_ParticleRandom RETAIL(ParticleRandomSeed);
    void BuildParticleRenderTable(ParticleSystem* system) RETAIL(BuildParticleRenderTable);
    ParticleRecord* GenParticle_Box(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_Box);
    ParticleRecord* GenParticle_Box2(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_Box2);
    ParticleRecord* GenParticle_Radial(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_Radial);
    ParticleRecord* GenParticle_RadialRotor(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_RadialRotor);
    ParticleRecord* GenParticle_Spheroid(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_Spheroid);
    ParticleRecord* GenParticle_Bounce(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_Bounce);
    ParticleRecord* GenParticle_Ranges(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_Ranges);
    ParticleRecord* GenParticle_RangesRandomLife(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_RangesRandomLife);
    ParticleRecord* GenParticle_Line(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_Line);
    ParticleRecord* GenParticle_Reuse(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_Reuse);
    ParticleRecord* GenParticle_BounceXZ(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_BounceXZ);
    ParticleRecord* GenParticle_Star(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_Star);
    ParticleRecord* GenParticle_Sphere(EmitterRuntime* runtime, ParticleSystem* system) RETAIL(GenParticle_Sphere);
    void GenCode1_VelocityXZ2xStart(EmitterRuntime* runtime, ParticleSystem* system, ParticleRecord* record) RETAIL(GenCode1_VelocityXZ2xStart);
    void GenCode2_VelocityXZMinusStart(EmitterRuntime* runtime, ParticleSystem* system, ParticleRecord* record) RETAIL(GenCode2_VelocityXZMinusStart);
    void GenCode3_VelocityXZ4xStart(EmitterRuntime* runtime, ParticleSystem* system, ParticleRecord* record) RETAIL(GenCode3_VelocityXZ4xStart);
    void GenCode4_VelocityXZ16xStart(EmitterRuntime* runtime, ParticleSystem* system, ParticleRecord* record) RETAIL(GenCode4_VelocityXZ16xStart);
    void GenCode5_PullInRandomLife(EmitterRuntime* runtime, ParticleSystem* system, ParticleRecord* record) RETAIL(GenCode5_PullInRandomLife);
    void GenCode6_Velocity5_4xStart(EmitterRuntime* runtime, ParticleSystem* system, ParticleRecord* record) RETAIL(GenCode6_Velocity5_4xStart);
    void AllocParticleEmitterBlocks(EmitterRuntime* runtime) RETAIL(AllocParticleEmitterBlocks);
    void InitParticles(s32 initialise, s32 priority) RETAIL(FUN_001b95b8);
    void KillParticles() RETAIL(FUN_001ba240);
    void UnloadAllParticleSections() RETAIL(FUN_001ba170);
    void ResetParticleEmitters() RETAIL(FUN_001ba1d0);
    void KeepEmitterTranslation(s32 runtime) RETAIL(FUN_001ba0c8);
    void AbandonParticleSection() RETAIL(FUN_0019b170);
    s32 FindParticleSystem(const char* name, s8 slot) RETAIL(GetLoadedParticleIndexByName);
}

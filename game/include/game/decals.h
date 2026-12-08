#pragma once

#include "abi.h"
#include "common.h"
#include "game/math.h"
#include "game/particles.h"

class Stream;
struct ChunkData;
struct Material;

struct DecalFrame
{
    s16 normal[3];
    s16 unused06;
    s16 direction[3];
    s16 unused0E;
};
CHECK_SIZE(DecalFrame, 0x10);

union DecalLife
{
    u32 value;
    struct
    {
        u32 flags : 6;
        s32 frames : 26;
    };
};
CHECK_SIZE(DecalLife, 4);

struct alignas(16) DecalPlace
{
    f32 x;
    f32 y;
    f32 z;
    union
    {
        DecalLife life;
        f32 w;
    };
};
CHECK_SIZE(DecalPlace, 0x10);

struct DecalBlock
{
    static constexpr u32 MostDecals = 32;

    s16 count;
    s16 key;
    s16 index;
    s16 unused06;
    DecalBlock* next;
    DecalBlock* drawNext;
    DecalFrame frames[MostDecals];
    s8 variants[MostDecals];
    u32 placesUnpack[4];
    DecalPlace places[MostDecals];
    u32 sizesUnpack[4];
    s16 sizes[MostDecals][4];
    s16 moreSizes[MostDecals][4];
    u32 coloursUnpack[4];
    u32 colours[MostDecals];
    u32 start[4];
};
CHECK_OFFSET(DecalBlock, variants, 0x210);
CHECK_OFFSET(DecalBlock, places, 0x240);
CHECK_OFFSET(DecalBlock, sizes, 0x450);
CHECK_OFFSET(DecalBlock, colours, 0x660);
CHECK_SIZE(DecalBlock, 0x6F0);

struct DecalVariant
{
    f32 colours[4][4];
    f32 sizes[4][4];
};
CHECK_SIZE(DecalVariant, 0x80);

struct DecalType
{
    static constexpr u32 MostVariants = 15;

    u32 tag[4];
    DecalVariant variants[MostVariants];
    s32 variantCount;
    u8 names[0x890 - 0x794];
};
CHECK_OFFSET(DecalType, variantCount, 0x790);
CHECK_SIZE(DecalType, 0x890);

struct alignas(16) DecalUvPacket
{
    u64 gifTag;
    u32 gifRegisters[2];
    Vector4 rectangles[0x40];
};
CHECK_SIZE(DecalUvPacket, 0x410);

constexpr f32 FootprintLift = Rounded(0.09);

struct DecalData
{
    static constexpr u32 BlockCount = 32;
    static constexpr u32 MostTypes = 16;
    static constexpr u32 KeyCount = 4;

    DecalBlock blocks[BlockCount];
    ParticlePage page;
    u32 unusedDE1C;
    DecalUvPacket uvPacket;
    u32 typeCount;
    u32 unusedE234[3];
    DecalType* types[MostTypes];
    DecalBlock* typeBlocks[MostTypes];
    s16 freeBlock;
    s16 nextFree[BlockCount];
    s16 unusedE302;
    DecalBlock* drawLists[KeyCount];
    ChunkData* chunk;
    s32 count;
    u32 unusedE31C;
};
CHECK_OFFSET(DecalData, page, 0xDE00);
CHECK_OFFSET(DecalData, uvPacket, 0xDE20);
CHECK_OFFSET(DecalData, typeCount, 0xE230);
CHECK_OFFSET(DecalData, types, 0xE240);
CHECK_OFFSET(DecalData, freeBlock, 0xE2C0);
CHECK_OFFSET(DecalData, drawLists, 0xE304);
CHECK_OFFSET(DecalData, count, 0xE318);
CHECK_SIZE(DecalData, 0xE320);

struct DecalDescriptor
{
    Vector4 place;
    Vector4 normal;
    Vector4 direction;
    s32 variant;
    s32 type;
    s32 flags;
    s32 key;
    ChunkData* chunk;
    u32 unused44[3];
};
CHECK_OFFSET(DecalDescriptor, chunk, 0x40);

extern "C"
{
    extern DecalData g_DecalData RETAIL(G_DefaultParticleData__3240a0);
    extern u32 g_DecalUnusedInt RETAIL(DecalUnusedInt);
    void InitDecalPool(DecalData* decals) RETAIL(InitDecalPool);
    void ClearDecalBlock(DecalBlock* block) RETAIL(FUN_001b9830);
    DecalBlock* AllocDecalBlock(DecalData* decals, s16 key, s16 type) RETAIL(AllocDecalBlock);
    void FreeDecalBlock(DecalData* decals, DecalBlock* block) RETAIL(FreeDecalBlock);
    void ResetDecalPool(DecalData* decals) RETAIL(ResetDecalPool);
    void ClearDecals(DecalData* decals) RETAIL(FUN_001ae810);
    void ReadDecalData(DecalData* decals, Stream* stream) RETAIL(ReadDecalData);
    void ReadDecalPage(DecalData* decals, Stream* stream) RETAIL(FUN_001b9a08);
    void LoadDecals(DecalData* decals, const char* path) RETAIL(FUN_001b9958);
    void SetDefaultDecalTypes(DecalData* decals) RETAIL(FUN_001b98d8);
    void OrthonormalizeDecalFrame(DecalDescriptor* decal) RETAIL(OrthonormalizeDecalFrame);
    void SetDecalFrame(DecalDescriptor* decal, DecalBlock* block, s32 slot) RETAIL(SetDecalFrame);
    void AddDecal(DecalData* decals, DecalDescriptor* decal) RETAIL(AddDecal);
    void AddDecalFromDescriptor(const Matrix4x4* frame, ChunkData* chunk) RETAIL(AddDecalFromDescriptor);
    ChunkData* CameraChunk() RETAIL(FUN_001b9870);
    s32 UploadDecalCameraToVU0(DecalData* decals) RETAIL(UploadDecalCameraToVU0);
    s32 UpdateDecalsVU0(DecalData* decals, f32 delta) RETAIL_N32(UpdateDecalsVU0);
}

#pragma once

#include "abi.h"
#include "common.h"

struct Matrix4x4;
struct Vector2;
struct Vector4;
struct Box;
struct ChunkView;
struct RenderView;
struct Material;
struct DecalData;
struct DecalType;
struct DecalBlock;
struct DecalUvPacket;
struct RigidModel;
struct Skin;
struct BlendSkin;
struct ScreenModel;
struct GameTexture;
struct MaterialResource;
struct RigidModelData;
struct Lod;
struct Sky;
class Stream;
struct ParticlePage;
struct TimeClock;
struct RenderTargetDescription;
struct Renderer;
class Font;

namespace Platform::Graphics
{
void ResetPath();
void WaitVSync();
bool IsPalDisplay();
void WaitIdle();

void StartRenderer(s32 height, bool pal);
void FinishRendererStart();
void MoveDisplay(const Vector2* offset);
u32 DisplaySettingCount();
void DisplaySettingLabel(u32 setting, char* out, u32 size);
u32 DisplaySettingChoices(u32 setting);
void DisplaySettingChoiceLabel(u32 setting, u32 choice, char* out, u32 size);
u32 DisplaySettingValue(u32 setting);
void SetDisplaySetting(u32 setting, u32 choice);
void QueuePlatformTexts(Renderer* renderer, Font* font);
void StepAnimations(const TimeClock* clock);
void SetUpRenderTarget(RenderTargetDescription* target) RETAIL(FUN_0019f720);

void Present(const void* commands);
void PresentFromInterrupt(const void* commands);
void WaitSent();

void ResetBuckets(bool movie);
void SubmitBuckets(bool fromInterrupt);
void* AllocFrameMemory(u32 count, u32 size);
void FinishFrame();
void FinishScene(bool effects);

struct FrameStart
{
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 screenWidth;
    s32 screenHeight;
    u8 red;
    u8 green;
    u8 blue;
    bool clearColor;
    bool clearDepth;
};
void StartFrame(const FrameStart& frame);
enum HelperPrograms : u32
{
    StandardPrograms = 1,
    CullingPrograms = 2,
    DecalPrograms = 3,
};
void UseHelperPrograms(u32 set, bool wait);

Material* MakeFlatMaterial();
Material* FlatMaterial();

constexpr u32 MaterialStorage = 0x70;
void ConstructMaterial(Material* material);
void DestroyMaterial(Material* material);
void* MakeParticleMaterial(Material* material);
void MakeDistortionMaterial(Material* material);
void ChainParticleBlocks(u8* const* blocks, s32 count);
void EndParticleBlock(u8* block);
constexpr u32 ParticleBlockBytes = 0x430;
constexpr u32 HexagonBlockBytes = 0x1B0;
constexpr u32 ParticleRenderTableBytes = 0x890;
void InitParticleBlock(u8* block, bool hexagons);
void InitParticleRenderTable(u8* table);
constexpr u32 ParticleRenderSteps = 64;
struct ParticleLook
{
    f32 gravity;
    s32 texture[4];
    bool hexagons;
    f32 hexagonCorners[12];
    struct Step
    {
        f32 shape[6];
        u8 colour[4];
    } steps[ParticleRenderSteps];
};
void InitParticleGraphics();
void WriteParticleRenderTable(u8* table, const ParticleLook& look);
void DrawParticleBlock(u8* block, u8* table, const Matrix4x4* matrix, Material* material, f32 time);
void DrawDistortionBlock(u8* block, u8* table, const Matrix4x4* matrix, Material* material, f32 time, f32 distortionX, f32 distortionY);
void LoadDecalView(const Matrix4x4* chunkMatrices, const Matrix4x4* fromChunk);
void LoadDecalType(DecalType* type);
void DrawDecals(DecalData* decals);
void InitDecalBlock(DecalBlock* block);
void InitDecalUvPacket(DecalUvPacket* packet);
struct DecalLook
{
    f32 place[4];
    u8 colour[4];
    s16 sizes[4];
    s16 moreSizes[4];
};
void AgeDecal(const f32* place, const s32* frame, s32 variant, DecalLook* look);
void SetViewFrustum(f32 near, f32 far, f32 aspect, const s32* fieldOfView) RETAIL_N32(FUN_001ef410);
void LoadChunkPlanes(const Matrix4x4* place);
void LoadPortalPlanes(const Matrix4x4* place, const Vector4* portal);
void LoadCullingView(const Matrix4x4* toClip, const Matrix4x4* toScreen, const Vector4* camera);
void CullLoadLink(const Matrix4x4* chunk, const Matrix4x4* object);
void CullLoadModel(const Matrix4x4* model);
void CullTestBox(const Vector4* corners);
void CullTestBoxAt(const Box* box, const Matrix4x4* model);
struct CullOutcome
{
    u32 outside;
    u32 clipped;
    s32 distance;
};
CullOutcome CullResult();
void CullMatrices(Matrix4x4* clipped, Matrix4x4* toScreen);
void ClipBox(const Matrix4x4* view, const Box* box, u32* flags) RETAIL(FUN_00201d0c);
const Vector4* ViewPlanes();
void ClipBoxAt(const Matrix4x4* view, const Box* box, u32* flags, const Matrix4x4* model) RETAIL(FUN_00201c68);
void DrawPlacedModel(RigidModel* model, ChunkView* view, const Matrix4x4* world);
RigidModel* LodModelAt(Lod* lod, u32 distance);
s32 LoadParticleView(const Matrix4x4* matrices, s32 index);

void SetFontPage(Material* material, u32 page);

struct Rectangle
{
    f32 x;
    f32 y;
    f32 width;
    f32 height;
};

void DrawSprite(Material* material, u32 colour, const Rectangle& place, const Rectangle& texture);
void DrawTurnedSprite(Material* material, u32 colour, const Vector2* corners, const Rectangle& texture);
void DrawStrip(Material* material, u32 count, const Vector2* places, const u32* colours);

struct ModelLights
{
    const Vector4* directions;
    const Vector4* colours;
    const Vector4* ambient;
};

void DrawRigidModel(RigidModel* model, const Matrix4x4* matrix, const ModelLights& lights, u32 mode);
void DrawSkin(Skin* skin, const Matrix4x4* joints, u32 jointCount, const Matrix4x4* matrix, const ModelLights& lights, u32 mode);
void DrawBlendSkin(BlendSkin* skin, const Matrix4x4* joints, u32 jointCount, const Matrix4x4* matrix, const ModelLights& lights,
                   const f32* weights, const s32* shapes, s32 shapeCount, u32 mode);
void SetUpShadowPass();
void BeginShadows();
void EndShadows();
void DrawShadowMesh(RigidModel* mesh, const Matrix4x4* toScreen, const Matrix4x4* toCamera, const Matrix4x4* world);
void BeginScreenModel();
void SetScreenModelMaterial(Material* material);
void SetScreenModelColour(u32 colour);
void AddScreenModelVertex(const Vector4* place);
ScreenModel* EndScreenModel();
void DeleteScreenModel(ScreenModel* model);
void DrawScreenModel(ScreenModel* model, const Matrix4x4* toScreen, const Matrix4x4* toClip, const Vector4* clip);
Material* MakeSkidMaterial(bool subtracting);
void RestartAnimations(RigidModel* model);
void RestartAnimations(Skin* skin);
void RestartAnimations(BlendSkin* skin);
MaterialResource* FirstMaterial(const RigidModel* model);

GameTexture* NewTexture(u32 id);
void DeleteTexture(GameTexture* texture);
void ReadTexture(GameTexture* texture, Stream* stream);
MaterialResource* NewMaterial(u32 id);
void DeleteMaterial(MaterialResource* material);
void ReadMaterial(MaterialResource* material, Stream* stream);
RigidModelData* NewModel(u32 id);
void DeleteModel(RigidModelData* model);
void ReadModel(RigidModelData* model, Stream* stream);
RigidModel* NewRigidModel(u32 id);
void DeleteRigidModel(RigidModel* model);
void ReadRigidModel(RigidModel* model, Stream* stream);
Skin* NewSkin(u32 id);
void DeleteSkin(Skin* skin);
void ReadSkin(Skin* skin, Stream* stream);
BlendSkin* NewBlendSkin(u32 id);
void DeleteBlendSkin(BlendSkin* skin);
void ReadBlendSkin(BlendSkin* skin, Stream* stream);
RigidModel* NewMesh(u32 id);
void DeleteMesh(RigidModel* mesh);
void ReadMesh(RigidModel* mesh, Stream* stream);
Lod* NewLod(u32 id);
void DeleteLod(Lod* lod);
void ReadLod(Lod* lod, Stream* stream);
Sky* NewSky(u32 id);
void DeleteSky(Sky* sky);
void ReadSky(Sky* sky, Stream* stream);
void DrawChunkSky(Sky* sky, RenderView* view);

void LoadParticlePage(ParticlePage* page, const char* path, bool decals);
void ReadParticlePage(ParticlePage* page, Stream* stream, bool decals);
}

#pragma once

#include "abi.h"
#include "common.h"
#include "game/math.h"
#include "game/reference.h"

struct CameraLensNode;
struct RenderTargetDescription;

struct RenderView
{
    Matrix4x4 projection;
    Matrix4x4 toCamera;
    Matrix4x4 toClip;
    Matrix4x4 toScreen;
    Matrix4x4 cameraToScreen;
    Vector4 clip;
    Vector4 forward;
    Reference* cameraObject;
    f32 inverseAspect;
    u8 unused168[0x170 - 0x168];

    static RenderView* Construct(RenderView* view) RETAIL(FUN_0026ef30);
    void SetProjection(CameraLensNode* lens) RETAIL(FUN_0026efa8);
    void Update(f32 aspect) RETAIL_N32(FUN_0026f0c8);
    void MakeMatrices(const RenderTargetDescription* target) RETAIL(FUN_0027b640);
};
CHECK_OFFSET(RenderView, clip, 0x140);
CHECK_OFFSET(RenderView, cameraObject, 0x160);
CHECK_SIZE(RenderView, 0x170);

extern "C"
{
    extern RenderView* g_RenderView RETAIL(G_RendRel);
    extern RenderTargetDescription* g_RenderTarget RETAIL(G_FontRendererRel);
    struct InstanceContext* CameraInstance() RETAIL(FUN_002098a0);
    extern f32 g_GuardBandX RETAIL(D_0030A1D4);
    extern f32 g_GuardBandY RETAIL(D_0030A1D8);
}

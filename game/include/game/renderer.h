#pragma once

#include "common.h"

struct Renderer;
struct RenderTargetDescription;
struct RenderView;
struct Vector2;

constexpr f32 NarrowAspect = 0x1.555556p+0f;
constexpr f32 WideAspect = 0x1.C71C72p+0f;

extern "C"
{
    extern u8 g_FrameChain[] RETAIL(G_MainGifDmaTag);
    extern u8 g_RenderBuffer RETAIL(D_00309BCC);
    void PresentMovieFrame() RETAIL(FUN_001a0448);

    extern u32 g_DisplayWidth RETAIL(G_HorizontalResolution);
    extern u32 g_DisplayHeight RETAIL(G_VerticalResolution);
    extern u8 g_WidescreenTv RETAIL(D_0030AAC4);
    extern s16 g_RendererWidth RETAIL(D_0030AB08);
    extern s16 g_RendererHeight RETAIL(D_0030AB0A);
    extern Vector2 g_PalScreenOffset RETAIL(D_0030A808);
    extern Vector2 g_NtscScreenOffset RETAIL(D_0030A810);

    void FitPlaceToScreen(u32 inPixels, const Vector2* anchor, Vector2* place) RETAIL(FUN_001a0730);
    void FitSizeToScreen(u32 inPixels, Vector2* size) RETAIL(FUN_001a07c0);

    extern u32 g_Colours[] RETAIL(G_Colors);
    void GetColor(u32* color, s32 index);
    void SetUpFrame(RenderTargetDescription* target, u32 clearColor, u32 clearDepth) RETAIL(FUN_0019f958);
    void DrawRendererScene(Renderer* renderer) RETAIL(FUN_0019ba10);
    void SetRendererView(Renderer* renderer, RenderView* view) RETAIL(FUN_001a0d70);
}

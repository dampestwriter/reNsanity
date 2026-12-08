#pragma once

#include "common.h"
#include "game/math.h"
#include "gcc2.h"
#include "game/graphicstables.h"

union TextAlignment
{
    u32 value;
    struct
    {
        u32 top : 1;
        u32 centre : 1;
        u32 bottom : 1;
        u32 unused3 : 1;
        u32 left : 1;
        u32 middle : 1;
        u32 right : 1;
        u32 unused7 : 25;
    };

    enum Mask : u32
    {
        Top = 0x1,
        Centre = 0x2,
        Bottom = 0x4,
        Left = 0x10,
        Middle = 0x20,
        Right = 0x40,
        TopLeft = Top | Left,
        TopCentre = Top | Centre,
        MiddleLeft = Middle | Left,
        Centred = Middle | Centre,
        MiddleRight = Middle | Right,
        BottomLeft = Bottom | Left,
        BottomCentre = Bottom | Centre,
        BottomRight = Bottom | Right,
    };
};
CHECK_SIZE(TextAlignment, 4);

struct TextItem
{
    Vector2 position;
    Vector2 scale;
    u32 colour;
    TextAlignment alignment;
    const char* text;
};

struct TextLayout
{
    Vector2 lines[64];
    s32 counts[64];
    u8 glyphs[0x800];
    f32 height;
    s32 lineCount;
    u8 unusedB08[0xC];
    u8 pages[4];
};
CHECK_OFFSET(TextLayout, pages, 0xB14);

struct TextPackets
{
    s32 count;
    s32 sizes[0x80];
    u32* tags[0x80];
    u8 pages[4];
};
CHECK_OFFSET(TextPackets, pages, 0x404);

struct GameTexture;

class Font
{
public:
    static constexpr u32 MaxPages = 3;

    s32 glyphCount;
    s32 firstCharacter;
    Vector4* glyphs;
    f32 width;
    f32 height;
    const GccVTableEntry* vtable;
    s32 pageCount;
    MaterialResource* materials[MaxPages];
    GameTexture* textures[MaxPages];
    u8 unused34[0xC];

    static Font* ConstructBase(Font* font) RETAIL(FUN_001ac8d0);
    void DestroyBase(u32 flags) RETAIL(FUN_001ac850);
    void BaseDestroy(u32 flags) RETAIL(FUN_001ad200);
    static Font* Construct(Font* font) RETAIL(FUN_001acde8);
    void Destroy(u32 flags) RETAIL(FUN_001ace58);
    void ReleasePages() RETAIL(ClearFontTexMat);
    void Read(const char* name) RETAIL(ReadFont);
    void Begin() RETAIL(FUN_001acf30);
    void Draw(const TextItem* item, TextPackets* packets) RETAIL(FUN_001acf50);
    void End(TextPackets* packets) RETAIL(FUN_001ab090);
};
CHECK_SIZE(Font, 0x40);

extern "C"
{
    extern const GccVTableEntry g_FontVTable[] RETAIL(Font_Methods);
    extern const GccVTableEntry g_FontBaseVTable[] RETAIL(D_002F6F80);
    extern const char g_FontExtension[] RETAIL(D_00309C28);
    void FontScale(const Font* font, Vector2* scale) RETAIL(FUN_001aa048);
    void RenderText(const Font* font, const char* text, const Vector2* scale, TextLayout* layout);
}

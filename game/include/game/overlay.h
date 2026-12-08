#pragma once

#include "abi.h"
#include "common.h"
#include "game/array.h"
#include "game/controllers.h"
#include "game/font.h"
#include "game/math.h"
#include "game/string.h"

class Shape2D;

struct QueuedText
{
    Vector2 position;
    Vector2 scale;
    u32 colour;
    TextAlignment alignment;
    String text;
};
CHECK_SIZE(QueuedText, 0x24);
CHECK_OFFSET(QueuedText, text, offsetof(TextItem, text));

struct FontTexts
{
    Font* font;
    PointerArray<QueuedText> texts;
};
CHECK_SIZE(FontTexts, 0x14);

union QueuedShapeFlags
{
    u32 value;
    struct
    {
        u32 withoutMatrix : 1;
        u32 ownColours : 1;
        u32 unused2 : 30;
    };

    enum Mask : u32
    {
        WithoutMatrix = 0x1,
        OwnColours = 0x2,
    };
};
CHECK_SIZE(QueuedShapeFlags, 4);

struct QueuedShape
{
    Matrix4x4 matrix;
    QueuedShapeFlags flags;
    u32 colour;
    Shape2D* shape;
    QueuedShape* next;
};
CHECK_SIZE(QueuedShape, 0x50);

extern "C"
{
    QueuedText* QueuedTextConstruct(QueuedText* text, const Vector2* position, const char* string) RETAIL(FUN_001acaf8);
    void QueuedTextDestroy(QueuedText* text, u32 flags) RETAIL(FUN_001acb60);
    FontTexts* FontTextsConstruct(FontTexts* texts, Font* font) RETAIL(FUN_001acbb0);
    void FontTextsDestroy(FontTexts* texts, u32 flags) RETAIL(FUN_001acbf8);
    void FontTextsClear(FontTexts* texts) RETAIL(FUN_001aa338);
    void FontTextsAppend(FontTexts* texts, QueuedText* text) RETAIL(FUN_001acd10);
    PointerArray<FontTexts>* TextQueueConstruct(PointerArray<FontTexts>* queue) RETAIL(FUN_001ac8f8);
    void TextQueueDestroy(PointerArray<FontTexts>* queue, u32 flags) RETAIL(FUN_001aa108);
    void TextQueueClear(PointerArray<FontTexts>* queue) RETAIL(FUN_001aa1e8);
    FontTexts* TextQueueFind(PointerArray<FontTexts>* queue, Font* font) RETAIL(FUN_001aa280);
    FontTexts* TextQueueGet(PointerArray<FontTexts>* queue, Font* font) RETAIL(FUN_001ac9f8);

    QueuedShape* QueuedShapeConstruct(QueuedShape* queued, Shape2D* shape) RETAIL(FUN_001ab9e0);
    QueuedShape* QueuedShapeConstructColoured(QueuedShape* queued, Shape2D* shape, u32 colour) RETAIL(FUN_001aba38);
    QueuedShape* QueuedShapeConstructPlaced(QueuedShape* queued, Shape2D* shape, const Matrix4x4* matrix) RETAIL(FUN_001aba88);
    QueuedShape* QueuedShapeConstructPlacedColoured(QueuedShape* queued, Shape2D* shape, const Matrix4x4* matrix, u32 colour)
        RETAIL(FUN_001abaf8);
    void QueuedShapeDestroy(QueuedShape* queued, u32 flags) RETAIL(FUN_001abb60);
    void QueuedShapeDraw(QueuedShape* queued) RETAIL(FUN_001abbb0);

    void QueueText(Renderer* renderer, const char* text, f32 x, f32 y) RETAIL_N32(FUN_001a0b30);
    void QueueShape(Renderer* renderer, Shape2D* shape, u32 layer) RETAIL(FUN_001a0be0);
    void QueuePlacedShape(Renderer* renderer, const Matrix4x4* matrix, Shape2D* shape, u32 layer) RETAIL(FUN_001a0ca0);
    void DrawFontTexts(GameRendererController* controller, FontTexts* texts) RETAIL(FUN_0019d8c8);
    void DrawOverlay(Renderer* renderer) RETAIL(FUN_0019b8b0);
}

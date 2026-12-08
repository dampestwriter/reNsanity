#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/clock.h"
#include "game/font.h"
#include "game/math.h"
#include "game/particles2d.h"
#include "game/stream.h"
#include "game/string.h"

struct Renderer;
class WidgetEffect;
struct CyclingScale;

constexpr f32 AnchorMiddle = 0.5f;

union WidgetFlags
{
    u32 value;
    struct
    {
        u32 state : 4;
        u32 nextState : 4;
        u32 stateAsked : 1;
        u32 invisible : 1;
        u32 widescreen : 1;
        u32 layer : 4;
        u32 unused15 : 17;
    };
};
CHECK_SIZE(WidgetFlags, 4);

class Widget
{
public:
    enum Slot : u32
    {
        EnterHiddenSlot = 1,
        StartAppearingSlot = 2,
        EnterShownSlot = 3,
        StartDisappearingSlot = 4,
        WhileHiddenSlot = 5,
        WhileAppearingSlot = 6,
        WhileShownSlot = 7,
        WhileDisappearingSlot = 8,
        DestroySlot = 9,
        HideSlot = 10,
        BeginFrameSlot = 11,
        UpdateSlot = 12,
        EndFrameSlot = 13,
        DrawSlot = 14,
    };

    enum State : u32
    {
        StateHidden = 1,
        StateAppearing = 2,
        StateShown = 3,
        StateDisappearing = 4,
    };

    WidgetFlags flags;
    Vector2 anchor;
    s32 start;
    s32 duration;
    s32 hold;
    f32 progress;
    Widget* next;
    WidgetEffect* effect;
    const CyclingScale* scaler;
    u32 shadowColour;
    Vector2 shadowOffset;
    const GccVTableEntry* vtable;

    static Widget* Construct(Widget* widget) RETAIL(FUN_00255690);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025a760);
    void Hide() RETAIL(FUN_0025a830);
    void BeginFrame() RETAIL(FUN_0025a858);
    void Update(TimeClock* clock) RETAIL(FUN_002559e0);
    void EndFrame() RETAIL(FUN_0025a8c8);
    void Draw(Renderer* renderer) RETAIL(FUN_0025a890);
    void FitPlace(u32 inPixels, Vector2* place) RETAIL(FUN_0025a790);
    void FitSize(u32 inPixels, Vector2* size) RETAIL(FUN_0025a7c0);
    void Appear(s32 newDuration, s32 newHold) RETAIL(FUN_00255738);
    void Disappear(s32 newDuration, s32 newHold) RETAIL(FUN_00255898);
    void SetEffect(WidgetEffect* newEffect) RETAIL(FUN_0025a1a8);

    u32 State() const
    {
        return flags.state;
    }

    void Ask(u32 state)
    {
        flags.nextState = state;
        flags.stateAsked = 1;
    }
};
CHECK_SIZE(Widget, 0x38);

class AnimatedWidget : public Widget
{
public:
    u32 colour;
    u32 colourFrom;
    u32 hiddenColour;
    u32 shownColour;
    Vector2 place;
    Vector2 placeFrom;
    Vector2 hiddenPlace;
    Vector2 shownPlace;
    Vector2 scale;
    Vector2 scaleFrom;
    Vector2 hiddenScale;
    Vector2 shownScale;

    static AnimatedWidget* Construct(AnimatedWidget* widget, f32 anchor) RETAIL_N32(FUN_00256120);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025a1e8);
    void EnterHidden() RETAIL(FUN_0025ad38);
    void StartAppearing() RETAIL(FUN_0025ad68);
    void EnterShown() RETAIL(FUN_0025ad98);
    void StartDisappearing() RETAIL(FUN_0025adc8);
    void WhileHidden(s32 elapsed) RETAIL(FUN_0025adf8);
    void WhileAppearing(s32 elapsed) RETAIL(FUN_0025ae28);
    void WhileShown(s32 elapsed) RETAIL(FUN_0025aed8);
    void WhileDisappearing(s32 elapsed) RETAIL(FUN_0025af08);

    void FadeIn(u32 newColour, const Vector2* newPlace, const Vector2* newScale) RETAIL(FUN_0025afb8);
    void SlideIn(u32 newColour, const Vector2* newPlace, const Vector2* newScale, const Vector2* offset) RETAIL(FUN_0025b020);
    void GrowIn(u32 newColour, const Vector2* newPlace, const Vector2* newScale, const Vector2* from) RETAIL(FUN_0025b0e8);
    void GrowRectangle(u32 newColour, const Vector2* middle, const Vector2* size, const Vector2* from) RETAIL(FUN_00257578);
    void FadeRectangle(u32 newColour, const Vector2* middle, const Vector2* size) RETAIL(FUN_002572c8);
    void SlideRectangle(u32 newColour, const Vector2* middle, const Vector2* size, const Vector2* offset) RETAIL(FUN_002573f0);
};
CHECK_SIZE(AnimatedWidget, 0x88);

class MenuPage;
struct MenuItem;

class ItemWidget : public AnimatedWidget
{
public:
    MenuPage* page;
    MenuItem* item;

    static ItemWidget* Construct(ItemWidget* widget, f32 anchor, MenuPage* page, MenuItem* item) RETAIL_N32(FUN_0025aca0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025d058);
    u32 IsSelected(u32 player) RETAIL(FUN_0025acf8);
};
CHECK_SIZE(ItemWidget, 0x90);

class Label : public AnimatedWidget
{
public:
    Font* font;
    TextAlignment alignment;
    u32 text;

    static Label* Construct(Label* label, f32 anchor, Font* font, u32 text, u32 alignment) RETAIL_N32(FUN_0025a9a0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025a978);
    void Draw(Renderer* renderer) RETAIL(FUN_00255d08);
};
CHECK_SIZE(Label, 0x94);

class StringLabel : public AnimatedWidget
{
public:
    Font* font;
    TextAlignment alignment;
    String text;

    static StringLabel* Construct(StringLabel* label, f32 anchor, Font* font, u32 alignment) RETAIL_N32(FUN_0025b670);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025b538);
    void Draw(Renderer* renderer) RETAIL(FUN_00257088);
};
CHECK_SIZE(StringLabel, 0x9C);

class StringLabel;

struct TextLine
{
    Font* font;
    TextAlignment alignment;
    String text;
    u32 colour;
    Vector2 place;
    Vector2 scale;
    s32 start;
    s32 duration;
    StringLabel* label;
};
CHECK_SIZE(TextLine, 0x34);

union CreditsRollBits
{
    u32 value;
    struct
    {
        u32 count : 12;
        u32 first : 12;
        u32 unused24 : 8;
    };
};
CHECK_SIZE(CreditsRollBits, 4);

struct CreditsRoll
{
    CreditsRollBits bits;
    Font* font;
    MemoryStream text;
    const char** lines;
    f32 speed;
    f32 speedScale;
    f32 lineHeight;
    f32 textSize;
    f32 top;

    static CreditsRoll* Construct(CreditsRoll* roll, Font* font, const char* path) RETAIL(FUN_0025cc98);
    void Destroy(u32 flags) RETAIL(FUN_0025cd38);
    void SplitLines(char* text) RETAIL(FUN_00259778);
    u32 Update(TimeClock* clock) RETAIL(FUN_0025cd98);
    void Draw(Renderer* renderer) RETAIL(FUN_0025ce48);
};
CHECK_SIZE(CreditsRoll, 0x34);

class MenuPage;
struct MenuInput;
struct MenuSounds;
struct PadButtons;
struct MenuDrawer;

union MenuWidgetFlags
{
    u32 value;
    struct
    {
        u32 leaves : 1;
        u32 remembersPage : 1;
        u32 unused2 : 30;
    };
};
CHECK_SIZE(MenuWidgetFlags, 4);

class MenuWidget : public AnimatedWidget
{
public:
    MenuWidgetFlags menuFlags;
    MenuPage* firstPage;
    MenuPage* home;
    PadButtons* pad;
    MenuInput* input;
    MenuDrawer* drawer;
    MenuSounds* sounds;
    MenuPage* current;
    MenuPage* shown;

    static MenuWidget* Construct(MenuWidget* widget, f32 anchor, MenuInput* input, MenuDrawer* drawer, MenuSounds* sounds)
        RETAIL_N32(FUN_0025ab38);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025aaf8);
    void BeginFrame() RETAIL(FUN_0025abe0);
    void Update(TimeClock* clock) RETAIL(FUN_00255e50);
    void EndFrame() RETAIL(FUN_0025ac40);
    void Draw(Renderer* renderer) RETAIL(FUN_00256018);
};
CHECK_OFFSET(MenuWidget, firstPage, 0x8C);
CHECK_OFFSET(MenuWidget, current, 0xA4);
CHECK_SIZE(MenuWidget, 0xAC);

class Sprite;

class RectangleWidget : public AnimatedWidget
{
public:
    static RectangleWidget* Construct(RectangleWidget* widget, f32 anchor) RETAIL_N32(FUN_002571b0);
    static RectangleWidget* Construct(RectangleWidget* widget) RETAIL(FUN_0025b970);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025b3b0);
    void EnterHidden() RETAIL(FUN_0025b6e0);
    void StartAppearing() RETAIL(FUN_0025b710);
    void EnterShown() RETAIL(FUN_0025b740);
    void StartDisappearing() RETAIL(FUN_0025b770);
    void WhileHidden(s32 elapsed) RETAIL(FUN_0025b7a0);
    void WhileAppearing(s32 elapsed) RETAIL(FUN_0025b7e0);
    void WhileShown(s32 elapsed) RETAIL(FUN_0025b890);
    void WhileDisappearing(s32 elapsed) RETAIL(FUN_0025b8c0);
};

class SpriteWidget : public RectangleWidget
{
public:
    Sprite* sprite;
    Emitter2D* emitter;
    f32 pulseTime;
    f32 pulsePeriod;
    f32 pulseAmount;
    f32 bobTime;
    f32 bobPeriod;
    f32 bobBase;
    f32 bobAmount;
    f32 wobbleTime;
    f32 wobblePeriod;
    f32 wobbleBase;
    f32 wobbleAmount;

    static SpriteWidget* Construct(SpriteWidget* widget, f32 anchor, Sprite* sprite) RETAIL_N32(FUN_0025b4c0);
    static SpriteWidget* Construct(SpriteWidget* widget, Sprite* sprite) RETAIL(FUN_0025b440);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025b400);
    void Update(TimeClock* clock) RETAIL(FUN_00256e78);
    void Draw(Renderer* renderer) RETAIL(FUN_00256788);
};
CHECK_SIZE(SpriteWidget, 0xBC);

class TiledPicture : public AnimatedWidget
{
public:
    Sprite* tiles;

    static TiledPicture* Construct(TiledPicture* picture, f32 anchor, Sprite* tiles) RETAIL_N32(FUN_0025a250);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025a228);
    void Draw(Renderer* renderer) RETAIL(FUN_00255450);
};
CHECK_SIZE(TiledPicture, 0x8C);

class Ring;
class Shape2D;
struct Material;

class WidgetController
{
public:
    static constexpr u32 Slots = 64;

    u64 locked;
    u64 screens[Slots];
    Widget* widgets[Slots];
    const GccVTableEntry* vtable;

    static WidgetController* Construct(WidgetController* controller) RETAIL(FUN_0025a4b8);
    void Destroy(u32 flags) RETAIL(FUN_0025a510);
    void SetWidget(u32 index, Widget* widget) RETAIL(FUN_0025a540);
    void HideAll() RETAIL(FUN_0025a550);
    void BeginFrame() RETAIL(FUN_0025a5b0);
    void Update(TimeClock* clock) RETAIL(FUN_0025a610);
    void Draw(Renderer* renderer) RETAIL(FUN_0025a680);
    void EndFrame() RETAIL(FUN_0025a6f0);
    void Show(u64 bits, s32 duration, s32 hold) RETAIL(FUN_0025a378);
    void Hide(u64 bits, s32 duration, s32 hold) RETAIL(FUN_0025a418);
    s32 IndexOf(u64 bits) RETAIL(FUN_0025a348);
    void SetEffect(u64 bit, WidgetEffect* effect) RETAIL(FUN_0025a2e8);
};
CHECK_SIZE(WidgetController, 0x310);

union RingWidgetFlags
{
    u8 value;
    struct
    {
        u8 standApart : 1;
        u8 unused1 : 7;
    };
};
CHECK_SIZE(RingWidgetFlags, 1);

class RingWidget : public AnimatedWidget
{
public:
    u8 count;
    u8 segments;
    u8 steps;
    RingWidgetFlags ringFlags;
    RingWidget* inside;
    Ring** rings;

    static RingWidget* Construct(RingWidget* widget, f32 anchor, u32 count, u32 segments, u32 steps, RingWidget* inside)
        RETAIL_N32(FUN_0025b190);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025b248);
    Ring* AddRing(u32 index, Material* material) RETAIL(FUN_0025b2f8);
    void PointAt(Vector2* out, f32 t) RETAIL_N32(FUN_0025b380);
    void Update(TimeClock* clock) RETAIL(FUN_00256378);
    void Draw(Renderer* renderer) RETAIL(FUN_00256518);
};
CHECK_SIZE(RingWidget, 0x94);

class ShapeWidget : public AnimatedWidget
{
public:
    Shape2D* shape;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0025b158);
    void Draw(Renderer* renderer) RETAIL(FUN_00256238);
};
CHECK_SIZE(ShapeWidget, 0x8C);

struct PadInstanceMover
{
    struct ButtonBindings* bindings;
    struct InstanceContext* instance;
    const GccVTableEntry* vtable;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0025cc00);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_0025cc30);
    void Frame(f32 seconds, struct GamePad* pad) RETAIL_N32(FUN_00259420);
    void MoveAlong(const Vector4* axis, f32 amount, f32 seconds) RETAIL_N32(FUN_002592d8);
};
CHECK_SIZE(PadInstanceMover, 0xC);

extern "C"
{
    extern const GccVTableEntry g_WidgetVTable[] RETAIL(D_003031B8);
    extern const GccVTableEntry g_TiledPictureVTable[] RETAIL(D_003030B8);
    extern const GccVTableEntry g_AnimatedWidgetVTable[] RETAIL(D_00303138);
    extern const GccVTableEntry g_LabelVTable[] RETAIL(D_00302FF8);
    extern const GccVTableEntry g_RectangleWidgetVTable[] RETAIL(D_00302D08);
    extern const GccVTableEntry g_StringLabelVTable[] RETAIL(D_00302C08);
    extern const GccVTableEntry g_MenuWidgetVTable[] RETAIL(D_00302E88);
    extern const GccVTableEntry g_SpriteWidgetVTable[] RETAIL(D_00302C88);
    extern const GccVTableEntry g_RingWidgetVTable[] RETAIL(D_00302D88);
    extern const GccVTableEntry g_WidgetControllerVTable[] RETAIL(D_00303078);
    extern const GccVTableEntry g_ItemWidgetVTable[] RETAIL(D_00303268);
    extern u32 g_WidgetColour RETAIL(D_0030A958);
    extern Vector2 g_WidgetPlace RETAIL(D_0030A960);
    extern Vector2 g_WidgetScale RETAIL(D_0030A968);
    extern u32 g_RectangleColour RETAIL(D_0030A970);
    extern Vector2 g_RectangleStart RETAIL(D_0030A978);
    extern Vector2 g_RectangleEnd RETAIL(D_0030A980);

    TextLine* TextLineConstruct(TextLine* line, Font* font) RETAIL(FUN_0025b580);
    void TextLineDraw(TextLine* line, Renderer* renderer) RETAIL(FUN_0025b5f8);
    void TextLineUpdate(TextLine* line, TimeClock* clock) RETAIL(FUN_00257018);
}

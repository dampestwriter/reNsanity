#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/array.h"
#include "game/math.h"

struct MenuInput;
struct MenuSounds;

class MenuPage;

union MenuItemBits
{
    u32 value;
    struct
    {
        u32 id : 12;
        u32 text : 12;
        u32 players : 4;
        u32 stepsOnPress : 1;
        u32 unused29 : 3;
    };
};
CHECK_SIZE(MenuItemBits, 4);

constexpr u32 MenuPlayers = 1;
constexpr u8 EveryPlayer = 0xFF;

struct MenuItem
{
    enum Slot : u32
    {
        ActivateSlot = 1,
        EnteredSlot = 3,
        LeftSlot = 4,
        FrameSlot = 5,
        ValueTextSlot = 7,
        SetIntSlot = 8,
        GetIntSlot = 9,
    };

    const char* text;
    MenuItemBits bits;
    u8 shown;
    u8 enabled;
    u8 unused0A[2];
    MenuPage* target;
    const GccVTableEntry* vtable;

    static MenuItem* Construct(MenuItem* item, u32 text, u32 id, u32 players) RETAIL(FUN_0025c438);
    MenuPage* Activate(u32 player, MenuPage* page) RETAIL(FUN_0025c428);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025c4b8);
    void Entered(u32 player, u32 mode) RETAIL(FUN_0025c4e8);
    void Left(u32 player, u32 mode) RETAIL(FUN_0025c590);
    MenuPage* Frame(u32 player, MenuPage* page, MenuInput* input, MenuSounds* sounds) RETAIL(FUN_0025c4f0);
    u32 SetFlag(u32 player, u32 flag) RETAIL(FUN_0025c598);
    u32 GetFlag(u32 player, u8* flag) RETAIL(FUN_0025c5c0);

    u32 Id() const
    {
        return bits.id;
    }

    u32 SetIntValue(u32 player, s32 value)
    {
        return CallVirtual<u32>(this, vtable, SetIntSlot, player, value);
    }

    u32 GetIntValue(u32 player, s32* value)
    {
        return CallVirtual<u32>(this, vtable, GetIntSlot, player, value);
    }

    bool IsShownTo(u32 player) const
    {
        return ((shown >> player) & 1) != 0;
    }

    bool CanSelect(u32 player) const
    {
        return ((enabled >> player) & 1) != 0;
    }
};

struct LinkItem : MenuItem
{
    static LinkItem* Construct(LinkItem* item, u32 text, u32 id, MenuPage* target, u32 players) RETAIL(FUN_0025c948);
    static LinkItem* ConstructNamed(LinkItem* item, const char* text, u32 id, MenuPage* target, u32 players) RETAIL(FUN_0025c8d0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025c9c8);
    MenuPage* LinkedPage() RETAIL(FUN_0025c9f8);
    u32 ValueText(u32 player, char* text) RETAIL(func_0025CA00);
    u32 SetInt(u32 player, s32 value) RETAIL(FUN_0025ca10);
    u32 GetInt(u32 player, s32* value) RETAIL(func_0025CA18);
    u32 SetUnsigned(u32 player, u32 value) RETAIL(func_0025CA28);
    u32 GetUnsigned(u32 player, u32* value) RETAIL(func_0025CA30);
    u32 SetFloat(u32 player, f32 value) RETAIL_N32(FUN_0025ca48);
    u32 GetFloat(u32 player, f32* value) RETAIL(func_0025CA50);
};

struct BackItem : LinkItem
{
    static BackItem* Construct(BackItem* item, u32 text, u32 id, MenuPage* target, u32 players) RETAIL(FUN_0025ba50);
    MenuPage* Activate(u32 player, MenuPage* page) RETAIL(FUN_0025b9e8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025ba88);
};

struct ValueItem : MenuItem
{
    s32 values[8];
    s32 minimum;
    s32 maximum;
    u8 wraps;
    u8 cycles;
    u8 unused3E[2];

    static ValueItem* Construct(ValueItem* item, u32 text, u32 id, s32 minimum, s32 maximum, u32 wraps, s32 value, u32 players)
        RETAIL(FUN_0025bb38);
    void SetRange(s32 newMinimum, s32 newMaximum, u32 newWraps, s32 value) RETAIL(FUN_0025bbe8);
    MenuPage* Activate(u32 player, MenuPage* page) RETAIL(FUN_0025bac0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025bbc0);
    MenuPage* Frame(u32 player, MenuPage* page, MenuInput* input, MenuSounds* sounds) RETAIL(FUN_002576a8);
    MenuPage* LinkedPage() RETAIL(FUN_0025bc30);
    u32 ValueText(u32 player, char* text) RETAIL(FUN_0025bc38);
    u32 SetInt(u32 player, s32 value) RETAIL(func_0025BC70);
    u32 GetInt(u32 player, s32* value) RETAIL(func_0025BC88);
    u32 SetUnsigned(u32 player, u32 value) RETAIL(func_0025BCA0);
    u32 GetUnsigned(u32 player, u32* value) RETAIL(func_0025BCB8);
    u32 SetFloat(u32 player, f32 value) RETAIL_N32(func_0025BCD0);
    u32 GetFloat(u32 player, f32* value) RETAIL(func_0025BCE8);
};
CHECK_SIZE(ValueItem, 0x40);

struct ChoiceItem : ValueItem
{
    const char** strings;
    u32 usesStrings;
    s32* texts;
    u32 choices;

    static ChoiceItem* Construct(ChoiceItem* item, u32 text, u32 id, u32 choices, u32 wraps, s32 value, u32 players)
        RETAIL(FUN_0025c6b0);
    void SetChoiceText(u32 choice, s32 text) RETAIL(FUN_0025c838);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025c7b8);
    u32 ValueText(u32 player, char* text) RETAIL(FUN_0025c850);
};
CHECK_SIZE(ChoiceItem, 0x50);

struct ToggleItem : ChoiceItem
{
    static ToggleItem* Construct(ToggleItem* item, u32 text, u32 id, s32 offText, s32 onText, u32 wraps, s32 value, u32 players)
        RETAIL(FUN_0025ca68);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025cb88);
};

union MenuPageFlags
{
    u32 value;
    struct
    {
        u32 title : 10;
        u32 unused10 : 2;
        u32 wraps : 1;
        u32 players : 5;
        u32 firstItem : 6;
        u32 takesSelect : 1;
        u32 takesBack : 1;
        u32 takesUpDown : 1;
        u32 takesLeftRight : 1;
        u32 mode : 3;
        u32 takesLeave : 1;
    };
};
CHECK_SIZE(MenuPageFlags, 4);

class MenuPage
{
public:
    enum Slot : u32
    {
        EnteredSlot = 1,
        FrameSlot = 2,
        LeftSlot = 3,
        DestroySlot = 4,
        BackSlot = 5,
        BeginFrameSlot = 6,
        EndFrameSlot = 8,
    };

    enum EntryMode : u32
    {
        EnteredAfresh = 1,
        EnteredBack = 2,
    };

    enum Link : u32
    {
        LinkLeft = 0,
        LinkRight = 1,
        LinkUp = 2,
        LinkDown = 3,
        Links = 4,
    };

    const char* name;
    u8* unused04;
    u32 unused08;
    u8* selections;
    u32 unused10;
    MenuPageFlags flags;
    MenuPage* parent;
    MenuPage* links[Links];
    s32 linkItems[Links];
    PointerArray<MenuItem> items;
    const GccVTableEntry* vtable;

    static MenuPage* Construct(MenuPage* page, const char* name, u32 players) RETAIL(FUN_0025bd08);
    static MenuPage* ConstructTitled(MenuPage* page, u32 title, u32 players) RETAIL(FUN_0025bde0);
    u32 Add(MenuItem* item) RETAIL(FUN_0025bf68);
    void SetFirstItem(u32 id) RETAIL(FUN_0025c218);
    void Select(u32 player, u32 id) RETAIL(FUN_0025c1c8);

    u32 Players() const
    {
        return flags.players;
    }

    u32 Mode() const
    {
        return flags.mode;
    }

    void Entered(u32 player, u32 mode) RETAIL(FUN_0025aa30);
    void Frame(u32 player, MenuInput* input, MenuSounds* sounds) RETAIL(FUN_0025aa38);
    void Left(u32 player, u32 mode) RETAIL(FUN_0025aa40);
    u32 Back(u32 player) RETAIL(FUN_0025aa68);
    void BeginFrame(u32 player) RETAIL(FUN_0025aa70);
    void UnusedDoNothing(u32 player) RETAIL(FUN_0025c268);
    void EndFrame(u32 player) RETAIL(FUN_0025aa78);
    void Initialise() RETAIL(FUN_002579a8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025bed8);
    MenuItem* Item(s32 index) RETAIL(FUN_0025aa90);
    MenuItem* ItemAgain(s32 index) RETAIL(FUN_0025aac0);
    u32 SelectPrevious(u32 player) RETAIL(FUN_00257828);
    u32 SelectNext(u32 player) RETAIL(FUN_002578e8);
    void SkipHidden(u32 player) RETAIL(FUN_00257a88);
    s32 IndexOf(u32 id) RETAIL(FUN_00257b68);
    MenuItem* Find(u32 id) RETAIL(FUN_00257c38);
    s32 ShownCount(u32 player) RETAIL(FUN_00257cf8);
    void Enter(MenuPage* from) RETAIL(FUN_00257dc8);
    void Leave() RETAIL(FUN_0025c270);
    MenuPage* Step(MenuInput* input, MenuSounds* sounds, u32 player) RETAIL(FUN_00257fd0);
};
CHECK_SIZE(MenuPage, 0x50);

struct ButtonBindings;
struct GameSound;
struct PadButtons;

union MenuActionBits
{
    u8 value;
    struct
    {
        u8 select : 1;
        u8 back : 1;
        u8 leave : 1;
        u8 up : 1;
        u8 down : 1;
        u8 left : 1;
        u8 right : 1;
        u8 unused7 : 1;
    };
};
CHECK_SIZE(MenuActionBits, 1);

struct MenuInput
{
    enum Action : u32
    {
        ActionSelect = 0,
        ActionBack = 1,
        ActionLeave = 2,
        ActionUp = 3,
        ActionDown = 4,
        ActionLeft = 5,
        ActionRight = 6,
        Actions = 7,
    };

    ButtonBindings* bindings;
    MenuActionBits pressed;
    MenuActionBits held;
    u8 unused06[2];
    const GccVTableEntry* vtable;

    static MenuInput* Construct(MenuInput* input, ButtonBindings* bindings) RETAIL(FUN_0025c388);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025c3c0);
    void Poll(const PadButtons* pad, u32 withLeave) RETAIL(FUN_00258518);
    void Nothing() RETAIL(FUN_0025aaf0);
    void Clear() RETAIL(FUN_0025c3f0);
    u32 Has(u32 action, u32 onPress) RETAIL(FUN_0025c400);
};
CHECK_SIZE(MenuInput, 0xC);

struct MenuSounds
{
    enum Slot : u32
    {
        SoundNothing = 0,
        SoundSelected = 1,
        SoundNotDown = 2,
        SoundDown = 3,
        SoundNotUp = 4,
        SoundUp = 5,
        SoundValueNotUp = 6,
        SoundValueUp = 7,
        SoundValueNotDown = 8,
        SoundValueDown = 9,
        SoundSelectedOn = 10,
        SoundBack = 11,
        SoundUnused = 12,
    };

    static constexpr u32 Count = 13;

    GameSound* sounds[Count];
    s32 groups[Count];

    static MenuSounds* Construct(MenuSounds* sounds) RETAIL(FUN_0025c630);
    void Play(u32 index) RETAIL(FUN_0025c668);
};
CHECK_SIZE(MenuSounds, 0x68);

class Font;
struct Renderer;
struct CyclingScale;

struct MenuDrawer
{
    enum Style : u32
    {
        StyleTitle = 0,
        StyleSelected = 1,
        StyleShown = 2,
        StyleHidden = 3,
        Styles = 4,
    };

    u8 windowStart;
    u8 windowSize;
    u8 titleAlignment;
    u8 itemAlignment;
    Vector2 titlePlace;
    Vector2 titleScale;
    Vector2 itemsPlace;
    Vector2 fewItemsScale;
    f32 fewItemsSpacing;
    Vector2 manyItemsScale;
    f32 manyItemsSpacing;
    Font* fonts[Styles];
    u32 colours[Styles];
    const CyclingScale* colourPulse;
    const CyclingScale* sizePulse;

    static MenuDrawer* Construct(MenuDrawer* drawer, Font* font) RETAIL(FUN_00258898);
};
CHECK_SIZE(MenuDrawer, 0x5C);

extern "C"
{
    void MenuDrawerStyle(MenuDrawer* drawer, u32 style, const Vector2* scale, const u32* colours, Renderer* renderer)
        RETAIL(FUN_00258760);
    void DrawMenuPage(MenuDrawer* drawer, MenuPage* page, u32 player, u32 colour, const Vector2* at, const Vector2* size,
                      Renderer* renderer) RETAIL(FUN_002589f8);
    extern const char g_MenuValueSeparator[] RETAIL(D_0030A138);

    extern const GccVTableEntry g_MenuPageVTable[] RETAIL(D_00302F30);
    extern const GccVTableEntry g_MenuInputVTable[] RETAIL(D_00302F08);
    extern const GccVTableEntry g_MenuItemVTable[] RETAIL(D_00302F80);
    extern const GccVTableEntry g_LinkItemVTable[] RETAIL(D_00302B90);
    extern const GccVTableEntry g_BackItemVTable[] RETAIL(D_00302B18);
    extern const GccVTableEntry g_ValueItemVTable[] RETAIL(D_00302AA0);
    extern const GccVTableEntry g_ChoiceItemVTable[] RETAIL(D_00302910);
    extern const GccVTableEntry g_ToggleItemVTable[] RETAIL(D_00302898);
    extern const char g_ValueFormat[] RETAIL(D_0030A130);
    extern MenuPage g_ResumePage RETAIL(D_003B6ED0);
    extern MenuPage* g_NextPage RETAIL(D_0030A134);

}

#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/archive.h"
#include "game/bindings.h"
#include "game/math.h"
#include "game/menus.h"
#include "game/particles2d.h"
#include "game/progress.h"
#include "game/reference.h"
#include "game/savedevice.h"
#include "game/shapes.h"
#include "game/sound.h"
#include "game/string.h"
#include "game/widgeteffects.h"
#include "game/widgets.h"

class Font;
struct ChunkManager;
struct GamePad;

union CyclingScaleFlags
{
    u16 value;
    struct
    {
        u16 count : 15;
        u16 running : 1;
    };
};
CHECK_SIZE(CyclingScaleFlags, 2);

struct CyclingScale
{
    CyclingScaleFlags flags;
    u8 limited;
    u8 cyclesLeft;
    s32 time;
    s32 period;
    f32* values;
    f32 scale;

    u32 Step(TimeClock* clock) RETAIL(FUN_0017a038);
};

struct SaveManager;

struct PlayerCharacter;

class HudBarWidget : public AnimatedWidget
{
public:
    Sprite* sprites;
    GameProgress* progress;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00179598);
    void Draw(Renderer* renderer) RETAIL(FUN_00167270);
};
CHECK_SIZE(HudBarWidget, 0x90);

class SliderWidget : public AnimatedWidget
{
public:
    f32 value;
    Sprite* track;
    Sprite* knob;
    Sprite* rightEnd;
    Sprite* leftEnd;

    void Destroy(u32 destroyFlags) RETAIL(FUN_001795b8);
    void Draw(Renderer* renderer) RETAIL(FUN_00167530);
};
CHECK_SIZE(SliderWidget, 0x9C);

struct GameController;

class LevelWidget : public ItemWidget
{
public:
    GameController* controller;
    f32 bob;

    static LevelWidget* Construct(LevelWidget* widget, f32 anchor, MenuPage* page, MenuItem* item, GameController* controller)
        RETAIL_N32(FUN_0017a378);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00179e20);
    void BeginFrame() RETAIL(FUN_00171a28);
    void Draw(Renderer* renderer) RETAIL(FUN_001716d8);
};
CHECK_SIZE(LevelWidget, 0x98);

union SavedProgress
{
    u32 value;
    struct
    {
        u32 area : 6;
        u32 character : 4;
        u32 crystals : 6;
        u32 lives : 7;
        u32 done : 7;
        u32 unused30 : 2;
    };
};
CHECK_SIZE(SavedProgress, 4);

struct SaveSummary
{
    FolderSummary folder;
    SavedProgress progress;
    s32 time;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00179ae0);
    void Read(Stream* stream) RETAIL(ReadBanksHeader);
    void Write(Stream* stream) RETAIL(WriteBanksHeader);
};
CHECK_OFFSET(SaveSummary, progress, 0x18);
CHECK_SIZE(SaveSummary, 0x20);

class SaveSlotWidget : public ItemWidget
{
public:
    GameController* controller;
    SaveSummary* summary;

    static SaveSlotWidget* Construct(SaveSlotWidget* widget, f32 anchor, MenuPage* page, MenuItem* item,
                                     GameController* controller, SaveSummary* summary) RETAIL_N32(FUN_00179db0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00179d90);
    void Draw(Renderer* renderer) RETAIL(FUN_001688a0);
};
CHECK_SIZE(SaveSlotWidget, 0x98);

class OLEG;
class Stream;

class PictureReader : public SectionReader
{
public:
    u32 picture;
    OLEG* oleg;

    void Destroy(u32 flags) RETAIL(FUN_001795d8);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(FUN_00179e40);
    void Missing(u8* data, u32 size, ReaderStack* readers) RETAIL(FUN_00179358);
};
CHECK_SIZE(PictureReader, 0xC);

union OlegPictureState
{
    u32 value;
    struct
    {
        u32 reading : 1;
        u32 read : 8;
        u32 wanted : 8;
        u32 unused17 : 15;
    };
};
CHECK_SIZE(OlegPictureState, 4);

union PickupGem
{
    u16 value;
    struct
    {
        u16 gem : 4;
        u16 unused4 : 12;
    };
};
CHECK_SIZE(PickupGem, 2);

class OLEG : public WidgetController
{
public:
    enum Screen : u32
    {
        ScreenCutscene = 0,
        ScreenFader = 1,
        ScreenBottomText = 2,
        ScreenDimmer = 3,
        ScreenBackHint = 4,
        ScreenCancelHint = 5,
        ScreenSelectHint = 6,
        ScreenPagesLeftHint = 7,
        ScreenPagesRightHint = 8,
        ScreenOptions = 9,
        ScreenScreenPosition = 10,
        ScreenMainMenu = 11,
        ScreenPauseMenu = 12,
        ScreenDisableAutosave = 13,
        ScreenQuit = 14,
        ScreenNoController = 15,
        ScreenDiscError = 16,
        ScreenAutosaveOff = 17,
        ScreenAutosaveOn = 18,
        ScreenAutosaveFailed = 19,
        ScreenFourthNotice = 20,
        ScreenLevels = 21,
        ScreenExtras = 25,
        ScreenGallery = 26,
        ScreenGameOver = 27,
        ScreenSaveMessage = 28,
        ScreenSaveChoices = 29,
        ScreenSaveSlots = 30,
        ScreenAutosaving = 31,
        ScreenHud = 32,
        ScreenTime = 33,
        ScreenHealth = 34,
        ScreenSlider = 35,
        ScreenLives = 36,
        ScreenWumpa = 37,
        ScreenPickup = 38,
        ScreenAmmo = 39,
        ScreenBlack = 40,
        ScreenPicture = 41,
        ScreenLoading = 42,
        ScreenAllButOverlays = 43,
        ScreenAllButPauseMenu = 44,
        Screens = 45,
    };

    enum Picture : u32
    {
        PictureCrashTitle = 0,
        PictureLevelTitle = 1,
        PictureTiles = 2,
        Pictures = 3,
    };

    static constexpr u32 NoCrashTitle = 1;
    static constexpr u32 NoLevelTitle = 25;

    enum TilesPicture : u32
    {
        TilesLegal = 0,
        TilesLoading = 1,
        TilesGameOver = 4,
        TilesNamed = 9,
        TilesCredits = 11,
        TilesNone = 12,
    };

    enum Sprites : u32
    {
        SpriteFlat = 0,
        SpriteCrashTitle = 1,
        SpriteLevelTitle = 2,
        SpriteHudIcons = 3,
        SpriteIcons = 6,
        SpriteHeads = 6,
        SpriteEmptyGem = 12,
        SpriteGems = 13,
        SpriteWumpa = 19,
        SpritePickupCrystal = 20,
        SpriteCrystal = 21,
        SpriteAmmo = 22,
        SpriteAutosave = 23,
        SpriteClock = 24,
        SpriteBarStart = 25,
        SpriteBarGap = 26,
        SpriteBarPiece = 27,
        SpriteBarEnd = 28,
        SpriteLockedLevel = 29,
        SpriteLevelTitles = 30,
        SpriteCount = 46,
    };

    static constexpr u32 HudIconBoss = 0;
    static constexpr u32 HudIconWhackaworm = 1;
    static constexpr u32 HudIconGauge = 2;
    static constexpr u32 HudIcons = 3;

    u8 pickupSprite;
    u8 wumpaToAdd;
    PickupGem pickupGem;
    OlegPictureState pictures[Pictures];
    u32 savingShown;
    s32 wumpaDelay;
    CurveScaleEffect pulse;
    SlideEffect slide;
    SpinEffect spin;
    RockEffect rock;
    GameProgress* progress;
    Font* font;
    String pictureName;
    ButtonBindings bindings;
    MenuInput input;
    MenuDrawer drawers[9];
    MenuSounds sounds;
    MenuPage* pages[18];
    alignas(8) u8 material[0x70];
    void* particleShader;
    Sprite particleSprite;
    Vector4Curve particleColours;
    Vector2Curve particleSizes;
    FloatCurve particleTurns[2];
    Emitter2D emitters[8];
    SparkleEffect sparkle;
    struct MaterialResource* hudIcons[HudIcons];
    Sprite sprites[SpriteCount];
    Sprite tiles[8];
    TextLine textLine;
    SpriteWidget letterboxTop;
    SpriteWidget letterboxBottom;
    SpriteWidget fader;
    SpriteWidget bottomTextBackdrop;
    StringLabel bottomText;
    SpriteWidget dimmer;
    RingWidget menuRings;
    RingWidget menuPanel;
    Label backHint;
    Label cancelHint;
    Label selectHint;
    Label pagesLeftHint;
    Label pagesRightHint;
    MenuWidget optionsMenu;
    RingWidget optionsPanel;
    MenuWidget screenPositionMenu;
    Label screenPositionHint;
    MenuWidget mainMenu;
    SpriteWidget titleLogo;
    MenuWidget pauseMenu;
    MenuWidget disableAutosaveMenu;
    Label disableAutosaveTitle;
    MenuWidget quitMenu;
    Label quitTitle;
    Label noControllerText;
    Label discErrorTitle;
    Label discErrorText;
    Label autosaveOffTitle;
    Label autosaveOffText;
    MenuWidget autosaveOffMenu;
    Label autosaveOnTitle;
    Label autosaveOnText;
    SpriteWidget autosaveOnIcon;
    MenuWidget autosaveOnMenu;
    Label autosaveFailedText;
    MenuWidget autosaveFailedMenu;
    Label fourthNoticeTitle;
    Label fourthNoticeText;
    MenuWidget fourthNoticeMenu;
    RingWidget wumpaRing;
    RingWidget livesRing;
    RingWidget crystalRing;
    RingWidget completionRing;
    RingWidget gemArc;
    SpriteWidget levelPicture;
    StringLabel completionText;
    StringLabel wumpaText;
    SpriteWidget wumpaSprite;
    StringLabel livesText;
    SpriteWidget livesSprite;
    StringLabel crystalText;
    SpriteWidget crystalSprite;
    SpriteWidget* gemSprites[6];
    MenuWidget levelsMenus[4];
    Label levelName;
    RingWidget levelNamePanel;
    MenuWidget extrasMenu;
    RingWidget extrasPanel;
    SpriteWidget extrasLogo;
    Label nextHint;
    MenuWidget gameOverMenu;
    StringLabel saveMessage;
    StringLabel saveChoicesMessage;
    MenuWidget saveChoicesMenu;
    StringLabel saveSlotsTitle;
    RingWidget saveSlotsPanel;
    MenuWidget saveSlotsMenu;
    Label autosavingText;
    SpriteWidget autosavingIcon;
    StringLabel timedCountText;
    SpriteWidget timedCountIcon;
    StringLabel timeText;
    SpriteWidget clockIcon;
    HudBarWidget healthBar;
    SliderWidget slider;
    StringLabel hudWumpaText;
    SpriteWidget hudWumpaSprite;
    StringLabel hudLivesText;
    SpriteWidget hudLivesSprite;
    SpriteWidget extraLifeHead;
    SpriteWidget pickupIcon;
    StringLabel ammoText;
    SpriteWidget ammoIcon;
    SpriteWidget blackout;
    TiledPicture screenPicture;
    SpriteWidget loadingLogo;
    Label loadingText;

    static OLEG* Construct(OLEG* oleg, Font* font, GameProgress* progress) RETAIL(FUN_0016d938);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0016f318);
    void StartUp(PadButtons* pad, Font* font, Font* menuFont, SoundTable* frontEnd) RETAIL(FUN_0016fef0);
    void Reset() RETAIL(FUN_00179f80);
    void Update(TimeClock* clock, GamePad* pad, PlayerCharacter* character) RETAIL(FUN_00171308);
    void PlayPickupEffect(u32 screen) RETAIL(FUN_0016ce38);
    Widget* ScreenWidget(u32 screen)
    {
        s32 index = IndexOf(screens[screen]);
        return index < 0 ? nullptr : widgets[index];
    }

    void WantPicture(u32 picture, u32 wanted)
    {
        pictures[picture].wanted = wanted;
    }

    MenuWidget* ShownMenu() RETAIL(FUN_001715a0);
    void SetUpParticles() RETAIL(FUN_0016d0d0);
    void UpdateHud(PlayerCharacter* character) RETAIL(FUN_00169320);
    void SetHudIcon(u32 slot, const u16* modelId) RETAIL(FUN_00171008);
    void AddLives(s32 lives, u32 celebrated) RETAIL(FUN_00171138);
    void Draw(Renderer* renderer) RETAIL(FUN_0017a1d8);
    void ReleasePicture(u32 picture) RETAIL(FUN_00170bd8);
    void LoadPicture(u32 picture, u32 now) RETAIL(FUN_00170d30);
    void ReadPicture(u32 picture, Stream* stream) RETAIL(FUN_00179ea0);

    void SetUpScreens() RETAIL(FUN_00169d20);
    void SetUpFlatSprites() RETAIL(FUN_0016cc08);
    void SetUpTimeHud() RETAIL(FUN_0016a0f8);
    void SetUpOverlays() RETAIL(FUN_0016a278);
    void SetUpExtras() RETAIL(FUN_0016a518);
    void SetUpMainMenu() RETAIL(FUN_0016a740);
    void SetUpLoadingScreen() RETAIL(FUN_0016a890);
    void SetUpMenuRings() RETAIL(FUN_0016aa58);
    void SetUpLevelsMenus() RETAIL(FUN_0016b718);
    void SetUpOptionsMenu() RETAIL(FUN_0016b938);
    void SetUpPauseMenu() RETAIL(FUN_0016ba38);
    void SetUpSaveScreens() RETAIL(FUN_0016c9f8);
};
CHECK_OFFSET(OLEG, pictures, 0x314);
CHECK_OFFSET(OLEG, pages, 0x760);
CHECK_OFFSET(OLEG, pulse, 0x328);
CHECK_OFFSET(OLEG, progress, 0x390);
CHECK_OFFSET(OLEG, sounds, 0x6F8);
CHECK_OFFSET(OLEG, material, 0x7A8);
CHECK_OFFSET(OLEG, particleSprite, 0x81C);
CHECK_OFFSET(OLEG, particleColours, 0x83C);
CHECK_OFFSET(OLEG, emitters, 0x85C);
CHECK_OFFSET(OLEG, sparkle, 0xAC0);
CHECK_OFFSET(OLEG, sprites, 0xB4C);
CHECK_OFFSET(OLEG, textLine, 0x120C);
CHECK_OFFSET(OLEG, letterboxTop, 0x1240);
CHECK_OFFSET(OLEG, fader, 0x13B8);
CHECK_OFFSET(OLEG, menuRings, 0x1688);
CHECK_OFFSET(OLEG, optionsMenu, 0x1A94);
CHECK_OFFSET(OLEG, autosaveOnIcon, 0x2660);
CHECK_OFFSET(OLEG, fourthNoticeTitle, 0x2908);
CHECK_OFFSET(OLEG, wumpaRing, 0x2ADC);
CHECK_OFFSET(OLEG, gemSprites, 0x3320);
CHECK_OFFSET(OLEG, levelsMenus, 0x3338);
CHECK_OFFSET(OLEG, saveMessage, 0x3A4C);
CHECK_OFFSET(OLEG, autosavingIcon, 0x3EA0);
CHECK_OFFSET(OLEG, timedCountText, 0x3F5C);
CHECK_OFFSET(OLEG, healthBar, 0x420C);
CHECK_OFFSET(OLEG, slider, 0x429C);
CHECK_OFFSET(OLEG, extraLifeHead, 0x45E8);
CHECK_OFFSET(OLEG, blackout, 0x48B8);
CHECK_OFFSET(OLEG, screenPicture, 0x4974);
CHECK_OFFSET(OLEG, loadingText, 0x4ABC);

constexpr u32 PanelRings = 4;
constexpr u32 RingSegments = 1;
constexpr u32 RingSteps = 32;
constexpr u32 QuitTitleText = 0x45;
constexpr u32 DisableAutosaveTitleText = 0x60;
constexpr u32 LevelNameTexts = 0x47;

extern "C"
{
    extern const GccVTableEntry g_OlegVTable[] RETAIL(RendererRelatedInGameController_Methods);
    extern const GccVTableEntry g_PulseEffectVTable[] RETAIL(D_002F5698);
    extern const GccVTableEntry g_SlideEffectVTable[] RETAIL(D_002F55F0);
    extern const GccVTableEntry g_SpinEffectVTable[] RETAIL(D_002F55B8);
    extern const GccVTableEntry g_RockEffectVTable[] RETAIL(D_002F5628);
    extern const GccVTableEntry g_SparkleEffectVTable[] RETAIL(D_002F5660);
    extern const GccVTableEntry g_RadialEmitter2DVTable[] RETAIL(D_002F6D60);
    extern const GccVTableEntry g_HudBarWidgetVTable[] RETAIL(D_002F5438);
    extern const GccVTableEntry g_SliderWidgetVTable[] RETAIL(D_002F53B8);
    extern f32 g_MinusZero RETAIL(D_00309A44);
    extern Vector2 g_OlegTitlePlace RETAIL(D_0030A628);
    extern Vector2 g_OlegMenuPlace RETAIL(D_0030A630);
    extern Vector2 g_OlegListItemsPlace RETAIL(D_0030A638);
    extern Vector2 g_OlegListItemsScale RETAIL(D_0030A640);
    extern Vector2 g_OlegNoticeTitlePlace RETAIL(D_0030A648);
    extern Vector2 g_OlegNoticeTitleScale RETAIL(D_0030A650);
    extern Vector2 g_OlegNoticeTextPlace RETAIL(D_0030A658);
    extern Vector2 g_OlegNoticeTextScale RETAIL(D_0030A660);
    extern Vector2 g_OlegShadowOffset RETAIL(D_0030A610);
    extern u32 g_OlegShadowColour RETAIL(D_0030A618);
    extern u32 g_OlegLetterboxColour RETAIL(D_0030A678);
    extern u32 g_OlegPictureHiddenColour RETAIL(D_0030A700);
    extern u32 g_OlegPictureColour RETAIL(D_0030A708);
    extern u32 g_OlegRingBorderColour RETAIL(D_0030A748);
    extern u32 g_OlegRingEdgeColour RETAIL(D_0030A750);
    extern u32 g_OlegPanelColour RETAIL(D_0030A758);
    extern u32 g_OlegPanelClearColour RETAIL(D_0030A760);
    extern u32 g_OlegGemArcTrimColour RETAIL(D_0030A768);
    extern u32 g_OlegGemArcColour RETAIL(D_0030A770);
    extern u32 g_OlegGemArcClearColour RETAIL(D_0030A778);
    extern Vector4Curve g_OlegPanelColours RETAIL(D_0030A798);
    extern s32 g_OlegMenuRingsTurn RETAIL(D_0030A710);
    extern s32 g_OlegGemArcTurn RETAIL(D_0030A718);
    extern s32 g_OlegMenuMiddleRingsTurn RETAIL(D_0030A720);
    extern s32 g_OlegGemArcLastStart RETAIL(D_0030A728);
    extern s32 g_OlegGemArcLastSpan RETAIL(D_0030A730);
    extern s32 g_OlegGemArcStart RETAIL(D_0030A738);
    extern s32 g_OlegGemArcSpan RETAIL(D_0030A740);
    extern Vector2Curve g_OlegShrinkingShape RETAIL(D_0030A780);
    extern Vector2Curve g_OlegGrowingShape RETAIL(D_0030A788);
    extern Vector4Curve g_OlegGlintColours RETAIL(D_0030A790);
    extern CyclingScale g_BreathingScale RETAIL(D_0030BF10);
    extern const char g_TitlesFolder[] RETAIL(D_002F4938);
    extern const char g_LanguageFolder[] RETAIL(D_002F4950);
    extern const char* const g_LevelTitles[25] RETAIL(D_002E7060);
    extern const char* const g_ScreenPictures[12] RETAIL(D_002E70C8);
    extern const char g_CrashTitle[] RETAIL(D_00309A48);
    extern const char* g_PictureExtension RETAIL(D_003099A0);
    extern const GccVTableEntry g_PictureReaderVTable[] RETAIL(D_002F5390);
    extern const GccVTableEntry g_LevelWidgetVTable[] RETAIL(D_002F50A0);
    extern const GccVTableEntry g_SaveSlotWidgetVTable[] RETAIL(D_002F5180);
    extern const s32 g_AreaLevels[25] RETAIL(D_002E6FD8);
    extern const u8 g_StoryDone[32] RETAIL(D_002E7040);
    extern LevelWidget* g_SparklingLevel RETAIL(D_0030A60C);
    extern f32 g_LevelBobPhase RETAIL(D_0030A608);
    extern Vector4 g_GemColours[6] RETAIL(D_0030BE10);
    extern Vector4 g_CrystalColour RETAIL(D_0030BE70);
    extern u32 g_GemColoursGuard RETAIL(D_0030A600);
    extern u8 g_PickupColoursSet RETAIL(D_0030A604);
    extern Vector2 g_OlegTopBarFrom RETAIL(D_0030A680);
    extern Vector2 g_OlegTopBarTo RETAIL(D_0030A688);
    extern Vector2 g_OlegTopBarHiddenFrom RETAIL(D_0030A690);
    extern Vector2 g_OlegTopBarHiddenTo RETAIL(D_0030A698);
    extern Vector2 g_OlegBottomBarFrom RETAIL(D_0030A6A0);
    extern Vector2 g_OlegBottomBarTo RETAIL(D_0030A6A8);
    extern Vector2 g_OlegBottomBarHiddenFrom RETAIL(D_0030A6B0);
    extern Vector2 g_OlegBottomBarHiddenTo RETAIL(D_0030A6B8);
    extern u32 g_OlegBackdropColour RETAIL(D_0030A6C0);
    extern u32 g_OlegBackdropHiddenColour RETAIL(D_0030A6C8);
    extern u32 g_OlegBottomTextColour RETAIL(D_0030A6D0);
    extern u32 g_OlegBottomTextHiddenColour RETAIL(D_0030A6D8);
    extern Vector2 g_OlegBackdropTo RETAIL(D_0030A6E0);
    extern Vector2 g_OlegBackdropFrom RETAIL(D_0030A6E8);
    extern Vector2 g_OlegBottomTextPlace RETAIL(D_0030A6F0);
    extern Vector2 g_OlegBottomTextScale RETAIL(D_0030A6F8);
    void AddPanelRings(const Vector2* radii, RingWidget* widget) RETAIL(FUN_00169f78);
    CurveScaleEffect* PulseEffectConstruct(CurveScaleEffect* effect) RETAIL(FUN_00167160);

    MenuPage* SaveChoicesPageConstruct(void* memory, SaveManager* manager) RETAIL(FUN_002a2258);
    MenuPage* SaveSlotsPageConstruct(void* memory, SaveManager* manager, MenuWidget* menu) RETAIL(FUN_00164840);
}

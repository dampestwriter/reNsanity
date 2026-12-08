#pragma once

#include "common.h"
#include "game/menus.h"
#include "game/string.h"

class Font;

class OlegPage : public MenuPage
{
public:
    static OlegPage* Construct(OlegPage* page, const char* name, MenuPage* parent) RETAIL(FUN_00166998);
    static OlegPage* ConstructTitled(OlegPage* page, u32 title, MenuPage* parent) RETAIL(FUN_001669e0);
    void Destroy(u32 flags) RETAIL(FUN_00166a28);
};
CHECK_SIZE(OlegPage, 0x50);

class MainMenuPage;

class NewGamePage : public OlegPage
{
public:
    MainMenuPage* owner;

    static NewGamePage* Construct(NewGamePage* page, MainMenuPage* owner) RETAIL(FUN_00166150);
    void Destroy(u32 flags) RETAIL(FUN_00165f10);
    void Entered(u32 player, u32 mode) RETAIL(FUN_00166130);
};
CHECK_SIZE(NewGamePage, 0x54);

class LoadGamePage : public OlegPage
{
public:
    OlegPage* owner;

    static LoadGamePage* Construct(LoadGamePage* page, OlegPage* owner) RETAIL(FUN_001660e0);
    void Destroy(u32 flags) RETAIL(FUN_00165ef0);
    void Entered(u32 player, u32 mode) RETAIL(FUN_001660c0);
};
CHECK_SIZE(LoadGamePage, 0x54);

struct ActionItem : LinkItem
{
    enum Action : u32
    {
        ActionPauseMenu = 0,
        ActionOptions = 1,
        ActionScreenPosition = 2,
        ActionQuit = 3,
        ActionTitle = 4,
        ActionDisableAutosave = 5,
        ActionStopSaving = 6,
        ActionLoad = 7,
        ActionSave = 8,
    };

    u32 action;

    static ActionItem* Construct(ActionItem* item, u32 text, u32 id, u32 action) RETAIL(FUN_00166310);
    void Destroy(u32 flags) RETAIL(FUN_00165f90);
    MenuPage* Activate(u32 player, MenuPage* page) RETAIL(FUN_001636d0);
};
CHECK_SIZE(ActionItem, 0x18);

class MainMenuPage : public OlegPage
{
public:
    NewGamePage newGame;
    LoadGamePage loadGame;

    static MainMenuPage* Construct(MainMenuPage* page) RETAIL(FUN_00165fb8);
    void Destroy(u32 flags) RETAIL(FUN_00165f30);
    void Frame(u32 player, MenuInput* input, MenuSounds* sounds) RETAIL(FUN_00165fb0);
};
CHECK_SIZE(MainMenuPage, 0xF8);

class ScreenPositionPage : public OlegPage
{
public:
    static ScreenPositionPage* Construct(ScreenPositionPage* page, MenuPage* parent) RETAIL(FUN_00166920);
    void Destroy(u32 flags) RETAIL(FUN_001668f8);
    void Frame(u32 player, MenuInput* input, MenuSounds* sounds) RETAIL(FUN_00164238);
    u32 Back(u32 player) RETAIL(FUN_001641a8);
};
CHECK_SIZE(ScreenPositionPage, 0x50);

class UnusedPage : public OlegPage
{
public:
    void Destroy(u32 flags) RETAIL(FUN_001668c0);
    void Entered(u32 player, u32 mode) RETAIL(FUN_001668e8);
    void Left(u32 player, u32 mode) RETAIL(FUN_001668f0);
};

union RestartBits
{
    u32 value;
    struct
    {
        u32 restarts : 1;
        u32 entry : 7;
        u32 unused8 : 24;
    };
};
CHECK_SIZE(RestartBits, 4);

struct RestartItem : ChoiceItem
{
    RestartBits restart;

    static RestartItem* Construct(RestartItem* item, u32 text, u32 id, u32 entry) RETAIL(FUN_00166840);
    void Destroy(u32 flags) RETAIL(FUN_00166360);
    MenuPage* Activate(u32 player, MenuPage* page) RETAIL(FUN_00166808);
};
CHECK_SIZE(RestartItem, 0x54);

class GameOverPage : public OlegPage
{
public:
    static GameOverPage* Construct(GameOverPage* page) RETAIL(FUN_00166380);
    void Destroy(u32 flags) RETAIL(FUN_00167100);
};
CHECK_SIZE(GameOverPage, 0x50);

class DisableAutosavePage : public OlegPage
{
public:
    static DisableAutosavePage* Construct(DisableAutosavePage* page, MenuPage* parent) RETAIL(FUN_00166248);
    void Destroy(u32 flags) RETAIL(FUN_00166220);
    u32 Back(u32 player) RETAIL(FUN_00163640);
};
CHECK_SIZE(DisableAutosavePage, 0x50);

class QuitPage : public OlegPage
{
public:
    static QuitPage* Construct(QuitPage* page, MenuPage* parent) RETAIL(FUN_00166728);
    void Destroy(u32 flags) RETAIL(FUN_00166538);
    u32 Back(u32 player) RETAIL(FUN_00164118);
};
CHECK_SIZE(QuitPage, 0x50);

class NoticePage : public OlegPage
{
public:
    static NoticePage* Construct(NoticePage* page, u32 toPauseMenu, MenuPage* parent) RETAIL(FUN_00166670);
    void Destroy(u32 flags) RETAIL(FUN_00167120);
};
CHECK_SIZE(NoticePage, 0x50);

class UnusedPage2 : public OlegPage
{
public:
    void Destroy(u32 flags) RETAIL(FUN_001661e8);
    void Entered(u32 player, u32 mode) RETAIL(func_00166210);
    void Left(u32 player, u32 mode) RETAIL(func_00166218);
};

class UnusedPage3 : public OlegPage
{
public:
    void Destroy(u32 flags) RETAIL(FUN_00166508);
    void Frame(u32 player, MenuInput* input, MenuSounds* sounds) RETAIL(FUN_00166530);
};

class GameOptionsPage : public OlegPage
{
public:
    void Destroy(u32 flags) RETAIL(FUN_00166a50);
    void Entered(u32 player, u32 mode) RETAIL(FUN_00166a78);
    void Frame(u32 player, MenuInput* input, MenuSounds* sounds) RETAIL(FUN_00166ac0);
    void Left(u32 player, u32 mode) RETAIL(FUN_00166b28);
};
CHECK_SIZE(GameOptionsPage, 0x50);

class GraphicsOptionsPage : public OlegPage
{
public:
    u32 unused50;

    void Destroy(u32 flags) RETAIL(FUN_00166b30);
    void Entered(u32 player, u32 mode) RETAIL(FUN_00166ba0);
    void Frame(u32 player, MenuInput* input, MenuSounds* sounds) RETAIL(FUN_00166b58);
};
CHECK_SIZE(GraphicsOptionsPage, 0x54);

class SoundOptionsPage : public OlegPage
{
public:
    static SoundOptionsPage* Construct(SoundOptionsPage* page, MenuPage* parent) RETAIL(FUN_001646c8);
    void Destroy(u32 flags) RETAIL(FUN_00166be8);
    void Entered(u32 player, u32 mode) RETAIL(FUN_00166c98);
    void Frame(u32 player, MenuInput* input, MenuSounds* sounds) RETAIL(FUN_00166db8);
    void Left(u32 player, u32 mode) RETAIL(FUN_00166ec8);
};
CHECK_SIZE(SoundOptionsPage, 0x50);

class OptionsPage : public OlegPage
{
public:
    GameOptionsPage game;
    GraphicsOptionsPage graphics;
    SoundOptionsPage sound;

    static OptionsPage* Construct(OptionsPage* page, MenuPage* parent) RETAIL(FUN_00164418);
    void Destroy(u32 flags) RETAIL(FUN_00166c10);
    u32 Back(u32 player) RETAIL(FUN_00164348);
};
CHECK_SIZE(OptionsPage, 0x144);

class SaveGamePage : public OlegPage
{
public:
    OlegPage* owner;

    void Destroy(u32 flags) RETAIL(FUN_001661a0);
    void Entered(u32 player, u32 mode) RETAIL(FUN_001661c0);
};
CHECK_SIZE(SaveGamePage, 0x54);

class PausePage : public OlegPage
{
public:
    SaveGamePage saveGame;
    LoadGamePage loadGame;
    QuitPage quit;

    static PausePage* Construct(PausePage* page, PadButtons* pad, Font* font) RETAIL(FUN_00163ee8);
    void Destroy(u32 flags) RETAIL(FUN_00166558);
    void Frame(u32 player, MenuInput* input, MenuSounds* sounds) RETAIL(FUN_001665c0);
};
CHECK_SIZE(PausePage, 0x148);

struct GalleryItem : LinkItem
{
    u8 first;
    u8 last;
    u8 unused16[2];
    String name;

    void Destroy(u32 flags) RETAIL(FUN_001653c8);
    MenuPage* Activate(u32 player, MenuPage* page) RETAIL(func_00165408);
};
CHECK_SIZE(GalleryItem, 0x24);

struct MovieItem : LinkItem
{
    u32 movie;

    static MovieItem* Construct(MovieItem* item, u32 text, u32 id, u32 movie) RETAIL(FUN_00165370);
    void Destroy(u32 flags) RETAIL(FUN_001650b8);
    MenuPage* Activate(u32 player, MenuPage* page) RETAIL(func_00165330);
};
CHECK_SIZE(MovieItem, 0x18);

class GemExtrasPage : public OlegPage
{
public:
    u32 gem;

    void ShowFound();
};
CHECK_SIZE(GemExtrasPage, 0x54);

class BossesPage : public GemExtrasPage
{
public:
    static BossesPage* Construct(BossesPage* page, u32 gem, MenuPage* parent) RETAIL(FUN_001654f8);
    void Destroy(u32 flags) RETAIL(FUN_001650d8);
    void Entered(u32 player, u32 mode) RETAIL(FUN_00165468);
};

class ConceptPage : public GemExtrasPage
{
public:
    static ConceptPage* Construct(ConceptPage* page, u32 gem, MenuPage* parent) RETAIL(FUN_001656a8);
    void Destroy(u32 flags) RETAIL(FUN_001650f8);
    void Entered(u32 player, u32 mode) RETAIL(FUN_00165618);
};

class EnemiesPage : public GemExtrasPage
{
public:
    static EnemiesPage* Construct(EnemiesPage* page, u32 gem, MenuPage* parent) RETAIL(FUN_00165868);
    void Destroy(u32 flags) RETAIL(FUN_00165118);
    void Entered(u32 player, u32 mode) RETAIL(FUN_001657d8);
};

class MoviesPage : public GemExtrasPage
{
public:
    static MoviesPage* Construct(MoviesPage* page, u32 gem, MenuPage* parent) RETAIL(FUN_00165a58);
    void Destroy(u32 flags) RETAIL(FUN_00165138);
    void Entered(u32 player, u32 mode) RETAIL(FUN_00165998);
};

class StoryboardsPage : public GemExtrasPage
{
public:
    static StoryboardsPage* Construct(StoryboardsPage* page, u32 gem, MenuPage* parent) RETAIL(FUN_00165bf0);
    void Destroy(u32 flags) RETAIL(FUN_00165158);
    void Entered(u32 player, u32 mode) RETAIL(FUN_00165b60);
};

class UnseenPage : public GemExtrasPage
{
public:
    static UnseenPage* Construct(UnseenPage* page, u32 gem, MenuPage* parent) RETAIL(FUN_00165dc0);
    void Destroy(u32 flags) RETAIL(FUN_00165178);
    void Entered(u32 player, u32 mode) RETAIL(FUN_00165d30);
};

class ExtrasPage : public OlegPage
{
public:
    BossesPage bosses;
    ConceptPage conceptArt;
    EnemiesPage enemies;
    MoviesPage movies;
    StoryboardsPage storyboards;
    UnseenPage unseen;

    static ExtrasPage* Construct(ExtrasPage* page) RETAIL(FUN_001633c8);
    void Destroy(u32 flags) RETAIL(FUN_00165198);
    void Entered(u32 player, u32 mode) RETAIL(FUN_00165228);
};
CHECK_SIZE(ExtrasPage, 0x248);

class LevelWidget;
class MenuWidget;
class RingWidget;
class SaveSlotWidget;
struct SaveManager;

class SaveCodePage : public MenuPage
{
public:
    SaveManager* manager;

    static SaveCodePage* Construct(SaveCodePage* page, SaveManager* manager) RETAIL(FUN_002a80a8);
    void AddItems() RETAIL(FUN_002a8018);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002a98a0);
    void ShowSlotItems(s32 mode, u32 saving) RETAIL(FUN_002a20a8);
};
CHECK_SIZE(SaveCodePage, 0x54);

class SaveChoicesPage : public SaveCodePage
{
public:
    void Destroy(u32 destroyFlags) RETAIL(FUN_002a7930);
    void ShowItems(s32 mode, u32 saving) RETAIL(FUN_002a2460);
};
CHECK_SIZE(SaveChoicesPage, 0x54);

struct SaveCodeItem : LinkItem
{
    enum Answer : u32
    {
        AnswerChoose = 0,
        AnswerBack = 1,
        AnswerContinue = 2,
    };

    SaveManager* manager;
    u32 answer;
    s32 message;

    MenuPage* Activate(u32 player, MenuPage* page) RETAIL(func_002A80F8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002a7ff8);
    void Entered(u32 player, u32 mode) RETAIL(func_002A8230);
};
CHECK_SIZE(SaveCodeItem, 0x20);

class SaveSlotsPage : public SaveCodePage
{
public:
    u32 count;
    SaveSlotWidget** widgets;
    RingWidget** rings;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00167008);
};
CHECK_SIZE(SaveSlotsPage, 0x60);

class LevelsPage : public OlegPage
{
public:
    static constexpr u32 Slots = 5;

    LevelWidget* levels[Slots];
    RingWidget* rings[Slots];

    static LevelsPage* Construct(LevelsPage* page, u32 world, MenuWidget* menu) RETAIL(FUN_001638c0);
    void Destroy(u32 flags) RETAIL(FUN_00166458);
};
CHECK_SIZE(LevelsPage, 0x78);

extern "C"
{
    extern const GccVTableEntry g_OlegPageVTable[] RETAIL(D_002F4610);
    extern const GccVTableEntry g_LevelsPageVTable[] RETAIL(D_002F3FD0);
    extern const GccVTableEntry g_GalleryItemVTable[] RETAIL(D_002F42F0);
    extern const GccVTableEntry g_MovieItemVTable[] RETAIL(D_002F4598);
    extern const GccVTableEntry g_BossesPageVTable[] RETAIL(D_002F4548);
    extern const GccVTableEntry g_ConceptPageVTable[] RETAIL(D_002F44F8);
    extern const GccVTableEntry g_EnemiesPageVTable[] RETAIL(D_002F44A8);
    extern const GccVTableEntry g_MoviesPageVTable[] RETAIL(D_002F4458);
    extern const GccVTableEntry g_StoryboardsPageVTable[] RETAIL(D_002F4408);
    extern const GccVTableEntry g_UnseenPageVTable[] RETAIL(D_002F43B8);
    extern const GccVTableEntry g_ExtrasPageVTable[] RETAIL(D_002F4368);
    extern const GccVTableEntry g_PausePageVTable[] RETAIL(D_002F3EE0);
    extern const GccVTableEntry g_SaveGamePageVTable[] RETAIL(D_002F4138);
    extern const GccVTableEntry g_OptionsPageVTable[] RETAIL(D_002F3D00);
    extern const GccVTableEntry g_GameOptionsPageVTable[] RETAIL(D_002F3DF0);
    extern const GccVTableEntry g_GraphicsOptionsPageVTable[] RETAIL(D_002F3DA0);
    extern const GccVTableEntry g_SoundOptionsPageVTable[] RETAIL(D_002F3D50);
    extern const GccVTableEntry g_RestartItemVTable[] RETAIL(D_002F4020);
    extern const GccVTableEntry g_GameOverPageVTable[] RETAIL(D_002F4750);
    extern const GccVTableEntry g_DisableAutosavePageVTable[] RETAIL(D_002F4098);
    extern const GccVTableEntry g_QuitPageVTable[] RETAIL(D_002F3F30);
    extern const GccVTableEntry g_NoticePageVTable[] RETAIL(D_002F4700);
    extern const GccVTableEntry g_ScreenPositionPageVTable[] RETAIL(D_002F3E40);
    extern const GccVTableEntry g_MainMenuPageVTable[] RETAIL(D_002F4200);
    extern const GccVTableEntry g_NewGamePageVTable[] RETAIL(D_002F4250);
    extern const GccVTableEntry g_LoadGamePageVTable[] RETAIL(D_002F42A0);
    extern const GccVTableEntry g_ActionItemVTable[] RETAIL(D_002F4188);
    extern const GccVTableEntry g_SaveCodePageVTable[] RETAIL(D_00306930);
    extern const GccVTableEntry g_SaveChoicesPageVTable[] RETAIL(D_003064C8);
    extern const GccVTableEntry g_SaveCodeItemVTable[] RETAIL(D_003063A0);
    MenuItem* ConstructSaveCodeItem(void* item, u32 value, u32 id, u32 operation, SaveManager* manager) RETAIL(FUN_002a81b8);
    extern const GccVTableEntry g_SaveSlotsPageVTable[] RETAIL(D_002F3CB0);

    void InitOlegPagesModule(u32 initialize, u32 priority) RETAIL(FUN_00164b88);
    void ConstructOlegPagesModule() RETAIL(FUN_00167140);
}

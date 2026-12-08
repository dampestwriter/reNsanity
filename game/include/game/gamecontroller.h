#pragma once

#include "common.h"
#include "game/camerarig.h"
#include "game/font.h"
#include "game/language.h"
#include "game/instances.h"
#include "game/oleg.h"
#include "game/sound.h"
#include "game/view.h"

class MemoryStream;
struct ChunkManager;
struct InstanceContext;
struct GamePad;
struct GameResources;
struct Renderer;
struct TimeClock;

union GameControllerStates
{
    u64 value;
    struct
    {
        u64 unused0 : 16;
        u64 unused16 : 1;
        u64 unused17 : 2;
        u64 camera : 4;
        u64 entry : 4;
        u64 pauseReason : 4;
        u64 startPressed : 1;
        u64 returnState : 6;
        u64 lastState : 6;
        u64 state : 6;
        u64 nextState : 6;
        u64 notices : 4;
        u64 savingStep : 4;
    };
};
CHECK_SIZE(GameControllerStates, 8);

union GameControllerFlags
{
    u32 value;
    struct
    {
        u32 bottomText : 1;
        u32 queuesFiles : 1;
        u32 noMenus : 1;
        u32 unused3 : 1;
        u32 unused4 : 1;
        u32 unused5 : 8;
        u32 galleryLast : 8;
        u32 galleryShown : 8;
        u32 unused29 : 3;
    };
};
CHECK_SIZE(GameControllerFlags, 4);

struct GameController
{
    enum State : u32
    {
        StateWaitingForLoader = 0,
        StateStarting = 1,
        StateWaitingForPad = 2,
        StateCheckingCard = 3,
        StateVivendiLogo = 4,
        StateTravellersTalesLogo = 5,
        StateLoadingTitle = 6,
        StateTitle = 7,
        StateMainMenu = 8,
        StateLoadingLevel = 9,
        StateNewGame = 10,
        StateStartingPlay = 11,
        StatePlaying = 12,
        StateWatching = 13,
        StateMovie = 14,
        StatePaused = 15,
        StateGallery = 16,
        StateWaiting = 17,
        StateGameOver = 18,
        StateCredits = 19,
        StateRestartingTitle = 20,
        StateFadingOut = 21,
        StateRestarting = 22,
        NoState = 24,
    };

    enum PauseReasons : u32
    {
        ReasonNone = 0,
        ReasonStart = 1,
        ReasonNoPad = 2,
        ReasonDiscError = 3,
        ReasonAutosaveOff = 4,
        ReasonAutosaveOn = 5,
        ReasonAutosaveFailed = 6,
        ReasonFourthNotice = 7,
        ReasonQuitting = 8,
        ReasonFirstLevels = 9,
        ReasonExtras = 13,
    };

    enum Notice : u32
    {
        NoticeAutosaveOff = 0x1,
        NoticeAutosaveOn = 0x2,
        NoticeAutosaveFailed = 0x4,
        NoticeFourth = 0x8,
    };

    enum SavingStep : u32
    {
        SavingNone = 0,
        SavingWait = 1,
        SavingSaved = 2,
        SavingSavedShown = 3,
        SavingLoaded = 4,
        SavingNewGameLoaded = 5,
        SavingPaused = 6,
    };

    enum Camera : u32
    {
        CameraFollow = 0,
        CameraGameRig = 3,
        CameraCutsceneRig = 4,
    };

    MemoryStream* texts[TextFiles];
    GameControllerStates states;
    GameControllerFlags flags;
    s32 hudDelay;
    s32 frame;
    s32 movieFrame;
    s32 stateFrame;
    s32 stateTime;
    s32 saveTime;
    Renderer* renderer;
    ChunkManager* chunkManager;
    void* unused34;
    GameResources* resources;
    GamePad* pad;
    GamePad* secondPad;
    SoundTable frontEndSounds;
    s32 movieDelay;
    u32 movie;
    String gallery;
    Font font;
    RenderView view;
    GameCameraRig camera;
    CutsceneCameraRig cutsceneCamera;
    GameProgress progress;
    SaveController saveController;
    OLEG oleg;
    CreditsRoll* credits;
    u8 unused5134[0x5140 - 0x5134];

    u32 State() const
    {
        return static_cast<u32>(states.state);
    }

    u32 NextState() const
    {
        return static_cast<u32>(states.nextState);
    }

    void SetNextState(u32 state)
    {
        states.nextState = state;
    }

    static GameController* Construct(GameController* controller, GamePad* pad, s32 secondPad, Renderer* renderer,
                                     ChunkManager* chunks, void* factory, GameResources* resources) RETAIL(FUN_00175808);
    u32 Update(u32 keepFreed) RETAIL(FUN_00177278);
    u32 UpdateSaving(TimeClock* clock) RETAIL(FUN_001731c0);
    void SetSavingStep(u32 step)
    {
        states.savingStep = step;
    }

    u32 ReturnToPauseMenu() RETAIL(FUN_0017b860);
    u32 QuitToTitle() RETAIL(FUN_0017b990);
    u32 StopSaving() RETAIL(FUN_0017be18);
    u32 LoadForNewGame() RETAIL(FUN_0017c018);
    u32 LoadSavedGame() RETAIL(FUN_0017bf38);
    u32 SaveFromPause() RETAIL(FUN_0017c0f8);
    u32 RequestRestart(u32 entry) RETAIL(FUN_0017b738);
    void FinishSaveDue();
    void StartSaveDue();
    u32 FinishSaving() RETAIL(FUN_0017b640);
    u32 RequestNewGame(u32 flagged) RETAIL(FUN_00175e50);
    u32 RequestSavedLevel(u32 flagged) RETAIL(FUN_001760e0);
    u32 PlayMovie(TimeClock* clock, s32 delay, u32 index, u32 skippable, u8* skipped) RETAIL(FUN_00172ae8);
    u32 RequestMovie(s32 delay, u32 index) RETAIL(FUN_0017b9d0);
    u32 RequestRandomMovie(s32 delay, u32 first, u32 last) RETAIL(FUN_0017ba18);
    u32 MovieEnded() RETAIL(FUN_0017bae8);
    void BackToPauseMenu() RETAIL(FUN_00176270);
    u32 PausePage() RETAIL(FUN_001764a0);
    u32 ShowBottomText(s32 duration) RETAIL(FUN_00176db0);
    u32 HideBottomText(s32 duration) RETAIL(FUN_0017bbe0);
    u32 StartCutscene(s32 duration) RETAIL(FUN_00176b78);
    u32 EndCutscene(s32 duration) RETAIL(FUN_00176cb8);
    u32 EnableBossMode(f32 barLength, u32 health, const u16* icon) RETAIL_N32(FUN_00176e60);
    u32 ExitBossMode() RETAIL(FUN_0017bc38);
    u32 StartWhackaworm(s32 time, u32 total, const u16* icon) RETAIL(FUN_00176f50);
    u32 EndWhackaworm() RETAIL(FUN_0017bcb8);
    u32 RestartFromCheckpoint() RETAIL(FUN_0017b7b8);
    u32 ForceGameOver() RETAIL(FUN_0017b8d0);
    u32 PlayCredits() RETAIL(FUN_0017b930);
    u32 Autosave(Checkpoint* checkpoint) RETAIL(FUN_00177048);
    void DisablePlayerControl(u32 unfollow) RETAIL(FUN_0017c310);
    void UnlinkCharacter(InstanceContext* instance) RETAIL(FUN_0017b6b8);
    void HoldPlayer() RETAIL(FUN_00178150);
    void ReleasePlayer(u32 resume) RETAIL(FUN_00178290);

    void BeginFrame() RETAIL(FUN_0017c1e0);
    void SetView(u32 playingMovie) RETAIL(FUN_0017c200);
    void EndFrame() RETAIL(FUN_0017c228);
    void Draw(u32 playingMovie) RETAIL(FUN_00177a18);

    u32 WaitingForPad(TimeClock* clock) RETAIL(FUN_00173bc8);
    u32 CheckingCard(TimeClock* clock) RETAIL(FUN_00173c80);
    u32 MainMenu(TimeClock* clock) RETAIL(FUN_00174130);
    u32 Watching(TimeClock* clock) RETAIL(FUN_00174f78);
    u32 FadingOut(TimeClock* clock) RETAIL(FUN_001754f8);
    u32 LoadingTitle(TimeClock* clock) RETAIL(FUN_00173d10);
    u32 Title(TimeClock* clock) RETAIL(FUN_00173f60);
    u32 LoadingLevel(TimeClock* clock) RETAIL(FUN_00174268);
    u32 Playing(TimeClock* clock) RETAIL(FUN_00174a90);
    u32 DisableCharacter(u32 character, u32 played, u32 unfollow) RETAIL(FUN_00178040);
    u32 SwitchCharacter(u32 character, u32 played, u32 unfollow) RETAIL(FUN_00177ba8);
    void EnableCharacters(u32 unfollow) RETAIL(FUN_0017c248);
    u32 SwitchToCharacterInFocus() RETAIL(FUN_001771b0);
    u32 Paused(TimeClock* clock) RETAIL(FUN_00174ca8);
    u32 GameOver(TimeClock* clock) RETAIL(FUN_00175048);
    u32 NewGame(TimeClock* clock) RETAIL(FUN_001744a0);
    u32 ShowPictureScreen(u32 screen) RETAIL(FUN_00172d10);
    void ResetGame(u32 entry) RETAIL(FUN_00172fc8);
    u32 PauseReason(TimeClock* clock, u32 paused) RETAIL(FUN_001766d0);
    u32 Starting(TimeClock* clock) RETAIL(FUN_00173a38);
    void LoadTexts() RETAIL(FUN_001729d0);
    u32 LoadGlobalResources() RETAIL(LoadGlobalResources);
    u32 StartingPlay(TimeClock* clock) RETAIL(FUN_001745f8);
    u32 Gallery(TimeClock* clock) RETAIL(FUN_00174dd0);
    u32 RequestGallery(s32 delay, const char* name, u32 first, u32 last) RETAIL(FUN_0017bd38);
    u32 Credits(TimeClock* clock) RETAIL(FUN_001751a0);
    u32 Restarting(TimeClock* clock) RETAIL(FUN_00175658);
};
CHECK_OFFSET(GameController, states, 0x8);
CHECK_OFFSET(GameController, renderer, 0x2C);
CHECK_OFFSET(GameController, frontEndSounds, 0x44);
CHECK_OFFSET(GameController, movieDelay, 0x5C);
CHECK_OFFSET(GameController, font, 0x70);
CHECK_OFFSET(GameController, progress, 0x500);
CHECK_OFFSET(GameController, saveController, 0x5A4);
CHECK_OFFSET(GameController, oleg, 0x5E0);
CHECK_SIZE(GameController, 0x5140);

union GameMovieBits
{
    u32 value;
    struct
    {
        u32 widescreen : 1;
        u32 audioChannels : 3;
        u32 width : 12;
        u32 height : 12;
        u32 unused28 : 4;
    };
};
CHECK_SIZE(GameMovieBits, 4);

struct GameMovie
{
    enum Index : u32
    {
        TravellersTales = 0,
        Intro = 1,
        Attract = 13,
        FirstBonus = 14,
        Complete = 18,
        Vivendi = 19,
        Count = 20,
    };

    const char* file;
    GameMovieBits bits;
};

extern "C"
{
    extern String g_StartChunkPath RETAIL(G_StartChunk_Path);
    extern String g_PostCreditsChunkPath RETAIL(G_PostCreditsChunk_Path);
    extern u32 g_CreditsTrack RETAIL(D_00309A90);
    extern f32 g_CreditsTrackTime RETAIL(D_00309A94);
    extern Vector2 g_FontSize RETAIL(D_0030A7A8);
    extern Vector2 g_SmallFontSize RETAIL(D_0030A7B0);
    extern const GameMovie g_Movies[GameMovie::Count] RETAIL(D_002E70F8);
    extern GameController* G_GameController;
    extern GameController* g_ConditionsGameController RETAIL(G_GameController_0030988C);
    extern GameController* g_AgentNodesGameController RETAIL(G_GameController_00309890);
    extern GameController* g_AgentsGameController RETAIL(G_GameController_00309914);
    extern GameController* g_OlegGameController RETAIL(G_GameController_00309950);

    void MakeFlatBoxHull() RETAIL(FUN_00141210);
    InstanceContext* ShowCamera(GameController* controller, u32 camera, u32 reset) RETAIL(FUN_001759e0);
    void BlendToCamera(GameController* controller, u32 camera, const s32* ticks, u32 reset, u32 curve) RETAIL(FUN_00175d10);
    u32 CrateGivesSecondContents(void* chooser) RETAIL(FUN_00179690);
    s32 CrateContentsCount(void* chooser, u32 least, u32 most) RETAIL(GetInstanceAmountSpawn);
    void InitFreedMemory() RETAIL(FUN_0015b9d0);
    extern s32 g_CountedInstances RETAIL(D_0030A0FC);
    void StepPickupSpin(TimeClock* clock) RETAIL(FUN_0011e428);
    void SetSoundListener(ReferencedObject* object) RETAIL(FUN_001e5fa8);
    void ReleaseFreedMemory() RETAIL(FUN_0015bc30);
    extern struct ScreenModel* g_FreedBlocks[1024] RETAIL(D_003D1EF0);
    extern struct ScreenModel* g_LastFreedBlocks[1024] RETAIL(D_003D2EF0);
    extern s32 g_FreedBlockCount RETAIL(D_0030AABC);
    extern s32 g_LastFreedBlockCount RETAIL(D_0030AAC0);
    extern struct Material* g_AddingSkidMaterial RETAIL(D_00309924);
    extern struct Material* g_SubtractingSkidMaterial RETAIL(D_00309928);
}

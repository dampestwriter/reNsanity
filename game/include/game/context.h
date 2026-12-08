#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/archive.h"
#include "game/resources.h"
#include "game/string.h"

struct GameController;
struct GamePad;

class GameContextPrototype
{
public:
    enum Slot : u32
    {
        LanguageChangedSlot = 1,
        StartGameSlot = 2,
        GameBeginFrameSlot = 3,
        GameUpdateSlot = 4,
        GameEndFrameSlot = 5,
        GameRenderSlot = 6,
        UpdateSlot = 7,
    };

    u8 unused00;
    f32 unused04;
    u32 clearColor;
    char* chunksPath;
    u32 unused10;
    void* unused14;
    const GccVTableEntry* vtable;

    static GameContextPrototype* Construct(GameContextPrototype* context) RETAIL(FUN_001816f8);

    void StartUp() RETAIL(FUN_00181880);
    void BeginFrame(bool playingMovie) RETAIL(FUN_0017d9a8);
    void EndFrame(bool playingMovie) RETAIL(FUN_00181968);
    void Render(bool playingMovie) RETAIL(MainRender);

    void LanguageChangedPrototype(u32 language) RETAIL(FUN_001816f0);
    void UpdatePrototype(bool playingMovie) RETAIL(FUN_0017db88);

    void LanguageChanged(u32 language)
    {
        CallVirtual<void>(this, vtable, LanguageChangedSlot, language);
    }

    void Update(bool playingMovie)
    {
        CallVirtual<void>(this, vtable, UpdateSlot, playingMovie);
    }

    void StartGame()
    {
        CallVirtual<void>(this, vtable, StartGameSlot);
    }

    void GameBeginFrame(bool playingMovie)
    {
        CallVirtual<void>(this, vtable, GameBeginFrameSlot, playingMovie);
    }

    void GameUpdate(bool playingMovie)
    {
        CallVirtual<void>(this, vtable, GameUpdateSlot, playingMovie);
    }

    void GameEndFrame(bool playingMovie)
    {
        CallVirtual<void>(this, vtable, GameEndFrameSlot, playingMovie);
    }

    void GameRender(bool playingMovie)
    {
        CallVirtual<void>(this, vtable, GameRenderSlot, playingMovie);
    }
};
CHECK_SIZE(GameContextPrototype, 0x1C);
CHECK_OFFSET(GameContextPrototype, vtable, 0x18);

union GameContextFlags
{
    u32 value;
    struct
    {
        u32 unused0 : 3;
        u32 colourFilter : 1;
        u32 unused4 : 2;
        u32 queuesFiles : 1;
        u32 takesNoObjects : 1;
        u32 givesLoadingMode : 1;
        u32 loadingMode : 4;
        u32 unused13 : 19;
    };
};
CHECK_SIZE(GameContextFlags, 4);

class GameContext : public GameContextPrototype
{
public:

    enum Builder : u32
    {
        BuilderObjects,
        BuilderBehaviours,
        BuilderCommands,
        BuilderConditions,
        BuilderMaths,
        BuilderModels,
        BuilderScenery,
        Builders,
    };

    enum MoreBuilder : u32
    {
        BuilderCameras,
        BuilderSounds,
        BuilderChunkLinks,
        MoreBuilders,
    };

    GameContextFlags flags;
    String startChunk;
    StringList preloadChunks;
    u32 unused3C;
    String archivePath;
    GameResources resources;
    const GccVTableEntry* builders[Builders];
    u8 instanceFactory[0xD4 - 0xAC];
    const GccVTableEntry* moreBuilders[MoreBuilders];
    s32 firstFrameStamp;
    GamePad* mainPad;
    GamePad* secondPad;
    void* chunkManager;
    GameController* gameController;
    u32 objectUpdateCutoffRoot;
    u32 modelUpdateCutoffRoot;

    static GameContext* Construct(GameContext* context) RETAIL(GameContextConstructor);

    void LanguageChanged(u32 language) RETAIL(FUN_001004c8);
    void StartGame() RETAIL(FUN_00100698);
    void GameBeginFrame(bool playingMovie) RETAIL(FUN_001014e0);
    void GameUpdate(bool playingMovie) RETAIL(FUN_00100b98);
    void GameRender(bool playingMovie) RETAIL(FUN_00101500);
    void GameEndFrame(bool playingMovie) RETAIL(FUN_00100cc8);
    void PreloadChunks() RETAIL(FUN_00100100);
};
CHECK_SIZE(GameContext, 0xFC);
CHECK_OFFSET(GameContext, startChunk, 0x20);
CHECK_OFFSET(GameContext, preloadChunks, 0x2C);
CHECK_OFFSET(GameContext, resources, 0x4C);
CHECK_OFFSET(GameContext, builders, 0x90);
CHECK_OFFSET(GameContext, instanceFactory, 0xAC);
CHECK_OFFSET(GameContext, moreBuilders, 0xD4);
CHECK_OFFSET(GameContext, archivePath, 0x40);
CHECK_OFFSET(GameContext, firstFrameStamp, 0xE0);
CHECK_OFFSET(GameContext, mainPad, 0xE4);

enum GameState : s32
{
    GameStateStarting = 0,
    GameStateRunning = 1,
    GameStatePausing = 2,
    GameStatePaused = 3,
    GameStateResuming = 4,
    GameStateQuitting = 5,
};

extern "C"
{
    extern GameContext* g_GameContext;
    extern GameState g_GameState RETAIL(G_GameState_);
    void PauseGame() RETAIL(FUN_00181b90);
    void ResumeGame() RETAIL(FUN_00181bc8);

    GameContext* CreateGameContext(u32 argumentCount, char** arguments);
    GameContext* ParseArguments(u32 argc, char** argv);
    bool ContextIsOption(GameContext* context, const char* argument, const char* option) RETAIL(StringEqualToRB);
    bool ContextGetOptionValue(GameContext* context, const char* argument, const char* option, String* value)
        RETAIL(GetArchivePath);

    bool BackgroundWork(bool budgeted) RETAIL(FUN_0017ddc8);
}

struct UpdateRate
{
    static constexpr u16 NoCutoff = 0xFFFF;
    static constexpr u32 RarestMask = 0xFFFF;
    static constexpr u32 NoCount = 0xFFFFFFFF;

    u16 grace;
    u16 cutoff;
    f32 slope;
};
CHECK_SIZE(UpdateRate, 8);

extern "C"
{
    void MakeRate(UpdateRate* rate, u8 graceRoot, u8 cutoffRoot, u32 steps) RETAIL(FUN_001011d8);
}

extern "C"
{
    extern UpdateRate g_ObjectUpdateRate RETAIL(D_0030A948);
    extern UpdateRate g_ModelUpdateRate RETAIL(D_0030A838);
}

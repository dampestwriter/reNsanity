#pragma once

#include "abi.h"
#include "common.h"
#include "game/instances.h"
#include "game/math.h"
#include "game/reference.h"
#include "game/string.h"

struct ChunkManager;
struct GameProgress;
class Stream;

enum Pairing : u32
{
    PairingAlone = 1,
    PairingHumiliskate = 2,
    PairingRollerbrawl = 3,
    PairingTied = 4,
    Pairing5 = 5,
    PairingHoverboard = 6,
    PairingHoverboardControls = 7,
};

enum GameEntry : u32
{
    EntryNewGame = 0,
    EntryNewGameFromStart = 1,
    EntrySaved = 2,
    EntryCheckpoint = 3,
};

enum PlayMode : u32
{
    PlayNormal = 0,
    PlayHealth = 1,
    PlayTimed = 2,
};

enum Gem : u32
{
    GemBlue = 0,
    GemClear = 1,
    GemGreen = 2,
    GemPurple = 3,
    GemRed = 4,
    GemYellow = 5,
};

union CheckpointBits
{
    u32 value;
    struct
    {
        u32 set : 1;
        u32 used : 1;
        u32 pairing : 4;
        u32 character : 4;
        u32 second : 4;
        u32 unused14 : 18;
    };
};
CHECK_SIZE(CheckpointBits, 4);

struct Checkpoint
{
    CheckpointBits bits;
    String chunk;
    u16 id;
    u8 unused12[0x20 - 0x12];
    InstancePlacement character;
    InstancePlacement second;

    static Checkpoint* Construct(Checkpoint* checkpoint) RETAIL(FUN_0017a760);
    bool Restore(u32 way, GameProgress* progress, ChunkManager* chunks) RETAIL(FUN_00171d00);
    bool Set(u32 pairing, ChunkManager* chunks, InstanceContext* instance, InstanceContext* character, InstanceContext* second)
        RETAIL(FUN_00171ee0);
    bool Release(u32 forget, ChunkManager* chunks, InstanceContext* keep) RETAIL(FUN_0017a898);
    void Clear(u32 way, GameProgress* progress, ChunkManager* chunks) RETAIL(ClearInstancePersistentFlag);
};
CHECK_OFFSET(Checkpoint, character, 0x20);
CHECK_SIZE(Checkpoint, 0x80);

union ProgressCounts
{
    u32 value;
    struct
    {
        u32 wumpa : 7;
        u32 lives : 7;
        u32 mostHealth : 3;
        u32 health : 3;
        u32 countTotal : 6;
        u32 count : 6;
    };
};
CHECK_SIZE(ProgressCounts, 4);

union PlayState
{
    u32 value;
    struct
    {
        u32 mode : 4;
        u32 pairing : 4;
        u32 character : 4;
        u32 second : 4;
        u32 area : 5;
        u32 story : 5;
        u32 open : 5;
        u32 unused31 : 1;
    };
};
CHECK_SIZE(PlayState, 4);

union LevelProgress
{
    u32 value;
    struct
    {
        u32 gems : 8;
        u32 crystal : 1;
        u32 unused9 : 23;
    };
};
CHECK_SIZE(LevelProgress, 4);

struct GameProgress
{
    enum CheckpointSlot : u32
    {
        CheckpointRespawn = 0,
        CheckpointStart = 1,
        CheckpointSaved = 2,
        Checkpoints = 3,
    };

    enum LoadedHow : u32
    {
        LoadedAll = 0,
        LoadedChunk = 1,
        LoadedWithLinks = 2,
    };

    static constexpr u32 NoCharacter = 6;
    static constexpr u32 Levels = 16;
    static constexpr u32 Characters = 6;
    static constexpr u32 Gems = 6;
    static constexpr u32 StartLives = 5;

    ProgressCounts counts;
    PlayState play;
    s32 timePlayed;
    s32 startTime;
    String startChunk;
    String unused1C;
    String unused28;
    LevelProgress levels[Levels];
    f32 barLength;
    s32 timeLimit;
    s32 timeLeft;
    Reference* characters[Characters];
    Checkpoint* checkpoints[Checkpoints];

    static GameProgress* Construct(GameProgress* progress) RETAIL(FUN_00167720);
    Checkpoint* Reset(u32 way, ChunkManager* chunks) RETAIL(FUN_00167a18);
    Checkpoint* Enter(u32 way, String* chunk, u16* place, GameProgress* progress, ChunkManager* chunks) RETAIL(FUN_00167840);
    u32 ChunkLoaded(u32 how, u32 wait) RETAIL(FUN_00167ed8);
    s32 GemsFound(u32 gem) RETAIL(FUN_001796c0);
    u32 Done() RETAIL(FUN_00179700);
    void SetTimePlayed(s32 time) RETAIL(FUN_00179798);
    u32 AddHealth(s32 amount) RETAIL(FUN_001797d0);
    u32 AddToCount(s32 amount) RETAIL(FUN_00179860);
    void ForgetChunks() RETAIL(FUN_00179938);
    u32 LoadStartChunk(ChunkManager* chunks) RETAIL(FUN_001799a8);

    InstanceContext* Instance(u32 character) const
    {
        if (character == NoCharacter)
        {
            return nullptr;
        }

        Reference* reference = characters[character];
        return reference != nullptr ? static_cast<InstanceContext*>(reference->object) : nullptr;
    }
};
CHECK_OFFSET(GameProgress, levels, 0x34);
CHECK_OFFSET(GameProgress, characters, 0x80);
CHECK_SIZE(GameProgress, 0xA4);

union SaveControllerSummary
{
    u32 value;
    struct
    {
        u32 lives : 7;
        u32 crystals : 6;
        u32 done : 7;
        u32 pairing : 4;
        u32 character : 4;
        u32 second : 4;
    };
};
CHECK_SIZE(SaveControllerSummary, 4);

union SaveControllerOptions
{
    u32 value;
    struct
    {
        u32 area : 5;
        u32 story : 5;
        u32 open : 5;
        u32 vibration : 1;
        u32 widescreen : 1;
        u32 musicStereo : 4;
        u32 unused21 : 11;
    };
};
CHECK_SIZE(SaveControllerOptions, 4);

struct SaveController
{
    static constexpr u32 DataSize = 0xF000;

    SaveControllerSummary summary;
    SaveControllerOptions options;
    s32 timePlayed;
    String chunk;
    u16 place;
    u8 unused1A[0x1C - 0x1A];
    Vector2 screenOffset;
    f32 effectsVolume;
    f32 musicVolume;
    u8* data;
    GameProgress* progress;
    u8 unused34[0x3C - 0x34];

    void Read(Stream* stream) RETAIL(FUN_001680b8);
    void Write(Stream* stream) RETAIL(FUN_001681b0);
    void Restore(u32 withData, GameProgress* progress, ChunkManager* chunks) RETAIL(FUN_001682a0);
    void Take(GameProgress* progress, ChunkManager* chunks, Checkpoint* checkpoint) RETAIL(FUN_001684f0);
    void TakeOptions() RETAIL(FUN_00179a10);
};
CHECK_OFFSET(SaveController, screenOffset, 0x1C);
CHECK_OFFSET(SaveController, data, 0x2C);
CHECK_SIZE(SaveController, 0x3C);

extern "C"
{
    s32 TokenArea(u32 token) RETAIL(FUN_00167df0);
    u32 MarkGem(u8* level, u32 gem) RETAIL(FUN_0017a2e8);
    u32 MarkCrystal(u32* level) RETAIL(FUN_0017a2c0);
    u32* ConstructLevelWord(u32* level) RETAIL(FUN_0017a220);
    void ReadLevelWord(u32* level, Stream* stream) RETAIL(FUN_0017a250);
    void WriteLevelWord(const u32* level, Stream* stream) RETAIL(FUN_0017a288);
    s32 TokenGem(u32 token) RETAIL(FUN_0017a318);
    u32 TokenPlayerMode(u32 token) RETAIL(FUN_001798d8);
}

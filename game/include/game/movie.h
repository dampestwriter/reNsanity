#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/string.h"
#include "platform/movie.h"

union MovieControllerFlags
{
    u32 value;
    struct
    {
        u32 audioChannel : 6;
        u32 widescreen : 1;
        u32 soundLent : 1;
        u32 request : 4;
        u32 state : 4;
        u32 unused16 : 16;
    };
};
CHECK_SIZE(MovieControllerFlags, 4);

class GameMovieController
{
public:
    enum Slot : u32
    {
        StartSlot = 1,
        StopSlot = 2,
        StepSlot = 4,
        DrawSlot = 5,
        WaitFrameSlot = 6,
        QueuePictureSlot = 7,
        LendSoundSlot = 8,
        ReclaimSoundSlot = 9,
    };

    enum State : u32
    {
        StateIdle = 0,
        StateStarting = 1,
        StatePlaying = 2,
        StateStopping = 3,
    };

    enum Request : u32
    {
        IdleRequested = StateIdle,
        PlayRequested = StateStarting,
        StopRequested = StateStopping,
        NothingRequested = 4,
    };

    MovieControllerFlags flags;
    s32 width;
    s32 height;
    String path;
    const GccVTableEntry* vtable;

    static GameMovieController* Construct(GameMovieController* controller) RETAIL(FUN_002b02d0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002b0340);

    bool IsPlaying() const
    {
        return flags.state == StatePlaying;
    }

    u32 Play(const char* file, u32 audioChannel, u32 widescreen, s32 width, s32 height) RETAIL(FUN_002b0398);
    u32 RequestStop() RETAIL(FUN_002b0448);
    u32 Update() RETAIL(FUN_002af958);
    void BaseLendSound() RETAIL(FUN_002afd48);
    void BaseReclaimSound() RETAIL(FUN_002afd58);

    u32 Start()
    {
        return CallVirtual<u32>(this, vtable, StartSlot);
    }

    u32 Stop()
    {
        return CallVirtual<u32>(this, vtable, StopSlot);
    }

    u32 Step()
    {
        return CallVirtual<u32>(this, vtable, StepSlot);
    }

    void Draw()
    {
        CallVirtual<void>(this, vtable, DrawSlot);
    }

    void WaitFrame()
    {
        CallVirtual<void>(this, vtable, WaitFrameSlot);
    }

    void QueuePicture()
    {
        CallVirtual<void>(this, vtable, QueuePictureSlot);
    }

    s32 LendSound()
    {
        return CallVirtual<s32>(this, vtable, LendSoundSlot);
    }

    void ReclaimSound()
    {
        CallVirtual<void>(this, vtable, ReclaimSoundSlot);
    }
};
CHECK_SIZE(GameMovieController, 0x1C);

class MoviePlayer : public GameMovieController
{
public:
    u32 unused1C;
    String extension;
    alignas(16) u8 player[Platform::Movie::PlayerSize];

    static MoviePlayer* Construct(MoviePlayer* player) RETAIL(FUN_002b0050);

    u32 Start() RETAIL(FUN_002aeb98);
    u32 Stop() RETAIL(Render_002AEED8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002afd80);
    u32 Step() RETAIL(FUN_002af288);
    void Draw() RETAIL(FUN_002af3b0);
    void WaitFrame() RETAIL(FUN_002b0170);
    void QueuePicture() RETAIL(FUN_002b01e8);
    s32 LendSound() RETAIL(FUN_002b0238);
    void ReclaimSound() RETAIL(FUN_002b0280);

    Platform::Movie::Player* PlatformPlayer()
    {
        return reinterpret_cast<Platform::Movie::Player*>(player);
    }
};
CHECK_OFFSET(MoviePlayer, extension, 0x20);
CHECK_OFFSET(MoviePlayer, player, 0x30);
CHECK_SIZE(MoviePlayer, 0x4200);

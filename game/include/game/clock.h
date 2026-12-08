#pragma once

#include "abi.h"
#include "common.h"

union TimeClockFlags
{
    u32 value;
    struct
    {
        u32 running : 1;
        u32 restarts : 1;
        u32 unused2 : 30;
    };
};
CHECK_SIZE(TimeClockFlags, 4);

struct TimeClock
{
    TimeClockFlags flags;
    u32 time;
    u32 advance;
};
CHECK_SIZE(TimeClock, 0xC);

constexpr u32 GameClockCount = 8;

enum GameClockIndex : u32
{
    FirstClock = 0,
    ObjectClock = 1,
    CharacterClock = 2,
};

constexpr f32 FramesPerSecond = 60.0f;
constexpr f32 SecondsPerFrame = Rounded(1.0 / 60.0);

struct GameTimeController
{
    s32 lastStamp;
    s32 frameTime;
    TimeClock clocks[GameClockCount];
    s32 framesPerSecond;
    u32 shift;
    u64 ticksPerSecond;
    u64 frameSlack;
    u64 frameStart;
};
CHECK_SIZE(GameTimeController, 0x88);
CHECK_OFFSET(GameTimeController, ticksPerSecond, 0x70);

extern "C"
{
    extern TimeClock g_GlobalClock RETAIL(G_GlobalClock_);
    extern f32 g_ClockSpeeds[GameClockCount] RETAIL(G_ClockSpeedScales);
    extern f32 g_FixedFrameSeconds RETAIL(G_GlobalClockSpeedScale);
    extern f32 g_ClockUnitsPerSecond RETAIL(G_TICKS_TO_TIME);
    extern f32 g_SecondsPerClockUnit RETAIL(G_TIME_TO_TICKS);
    extern f32 g_FrameSeconds RETAIL(D_0030A0A4);
    extern u32 g_RenderedFrames RETAIL(D_00309B68);

    f32 ClockUnitsToSeconds(const s32* units) RETAIL(GetTicksFromTime);

    void TimeClockReset(TimeClock* clock) RETAIL(FUN_00191d68);
    bool TimeClockAdvance(TimeClock* clock, u32 units) RETAIL(FUN_00191d80);
    bool TimeClockAdvanceBy(f32 speed, s32 frameTime, TimeClock* clock) RETAIL_N32(FUN_00191dd8);
    TimeClock* TimeClocksConstruct(TimeClock* clocks) RETAIL(FUN_00191e48);
    void TimeClocksDestroy(TimeClock* clocks, u32 flags) RETAIL(FUN_00191ea8);
    void TimeClocksStart(TimeClock* clocks) RETAIL(FUN_00191f70);
    void TimeClocksStop(TimeClock* clocks) RETAIL(FUN_00192038);
    void AdvanceClocks(TimeClock* clocks, GameTimeController* controller) RETAIL(AdvanceClocks);
    void ResetGlobalClock() RETAIL(FUN_00191f00);
    bool AdvanceGlobalClock(GameTimeController* controller) RETAIL(AdvanceGlobalClock);
    void ResetClockSpeeds() RETAIL(FUN_00191f38);

    GameTimeController* GameTimeConstruct(GameTimeController* controller, s32 framesPerSecond) RETAIL(FUN_001921c0);
    GameTimeController* GameTimeConstructStamp(GameTimeController* controller) RETAIL(FUN_00192068);
    void GameTimeTick(GameTimeController* controller) RETAIL(FUN_001922a0);
    s32 GameTimeStamp(GameTimeController* controller) RETAIL(FUN_001922f8);
    void GameTimeSetStamp(GameTimeController* controller, s32 stamp) RETAIL(FUN_00192080);
    void GameTimeFrameRendered(GameTimeController* controller) RETAIL(FUN_00192330);
    void CountRenderedFrame() RETAIL(FUN_001920a0);
    bool GameTimeHasTimeLeft(f32 seconds, GameTimeController* controller) RETAIL_N32(FUN_00192360);
}

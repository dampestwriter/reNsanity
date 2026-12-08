#pragma once

#include "abi.h"
#include "common.h"

struct TimeClock;

union BlenderBits
{
    u32 value;
    struct
    {
        u32 holds : 1;
        u32 moving : 1;
        u32 atOwnSpeed : 1;
        u32 enabled : 1;
        u32 pushed : 1;
        u32 atLow : 1;
        u32 atHigh : 1;
        u32 secondRange : 1;
        u32 blendedGoal : 1;
        u32 unused9 : 1;
        u32 sineSpeed : 1;
        u32 unused11 : 21;
    };
};
CHECK_SIZE(BlenderBits, 4);

struct AngleBlender
{
    BlenderBits bits;
    f32 rateScale;
    f32 input;
    s32 initial;
    f32 share;
    s32 current;
    s32 delta;
    s32 holdTicks;
    u32 holdStart;
    s32 speed;
    s32 inputSpeed;
    s32 previousSpeed;
    f32 goalShare;
    s32 low;
    s32 high;
    s32 secondLow;
    s32 secondHigh;
    s32 start;
    u32 unused48;
    u32 unused4C;

    static AngleBlender* Construct(AngleBlender* blender, const s32* value) RETAIL(FUN_00270f30);
    void Reset() RETAIL(FUN_00270fc8);
    void KeepWithin(const s32* low, const s32* high) RETAIL(FUN_00270bb8);
    u32 MoveToward(f32 seconds, const s32* toLow, const s32* toHigh, u32 jump) RETAIL_N32(FUN_00270d10);
    u32 Push(f32 seconds, const s32* rate, u32 clamp) RETAIL_N32(FUN_00271070);
    u32 Step(TimeClock* clock, const s32* value, u32 clamp, u32 jump) RETAIL(FUN_00271128);
    void TimeToward(const s32* ticks, const s32* low, const s32* high) RETAIL(FUN_00271430);
};
CHECK_SIZE(AngleBlender, 0x50);

struct DistanceBlender
{
    BlenderBits bits;
    f32 rateScale;
    f32 input;
    f32 initial;
    f32 share;
    f32 current;
    f32 delta;
    s32 holdTicks;
    u32 holdStart;
    f32 speed;
    f32 inputSpeed;
    f32 previousSpeed;
    f32 goalShare;
    f32 low;
    f32 high;
    f32 secondLow;
    f32 secondHigh;
    f32 start;
    f32 unused48;
    u32 unused4C;

    void Reset() RETAIL(FUN_0027c2b0);
    u32 Step(f32 value, TimeClock* clock, u32 clamp, u32 jump) RETAIL_N32(FUN_00271520);
    void KeepWithin(f32 toLow, f32 toHigh);
};
CHECK_SIZE(DistanceBlender, 0x50);

extern "C"
{
    extern s32 g_CameraAngleDeadZone RETAIL(D_0030A9A8);
}

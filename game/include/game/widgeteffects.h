#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/math.h"
#include "game/particles2d.h"

class WidgetEffect
{
public:
    f32 duration;
    f32 time;
    f32 fraction;
    s32 repeats;
    WidgetEffect* next;
    const GccVTableEntry* vtable;

    void Destroy(u32 flags) RETAIL(FUN_00178eb8);
    void Change(Matrix4x4* matrix) RETAIL(FUN_00178ee8);
    void DrawPlaced(const Matrix4x4* placed) RETAIL(FUN_00178ef0);
    void Reset() RETAIL(FUN_00178ef8);
};
CHECK_SIZE(WidgetEffect, 0x18);

class CurveScaleEffect : public WidgetEffect
{
public:
    Vector2Curve curve;

    void Destroy(u32 flags) RETAIL(FUN_00178f20);
    WidgetEffect* Step(f32 seconds, const Vector2* start, const Vector2* end, u32 shown) RETAIL_N32(FUN_00178f50);
    void Change(Matrix4x4* matrix) RETAIL(FUN_00178fc0);
};
CHECK_SIZE(CurveScaleEffect, 0x20);

class SparkleEffect : public WidgetEffect
{
public:
    u8 unused18[8];
    RadialEmitter2D emitter;

    void Destroy(u32 flags) RETAIL(FUN_00179018);
    WidgetEffect* Step(f32 seconds, const Vector2* start, const Vector2* end, u32 shown) RETAIL_N32(FUN_00179080);
    void DrawPlaced(const Matrix4x4* placed) RETAIL(FUN_00179190);
    void Reset() RETAIL(FUN_00179128);
};
CHECK_SIZE(SparkleEffect, 0x80);

class RockEffect : public WidgetEffect
{
public:
    void Destroy(u32 flags) RETAIL(FUN_001791b0);
    WidgetEffect* Step(f32 seconds, const Vector2* start, const Vector2* end, u32 shown) RETAIL_N32(FUN_00179280);
    void Change(Matrix4x4* matrix) RETAIL(FUN_001791e8);
};

class SlideEffect : public WidgetEffect
{
public:
    void Destroy(u32 flags) RETAIL(FUN_001792e8);
    WidgetEffect* Step(f32 seconds, const Vector2* start, const Vector2* end, u32 shown) RETAIL_N32(FUN_00179368);
    void Change(Matrix4x4* matrix) RETAIL(FUN_001793d0);
};

class SpinEffect : public WidgetEffect
{
public:
    void Destroy(u32 flags) RETAIL(FUN_00179320);
    WidgetEffect* Step(f32 seconds, const Vector2* start, const Vector2* end, u32 shown) RETAIL_N32(FUN_00179410);
    void Change(Matrix4x4* matrix) RETAIL(FUN_00179468);
};

extern "C"
{
    extern const GccVTableEntry g_WidgetEffectVTable[] RETAIL(D_002F56D0);
}

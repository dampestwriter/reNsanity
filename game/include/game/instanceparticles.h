#pragma once

#include "common.h"
#include "game/math.h"

#include "abi.h"

struct InstanceContext;

enum ParticleFrameAxes : u32
{
    AxesAsAre,
    AxesYNegated,
    AxesYZSwapped,
    AxesXNegatedYZSwapped,
    AxesXYSwappedNegated,
    AxesXYSwapped,
};

constexpr u32 NoParticleExitPoint = 0x3F;
constexpr s32 NoEmitter = -1;

extern "C"
{
    void OrientParticleFrame(u32 turned, u32 axes, const Vector4* offset, Matrix4x4* frame) RETAIL(FUN_0021b140);
    const Matrix4x4* ParticleFrame(InstanceContext* instance, u32 exitPoint) RETAIL(FUN_00223a28);
    s32 StartEmitterKeepingTranslation(InstanceContext* instance, s32 system, u32 value, const Vector4* position)
        RETAIL(FUN_00223ad0);
    s32 StartEmitter(InstanceContext* instance, s32 system, u32 value, const Vector4* position) RETAIL(FUN_00223b90);
    s32 StopEmitter(s32 emitter) RETAIL(FUN_00223c20);
    s32 SetEmitterFrame(s32 emitter, const Matrix4x4* frame) RETAIL(FUN_00223c48);
    s32 SetEmitterGravityFrame(s32 emitter, const Matrix4x4* frame) RETAIL(FUN_00223c78);
    void ScatterDecal(InstanceContext* instance, u32 unused, const Vector4* position, f32 chance) RETAIL_N32(FUN_00223940);
}

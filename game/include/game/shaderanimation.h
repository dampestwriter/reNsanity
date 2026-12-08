#pragma once

#include "abi.h"
#include "common.h"
#include "game/animation.h"
#include "game/math.h"

class Stream;

union ShaderAnimationHeader
{
    static constexpr u32 FramesAndRate = 0x1FFFFF;

    u32 value;
    struct
    {
        u32 frames : 16;
        u32 rate : 5;
        u32 started : 1;
        u32 unused22 : 10;
    };
};
CHECK_SIZE(ShaderAnimationHeader, 4);

struct ShaderAnimation
{
    ShaderAnimationHeader header;
    AnimationDataInformation data;
    AnimationData* frames;
    s32 loopStart;
    s32 time;
    s32 loopLength;
    s32 loopTime;
    f32 frameShare;
    Vector2 uvOffset;
    Vector4 colour;
};
CHECK_OFFSET(ShaderAnimation, uvOffset, 0x28);
CHECK_OFFSET(ShaderAnimation, colour, 0x30);
CHECK_SIZE(ShaderAnimation, 0x40);

extern "C"
{
    ShaderAnimation* ConstructShaderAnimation(ShaderAnimation* animation) RETAIL(FUN_002995e0);
    void DestroyShaderAnimation(ShaderAnimation* animation, u32 destroyFlags) RETAIL(FUN_00299628);
    void ReadShaderAnimation(ShaderAnimation* animation, Stream* stream) RETAIL(FUN_00297060);
    void AnimateShader(ShaderAnimation* animation, const s32* time);
    void AdvanceShaderAnimation(ShaderAnimation* animation, f32 seconds) RETAIL_N32(FUN_002996b8);
    void RestartShaderAnimation(ShaderAnimation* animation) RETAIL(FUN_002996a0);
    u32 SameShaderAnimations(const ShaderAnimation* animation, const ShaderAnimation* other) RETAIL(FUN_002978c0);
    bool DifferentShaderAnimations(const ShaderAnimation* animation, const ShaderAnimation* other) RETAIL(FUN_00299718);
}

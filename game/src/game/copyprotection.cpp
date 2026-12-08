#include "game/copyprotection.h"

#include "game/camerarig.h"
#include "game/math.h"
#include "game/save.h"

#include <cstdint>

extern "C"
{
    extern s32 g_FortyFiveDegrees RETAIL(D_0030A7C8);
    extern s32 g_CopyrightCountdown RETAIL(CopyrightChecked_);
    extern s32 g_CopyProtectionFrame RETAIL(D_0030A7B8);
    extern const char g_CopyrightNotice[] RETAIL(G_VVU_Games_String);
    extern const s32 g_CopyrightNoticeSum RETAIL(REQ_CHECKSUM);

    void InitSystemStatics(s32 initialise, s32 priority) RETAIL(FUN_001815e8);
    void SystemStaticInit() RETAIL(FUN_00182490);
}

namespace
{
constexpr s32 ArmedFrames = 0x42CC;
constexpr s32 FramesPerMinute = 0xCD6;
constexpr std::uintptr_t BrokenCode = 0x158290;
constexpr u32 BrokenBits = 0xFFF7FF5F;
constexpr s32 FrameCounterWrap = 0x20A6;
constexpr s32 NoiseThreshold = 0x58;
}

void InitSystemStatics(s32 initialise, s32 priority)
{
    if (priority != DefaultInitPriority || initialise == 0)
    {
        return;
    }

    AngleFrom(&g_FortyFiveDegrees, QuarterPi, AngleRadians);
    g_CopyrightCountdown = ArmedFrames;
    g_DefaultFov = g_FortyFiveDegrees;
    SaveDate now;
    ConstructSaveDate(&now);
    GetSaveDate(&now);
    g_CopyrightCountdown += (now.minute & 7) * FramesPerMinute + now.second;
}

void SystemStaticInit()
{
    InitSystemStatics(1, DefaultInitPriority);
}

void SimpleCopyrightChecksum()
{
    s32 sum = 0;
    for (const char* character = g_CopyrightNotice; *character != '\0'; character++)
    {
        sum += static_cast<s8>(*character);
    }

    if (sum == g_CopyrightNoticeSum)
    {
        g_CopyrightCountdown = 0;
    }
}

u32 CopyProtectionStep()
{
    s32 frame = ++g_CopyProtectionFrame;
    if (g_CopyrightCountdown != 0)
    {
        g_CopyrightCountdown--;
        if (g_CopyrightCountdown == 0)
        {
            g_CopyrightCountdown = frame;
            std::uintptr_t instruction = BrokenCode + (static_cast<u32>(frame) << 6) - 4;
            *reinterpret_cast<volatile u32*>(instruction) &= BrokenBits;
        }
    }

    s32 index = g_CopyProtectionFrame++;
    if (g_CopyProtectionFrame >= FrameCounterWrap)
    {
        g_CopyProtectionFrame = 0;
    }

    std::uintptr_t word = reinterpret_cast<uintptr_t>(&g_CopyrightCountdown) + (static_cast<u32>(index) << 2);
    return *reinterpret_cast<const s32*>(word) < NoiseThreshold;
}

#pragma once

#include "common.h"

namespace Platform::Stream
{
enum class State : s32
{
    Stopped = 0,
    Running = 1,
    DiscError = 2,
    Recovering = 4,
};

constexpr s32 NoFile = -1;

constexpr u32 WorkMemorySize = 0x8000;
constexpr u32 WorkMemoryAlignment = 0x40;

s32 Initialise(s32 channels, void* workMemory);
s32 Update();
State GetState();

void AttachBuffer(s32 channel, u32 size, u32 soundAddress, u32 soundSize);
void DetachBuffer(s32 channel);
u32 FreeBufferMemory();

s32 OpenFile(const char* path);
u32 FileSize();
void CloseFile(s32 file);

void Read(s32 channel, s32 file, u32 offset, u32 size, void* destination);
void ReadSoundBank(s32 channel, u32 bank, s32 file, u32 offset, u32 size);
bool IsReading(s32 channel);
s32 Wait(s32 channel);
}

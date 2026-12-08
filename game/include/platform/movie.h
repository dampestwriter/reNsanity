#pragma once

#include "common.h"

namespace Platform::Movie
{
struct Player;
constexpr u32 PlayerSize = 0x41D0;

constexpr u32 LentMemorySize = 0x2E040;

inline constexpr char FilePrefix[] = "\\";
inline constexpr char Extension[] = "pss";
inline constexpr char FileSuffix[] = ";1";
constexpr bool CapitalFileNames = true;

void Construct(Player* player);

void BeginPresenting(Player* player, void (*present)());
bool Open(Player* player, const char* file, u32 audioChannel, s32 width, void* lentMemory);
void StartSound(Player* player, f32 volume);
bool Step(Player* player);
void WaitFrame(Player* player);
void QueuePicture(Player* player);

struct Area
{
    s32 x;
    s32 y;
    s32 width;
    s32 height;
};

void Draw(Player* player, const Area& area, s32 width, s32 height, u32 skippedRows);

void Close(Player* player);
}

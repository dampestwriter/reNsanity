#pragma once

#include "common.h"

namespace Platform::Io
{
void Initialise();
void Restart(const char* image);
s32 LoadDriver(const char* path);

void InitialiseHeap();
void* AllocateHeap(s32 size);
s32 FreeHeap(void* address);
}

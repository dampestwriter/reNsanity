#pragma once

#include "common.h"

namespace Platform::Memory
{
u32 PoolSpace();
void* AllocatePool(u32 size);
void Synchronise();
void BeforeDeviceWrite(void* memory, u32 size);
}

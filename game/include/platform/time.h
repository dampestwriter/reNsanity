#pragma once

#include "common.h"

namespace Platform::Time
{
constexpr u32 TicksPerSecond = 576000;

void Initialise();
u64 Ticks();
}

#pragma once

#include "common.h"

namespace Platform::Disc
{
enum class Media : s32
{
    Cd = 1,
    Dvd = 2,
};

enum Readiness : s32
{
    Ready = 2,
    NotReady = 6,
};

s32 Initialise();
s32 SetMedia(Media media);
Readiness WaitReady();
}

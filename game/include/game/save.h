#pragma once

#include "common.h"

struct SaveDate
{
    u8 day;
    u8 month;
    u16 year;
    u8 hour;
    u8 minute;
    u8 second;
    u8 bits;

    static constexpr u8 Valid = 3;
};
CHECK_SIZE(SaveDate, 8);

extern "C"
{
    SaveDate* ConstructSaveDate(SaveDate* date) RETAIL(FUN_00181c00);
    void GetSaveDate(SaveDate* date) RETAIL(FUN_00192410);
}

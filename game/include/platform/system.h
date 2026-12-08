#pragma once

#include "common.h"

namespace Platform::System
{
void Initialise();
void StartServices();
[[noreturn]] void Exit(s32 status);

enum ConsoleLanguage : s32
{
    LanguageJapanese = 0,
    LanguageEnglish = 1,
    LanguageFrench = 2,
    LanguageSpanish = 3,
    LanguageGerman = 4,
    LanguageItalian = 5,
    LanguageDutch = 6,
    LanguagePortuguese = 7,
};

ConsoleLanguage Language();

u32 LanguageCount();
u32 LanguageSelected();
void LanguageLabel(u32 language, char* out, u32 size);
constexpr u32 NoLanguageBank = 0xFFFFFFFF;
u32 LanguageTextBank();
void SetLanguage(u32 language);

struct DateTime
{
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
};

DateTime LocalTime();
}

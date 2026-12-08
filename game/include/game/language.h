#pragma once

#include "common.h"
#include "platform/system.h"

enum TextFile : u32
{
    CodeTexts = 0,
    AgentLabTexts = 1,
    TextFiles = 2,
};

extern "C"
{
    extern u32 g_LanguageCount RETAIL(GlobalLanguagesAmount);
    extern const char** g_LanguageNames RETAIL(G_unkLanguagesStruct);
    extern u32 g_CurrentLanguage RETAIL(CurrentLanguageIndex);
    extern u32 g_CurrentTextLanguage;
    extern const char* g_GameLanguageNames[] RETAIL(GlobalLanguagesArray);
    extern u32 g_TextLineCounts[TextFiles] RETAIL(D_00309B00);
    extern const char*** g_LanguageTexts[TextFiles] RETAIL(D_00309B08);
    extern const char** g_Texts[TextFiles] RETAIL(D_00309B10);

    void InitLanguages(u32 count, const char** names) RETAIL(InitAGlobalRelatedToLanguages);
    void SetGameLanguage(u32 language) RETAIL(SetGameLanguage);
    void SetGameLanguages(u32 language, u32 textLanguage);
    void ReadTextFile(u32 file, u32 language, char* text) RETAIL(FUN_0017e088);
    void UseLanguageTexts() RETAIL(FUN_00181aa8);
}

s32 GameLanguageOf(Platform::System::ConsoleLanguage consoleLanguage);

inline const char* GameText(u32 text)
{
    return g_Texts[CodeTexts][text];
}

#pragma once

#include "common.h"
#include "game/controllers.h"
#include "game/language.h"
#include "game/oleg.h"
#include "game/savedevice.h"
#include "game/string.h"

class MenuPage;
class Stream;
struct GameController;
struct SaveController;
struct BankFile;
class OLEG;
class StringLabel;

enum SaveCodeOperation : u32
{
    SaveOperationNone = 0,
    SaveOperationCheckRoom = 1,
    SaveOperationCheckInserted = 2,
    SaveOperationNewGameSave = 3,
    SaveOperationPauseSave = 4,
    SaveOperationLoad = 5,
    SaveOperationAutosave = 6,
};

enum SaveCodeScreen : u32
{
    SaveScreenMessage = 0,
    SaveScreenNoCard = 1,
    SaveScreenNoRoom = 2,
    SaveScreenCreate = 3,
    SaveScreenInsertCard = 4,
    SaveScreenUnformatted = 5,
    SaveScreenConfirmFormat = 6,
    SaveScreenInsertSave = 7,
    SaveScreenInsertRoom = 8,
    SaveScreenOverwrite = 9,
    SaveScreenCancelSave = 10,
    SaveScreenSaveSlots = 11,
    SaveScreenLoadSlots = 12,
    SaveScreenFormatFailed = 13,
    SaveScreenSaveFailed = 14,
    SaveScreenLoadFailed = 15,
    SaveScreenCount = 16,
};

enum SaveMessageId : s32
{
    SaveMessageEmpty = 0x1D,
    SaveMessageCancel = 0x1E,
    SaveMessageFormat = 0x1F,
    SaveMessageContinue = 0x20,
    SaveMessageLeave = 0x21,
    SaveMessageCreate = 0x22,
    SaveMessageRetry = 0x23,
    SaveMessageYes = 0x24,
    SaveMessageNo = 0x25,
    SaveMessageCount = 38,
};

enum SaveChoicesMode : s32
{
    ChoicesHidden = -1,
    ChoicesNoCard = 0,
    ChoicesNoRoom = 1,
    ChoicesCreate = 2,
    ChoicesInsertCard = 3,
    ChoicesUnformatted = 4,
    ChoicesConfirmFormat = 5,
    ChoicesInsertSave = 6,
    ChoicesInsertRoom = 7,
    ChoicesOverwrite = 8,
    ChoicesCancelSave = 9,
    ChoicesFormatFailed = 10,
    ChoicesSaveFailed = 11,
    ChoicesLoadFailed = 12,
    ChoicesCancelOnly = 13,
};

enum SaveSlotsMode : s32
{
    SlotsPageHidden = -1,
    SlotsPageLoad = 0,
    SlotsPageSave = 1,
};

struct SaveManager : SaveCode
{
    static SaveManager* Construct(SaveManager* manager, GameController* controller) RETAIL(FUN_00169028);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00169238);
    void Nothing10() RETAIL(FUN_00179e18);

    u32 Ask(u32 operation, u32 file) RETAIL(FUN_0029fe18);
    u32 ShowChoices(u32 screen) RETAIL(FUN_0029ff50);
    u32 ShowSlots(u32 screen) RETAIL(FUN_002a00e8);
    void DestroyScreens(u32 destroyFlags) RETAIL(FUN_002a7950);
    void Draw(Renderer* renderer) RETAIL(FUN_002a7a90);

    u32 RunningOperation() const
    {
        return bits.operation;
    }

    OLEG* oleg;
    s32 screens[4];
    String strings[3];
    StringLabel* messages[3];
    MenuPage* choicesPage;
    MenuPage* slotsPage;
    IconSysFile iconSys;
    SaveIconFiles iconFiles;
    FolderFile folder;
    u8 unused4A4[0x4C0 - 0x4A4];
    SaveDevice memoryCard;
    BankFile** banks;
    u8 unused584[0x3C];
};
CHECK_SIZE(SaveManager, 0x5C0);
CHECK_OFFSET(SaveManager, screens, 0x20);
CHECK_OFFSET(SaveManager, messages, 0x54);
CHECK_OFFSET(SaveManager, slotsPage, 0x64);
CHECK_OFFSET(SaveManager, iconSys, 0x68);
CHECK_OFFSET(SaveManager, iconFiles, 0x464);
CHECK_OFFSET(SaveManager, folder, 0x470);
CHECK_OFFSET(SaveManager, memoryCard, 0x4C0);
CHECK_OFFSET(SaveManager, banks, 0x580);

struct BankFile : SaveFile
{
    SaveSummary summary;
    GameController* controller;

    void GatherSettings() RETAIL(FUN_001687a8);
    void ReadData(Stream* stream) RETAIL(FUN_00179b58);
    void WriteData(Stream* stream) RETAIL(FUN_00179b78);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00179b10);
};
CHECK_OFFSET(BankFile, vtable, 0x28);
CHECK_OFFSET(BankFile, summary, 0x2C);
CHECK_SIZE(BankFile, 0x50);

extern "C"
{
    extern s32 g_SaveMessageTexts[SaveMessageCount] RETAIL(D_003D1D88);
    extern const char* const g_SaveMessages[] RETAIL(D_002E8010);
    extern const s32 g_OperationMessages[] RETAIL(D_002E80A8);
    extern const s32 g_ScreenMessages[] RETAIL(D_002E80E0);

    void SaveManagerRequest(SaveManager* manager, u32 operation, s32 time) RETAIL(FUN_002a1a48);
    void ConstructBankSummary(void* summary) RETAIL(FUN_00179ba0);
    void MakeBankSummary(void* summary, SaveController* settings) RETAIL(FUN_00179be8);
    void ConstructSaveCode(SaveCode* code, const char* name, OLEG* oleg, void* device) RETAIL(FUN_002a79d0);
    void DestroySaveCode(SaveCode* code, u32 destroyFlags) RETAIL(FUN_002a7f50);
}

inline const char* SaveMessage(s32 message)
{
    s32 text = g_SaveMessageTexts[message];
    if (text != -1)
    {
        return GameText(text);
    }

    return g_SaveMessages[message];
}

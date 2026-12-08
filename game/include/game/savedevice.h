#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/math.h"
#include "game/save.h"
#include "game/string.h"
#include "platform/saves.h"

class MemoryStream;
class Stream;
struct TimeClock;

class FolderSummary
{
public:
    enum Slots : u32
    {
        DestroySlot = 1,
        DescribeSlot = 2,
        ClearSlot = 3,
        ReadSlot = 5,
        WriteSlot = 6,
    };

    SaveDate date;
    String name;
    const GccVTableEntry* vtable;

    bool HasSave() const
    {
        return (date.bits & SaveDate::Valid) == SaveDate::Valid;
    }

    static FolderSummary* Construct(FolderSummary* summary) RETAIL(FUN_002a7bc8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002a7c10);
    void Describe(String* text) RETAIL(FUN_002a0210);
    void Clear() RETAIL(FUN_002a7c70);
    void Refresh() RETAIL(FUN_002a7c90);
    void Read(Stream* stream) RETAIL(FUN_002a7cc0);
    void Write(Stream* stream) RETAIL(FUN_002a7d18);
};
CHECK_SIZE(FolderSummary, 0x18);

class SaveFile
{
public:
    enum Slots : u32
    {
        MakeStreamSlot = 1,
        GatherSlot = 2,
        ReadSlot = 3,
        WriteSlot = 4,
        DestroySlot = 5,
        BeginReadSlot = 6,
        EndReadSlot = 7,
        BeginWriteSlot = 8,
        EndWriteSlot = 9,
    };

    String name;
    SaveDate date;
    u32 tag;
    u32 checksum;
    MemoryStream* stream;
    u32 size;
    u8* buffer;
    const GccVTableEntry* vtable;

    static SaveFile* Construct(SaveFile* file, const char* name) RETAIL(FUN_002a8298);
    MemoryStream* MakeStream() RETAIL(FUN_002a82e8);
    u32 BeginRead() RETAIL(FUN_002a8478);
    u32 EndRead() RETAIL(FUN_002a25c0);
    u32 BeginWrite() RETAIL(FUN_002a2770);
    u32 EndWrite() RETAIL(FUN_002a84d8);
};
CHECK_SIZE(SaveFile, 0x2C);

class CopiedFile : public SaveFile
{
public:
    void Gather() RETAIL(FUN_002a7b10);
    void Read(Stream* stream) RETAIL(FUN_002a7b18);
    void Write(Stream* stream) RETAIL(FUN_002a7b20);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002a7a98);
    u32 BeginRead() RETAIL(FUN_002a7ba0);
    u32 EndRead() RETAIL(FUN_002a7ba8);
    u32 BeginWrite() RETAIL(FUN_002a7bb0);
    u32 EndWrite() RETAIL(FUN_002a7bb8);
};
CHECK_SIZE(CopiedFile, 0x2C);

class FolderFile : public SaveFile
{
public:
    u32 count;
    FolderSummary** summaries;

    void Gather() RETAIL(FUN_002a8520);
    void Read(Stream* stream) RETAIL(FUN_002a8528);
    void Write(Stream* stream) RETAIL(FUN_002a85a8);
    void ClearSummaries() RETAIL(FUN_002a87d8);
};
CHECK_OFFSET(FolderFile, summaries, 0x30);

struct IconSys
{
    char magic[4];
    u16 reserved04;
    u16 lineBreak;
    u32 reserved08;
    s32 transparency;
    s32 background[4][4];
    f32 lightDirections[3][4];
    f32 lightColours[3][4];
    f32 ambient[4];
    u8 title[68];
    char viewIcon[64];
    char copyIcon[64];
    char deleteIcon[64];
    u8 reserved1C4[0x200];
};
CHECK_SIZE(IconSys, 0x3C4);

class IconSysFile : public SaveFile
{
public:
    String title;
    IconSys iconSys;

    MemoryStream* MakeStream() RETAIL(FUN_002a89f0);
    void Gather() RETAIL(FUN_002a8a30);
    void Read(Stream* stream) RETAIL(FUN_002a8a38);
    void Write(Stream* stream) RETAIL(FUN_002a8a40);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002a8970);
    void SetTitle(const char* text) RETAIL(FUN_002a8a78);
    void SetViewIcon(const char* icon) RETAIL(FUN_002a8b18);
    void SetCopyIcon(const char* icon) RETAIL(FUN_002a8b38);
    void SetDeleteIcon(const char* icon) RETAIL(FUN_002a8b58);
    void SetTransparency(f32 opacity) RETAIL_N32(FUN_002a8b78);
    void SetBackground(s32 corner, u32 colour) RETAIL(FUN_002a8b98);
    void SetAmbient(u32 colour) RETAIL(FUN_002a8be0);
    void SetLightColour(s32 light, u32 colour) RETAIL(FUN_002a8c68);
};
CHECK_OFFSET(IconSysFile, iconSys, 0x38);
CHECK_SIZE(IconSysFile, 0x3FC);

struct SaveIconFiles
{
    u8 count;
    u8 capacity;
    u8 unused02[2];
    SaveFile* iconSys;
    SaveFile** files;
};

union SaveDeviceFlags
{
    u32 value;
    struct
    {
        u32 fileCount : 4;
        u32 file : 4;
        u32 running : 4;
        u32 asked : 4;
        u32 state : 4;
        u32 step : 6;
        u32 writesEverything : 1;
        u32 requestCount : 4;
        u32 unused31 : 1;
    };
};
CHECK_SIZE(SaveDeviceFlags, 4);

union RequestFileIndex
{
    u32 value;
    struct
    {
        u32 index : 4;
        u32 unused4 : 28;
    };
};
CHECK_SIZE(RequestFileIndex, 4);

class SaveDevice
{
public:
    enum Slots : u32
    {
        FileDateSlot = 1,
        PollSlot = 2,
        RequestSlot = 3,
        UpdateSlot = 4,
        SteppedSlot = 5,
        DestroySlot = 6,
        HasCardSlot = 7,
        CardFormattedSlot = 8,
        HasSaveSlot = 9,
        SavedBytesSlot = 10,
        FileSizeSlot = 11,
        NeededBytesSlot = 12,
        FreeBytesSlot = 13,
    };

    enum Operation : u32
    {
        OperationNone = 0,
        OperationCheck = 1,
        OperationFormat = 2,
        OperationMeasure = 3,
        OperationCreate = 4,
        OperationWriteFolder = 5,
        OperationReadFolder = 6,
        OperationFind = 7,
        OperationWriteFile = 8,
        OperationReadFile = 9,
        OperationWaitFormatted = 10,
        OperationWaitSaved = 11,
        OperationWaitLoaded = 12,
        OperationWaitCancelled = 13,
    };

    static constexpr u32 AskTaken = 14;
    static constexpr u32 KilobyteShift = 10;

    enum Request : u32
    {
        RequestFormat = 2,
        RequestMeasureSave = 3,
        RequestCreateSave = 4,
        RequestWriteFolder = 5,
        RequestReadFolder = 6,
        RequestFindFile = 7,
        RequestWriteFile = 8,
        RequestReadFile = 9,
    };

    enum DeviceState : u32
    {
        StateOk = 0,
        StateFailed = 1,
    };

    SaveDeviceFlags flags;
    RequestFileIndex requestFile;
    s32 stepStart;
    s32 wait;
    SaveIconFiles* icons;
    FolderFile* folder;
    SaveFile** files;
    SaveFile** requestFiles;
    const GccVTableEntry* vtable;
    s32 port;
    s32 slot;
    String product;
    String name;
    Platform::Saves::Operation operation;
    Platform::Saves::StorageInfo info;
    s32 saveKilobytes;
    s32 fileSize;
    u8 unused5C[0x80 - 0x5C];
    Platform::Saves::FileEntry fileEntry;

    static SaveDevice* Construct(SaveDevice* device, u32 fileCount, SaveIconFiles* icons, SaveFile* folder, const char* name)
        RETAIL(FUN_002a2f78);

    u32 Ask(u32 asked, u32 file) RETAIL(FUN_002a08f8);
    u32 Step(TimeClock* clock) RETAIL(FUN_002a0aa8);
    u32 PollReads(u32 request, u32 next, TimeClock* clock) RETAIL(FUN_002a03a8);
    u32 PollWrites(u32 request, u32 next, TimeClock* clock) RETAIL(FUN_002a04f0);
    u32 PollFind(TimeClock* clock) RETAIL(FUN_002a0638);
    u32 StartWritingFiles() RETAIL(FUN_002a0750);
    u32 SetState(u32 state) RETAIL(FUN_002a7d78);
    void DestroyBase(u32 destroyFlags) RETAIL(FUN_002a7de8);

    void FileDate(SaveFile* file) RETAIL(func_002A8D38);
    u32 Poll(u32 request, u32 next, u32 waited) RETAIL(FUN_002a2ca8);
    u32 Request(u32 request, u32 next) RETAIL(FUN_002a2dc0);
    void Update() RETAIL(FUN_002a8dd8);
    void Stepped() RETAIL(FUN_002a8e10);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002a8e18);
    u32 IsMemoryCard() RETAIL(FUN_002a8d90);
    u32 IsFormatted() RETAIL(FUN_002a8da0);
    u32 SaveExists() RETAIL(FUN_002a8db0);
    u32 SaveSize() RETAIL(FUN_002a8dc0);
    s32 FileSize() RETAIL(func_002A8DD0);
    u32 SaveSpace() RETAIL(func_002A3110);
    u32 FreeSpace() RETAIL(FUN_002a8ea8);

    u32 PollThrough(u32 request, u32 next, u32 waited)
    {
        return CallVirtual<u32>(this, vtable, PollSlot, request, next, waited);
    }

    u32 RequestThrough(u32 request, u32 next)
    {
        return CallVirtual<u32>(this, vtable, RequestSlot, request, next);
    }

    u32 HasCard()
    {
        return CallVirtual<u32>(this, vtable, HasCardSlot);
    }

    u32 CardFormatted()
    {
        return CallVirtual<u32>(this, vtable, CardFormattedSlot);
    }

    u32 HasSave()
    {
        return CallVirtual<u32>(this, vtable, HasSaveSlot);
    }

    u32 SavedBytes()
    {
        return CallVirtual<u32>(this, vtable, SavedBytesSlot);
    }

    u32 NeededBytes()
    {
        return CallVirtual<u32>(this, vtable, NeededBytesSlot);
    }

    u32 FreeBytes()
    {
        return CallVirtual<u32>(this, vtable, FreeBytesSlot);
    }
};
CHECK_OFFSET(SaveDevice, vtable, 0x20);
CHECK_OFFSET(SaveDevice, operation, 0x44);
CHECK_OFFSET(SaveDevice, saveKilobytes, 0x54);
CHECK_SIZE(SaveDevice, 0xC0);

extern "C"
{
    void SetIconLightDirection(u8* file, s32 light, const Vector4* direction) RETAIL(FUN_002a8d00);

    SaveFile* ConstructSaveFile(void* file, const char* name, u32 tag, u32 size, void* buffer) RETAIL(FUN_002a8380);
    void DestroySaveFile(void* file, u32 destroyFlags) RETAIL(FUN_002a83f8);
    IconSysFile* ConstructIconSys(void* file, const char* title, const char* icon) RETAIL(FUN_002a2a78);
    void* ConstructCopiedFile(void* file, const char* path, const char* name) RETAIL(FUN_002a7b28);
    SaveIconFiles* ConstructIconFiles(void* files, u32 room, void* iconSys) RETAIL(FUN_002a8848);
    void AddIconFile(void* files, void* file) RETAIL(FUN_002a8948);
    void DestroyIconFiles(void* files, u32 destroyFlags) RETAIL(FUN_002a8898);
    FolderFile* ConstructFolderFile(void* folder, const char* name, u32 files, u32 tag, u32 fileSize, void* buffer)
        RETAIL(FUN_002a8630);
    void DestroyFolderFile(void* folder, u32 destroyFlags) RETAIL(FUN_002a86f0);
    void InitIconSys(IconSys* iconSys) RETAIL(FUN_002a9840);
    void IconTitleToSjis(u8* title, const char* text) RETAIL(FUN_002a2920);
}

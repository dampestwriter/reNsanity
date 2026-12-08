#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/resources.h"
#include "game/string.h"

struct FileStream;
struct Archive;
class SectionReader;
class GenericItemReader;

enum ReadersStorageIndex : u32
{
    MainReaders = 0,
    FileReaders = 1,
    ReadersStorageCount = 2,
};

enum ReaderQueuePlace : s32
{
    QueueBack = 0,
    QueueFront = 1,
};

enum ReadersMode : s32
{
    ReadersReading = 0,
    ReadersHeldByMovie = 1,
    ReadersAfterMovie = 2,
};

struct ReaderStack
{
    GenericItemReader** items;
    s16 capacity;
    u16 count;
};

class GenericItemReader
{
public:
    SectionReader* sectionReader;
    const GccVTableEntry* vtable;

    void Destroy(u32 flags)
    {
        CallVirtual<void>(this, vtable, 1, flags);
    }

    void Begin(FileStream* stream)
    {
        CallVirtual<void>(this, vtable, 2, stream);
    }

    bool IsDone()
    {
        return CallVirtual<u32>(this, vtable, 3) != 0;
    }

    void Finish(ReaderStack* stack)
    {
        CallVirtual<void>(this, vtable, 4, stack);
    }

    void Restart()
    {
        CallVirtual<void>(this, vtable, 5);
    }

    static GenericItemReader* Construct(GenericItemReader* reader, SectionReader* sectionReader) RETAIL(FUN_002ace20);
    void DestroyGeneric(u32 flags) RETAIL(FUN_002ae590);
    void Nothing() RETAIL(FUN_002ae600);
};
CHECK_SIZE(GenericItemReader, 8);

class FileCloseReader : public GenericItemReader
{
public:
    static FileCloseReader* Construct(FileCloseReader* reader, SectionReader* sectionReader) RETAIL(FUN_002abeb0);
    void Destroy(u32 flags) RETAIL(FUN_002abe38);
    void Begin(FileStream* stream) RETAIL(FUN_002abee8);
    bool IsDone() RETAIL(FUN_002abf08);
    void Finish(ReaderStack* stack) RETAIL(FUN_002abf10);
    void Restart() RETAIL(FUN_002abea8);
};

class MemoryReader : public GenericItemReader
{
public:
    u8* data;
    u32 size;

    static MemoryReader* Construct(MemoryReader* reader, SectionReader* sectionReader, u8* data, u32 size) RETAIL(FUN_002abfc0);
    void Destroy(u32 flags) RETAIL(FUN_002abf50);
    void Begin(FileStream* stream) RETAIL(FUN_002ac018);
    bool IsDone() RETAIL(FUN_002ac020);
    void Finish(ReaderStack* stack) RETAIL(Load);
    void Restart() RETAIL(FUN_002ac060);
};
CHECK_SIZE(MemoryReader, 0x10);

union SubItemsReaderBits
{
    u32 value;
    struct
    {
        u32 found : 1;
        u32 read : 1;
        u32 wholeFile : 1;
        u32 onDisk : 1;
        u32 unused4 : 1;
        u32 fromArchive : 1;
        u32 closesFile : 1;
        u32 releases : 1;
        u32 clampsToFile : 1;
        u32 nothingToRead : 1;
        u32 unused10 : 22;
    };
};
CHECK_SIZE(SubItemsReaderBits, 4);

union SubItemsReaderOptions
{
    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 fromArchive : 1;
        u32 closesFile : 1;
        u32 onDisk : 1;
        u32 unused4 : 1;
        u32 clampsToFile : 1;
        u32 unused6 : 26;
    };

    enum Mask : u32
    {
        Unused0 = 0x1,
        FromArchive = 0x2,
        ClosesFile = 0x4,
        OnDisk = 0x8,
        ClampsToFile = 0x20,
    };
};
CHECK_SIZE(SubItemsReaderOptions, 4);

class SubItemsReader : public GenericItemReader
{
public:
    SubItemsReaderBits bits;
    String path;
    u8* data;
    u32 size;
    u32 offset;
    s32 diskIndex;
    s32* diskHandle;
    FileStream* stream;

    static SubItemsReader* ConstructFile(SubItemsReader* reader, const char* path, SectionReader* sectionReader, u32 flags)
        RETAIL(InitUnkSecReader_0x30);
    static SubItemsReader* ConstructPart(SubItemsReader* reader, const char* path, SectionReader* sectionReader, u32 flags,
                                         u32 offset, u32 size) RETAIL(CreateSubItemsReader);
    static SubItemsReader* ConstructOpen(SubItemsReader* reader, SectionReader* sectionReader, u32 flags, u32 offset, u32 size)
        RETAIL(CreateSubItemsReader_002AC4A8);
    static SubItemsReader* ConstructOnDisk(SubItemsReader* reader, s32* diskHandle, u32 flags, u32 offset, u32 size)
        RETAIL(FUN_002ac588);
    void Destroy(u32 flags) RETAIL(FUN_002ac660);
    void Begin(FileStream* stream) RETAIL(FUN_002a98c0);
    bool IsDone() RETAIL(FUN_002ac6e0);
    void Finish(ReaderStack* stack) RETAIL(FUN_002ac748);
    void Restart() RETAIL(FUN_002ac870);
};
CHECK_SIZE(SubItemsReader, 0x30);

class WaitingPartReader : public GenericItemReader
{
public:
    u32 offset;
    u32 size;
    u8* data;

    void Destroy(u32 flags) RETAIL(FUN_002ac200);
    void Begin(FileStream* stream) RETAIL(FUN_002ac270);
    bool IsDone() RETAIL(FUN_002ac2a8);
    void Finish(ReaderStack* stack) RETAIL(FUN_002ac2b0);
};
CHECK_SIZE(WaitingPartReader, 0x14);

class PolledPartReader : public GenericItemReader
{
public:
    u32 offset;
    u32 size;
    u8* data;
    u32 unused14;
    u8 read;
    FileStream* stream;
    u8 inArchive;

    void Destroy(u32 flags) RETAIL(FUN_002ac068);
    void Begin(FileStream* stream) RETAIL(FUN_002ac0d8);
    bool IsDone() RETAIL(FUN_002ac190);
    void Finish(ReaderStack* stack) RETAIL(FUN_002ac1c0);
};
CHECK_OFFSET(PolledPartReader, read, 0x18);
CHECK_OFFSET(PolledPartReader, stream, 0x1C);
CHECK_OFFSET(PolledPartReader, inArchive, 0x20);

union SoundBankFlags
{
    u32 value;
    struct
    {
        u32 samplesLoaded : 1;
        u32 unused1 : 31;
    };
};
CHECK_SIZE(SoundBankFlags, 4);

struct SoundBankEntry
{
    ResourceHeader header;
    SoundBankFlags flags;
};

union SoundBankReaderBits
{
    u32 value;
    struct
    {
        u32 found : 1;
        u32 read : 1;
        u32 wholeFile : 1;
        u32 closesFile : 1;
        u32 unused4 : 28;
    };
};
CHECK_SIZE(SoundBankReaderBits, 4);

class SoundBankReader : public GenericItemReader
{
public:
    SoundBankReaderBits bits;
    SoundBankEntry* bank;
    String path;
    u32 offset;
    u32 size;
    FileStream* stream;

    static SoundBankReader* Construct(SoundBankReader* reader, SoundBankEntry* bank, u32 offset, u32 size) RETAIL(FUN_002ac958);
    void Destroy(u32 flags) RETAIL(FUN_002ac8e0);
    s32 Begin(FileStream* stream) RETAIL(FUN_002a9b48);
    bool IsDone() RETAIL(FUN_002ac9e8);
    void Finish(ReaderStack* stack) RETAIL(FUN_002aca50);
    void Restart() RETAIL(FUN_002acaa8);
};
CHECK_SIZE(SoundBankReader, 0x28);

class BdReader : public GenericItemReader
{
public:
    String path;
    u8 found;
    u8 inArchive;
    u8 unused16;
    u8 unused17;

    static BdReader* Construct(BdReader* reader, String* path, SectionReader* sectionReader, u8 inArchive, u8 unused)
        RETAIL(InitBDReader);
    void Destroy(u32 flags) RETAIL(FUN_002acab0);
    void Begin(FileStream* stream) RETAIL(FUN_002acbc0);
    bool IsDone() RETAIL(FUN_002acc30);
    void Finish(ReaderStack* stack) RETAIL(FUN_002acc38);
    void Restart() RETAIL(FUN_002acb30);
};
CHECK_SIZE(BdReader, 0x18);

union ReadersStorageBits
{
    u32 value;
    struct
    {
        u32 unused0 : 3;
        u32 finishing : 1;
        u32 unused4 : 28;
    };
};
CHECK_SIZE(ReadersStorageBits, 4);

struct GameReadersStorage
{
    ReadersStorageBits bits;
    FileStream* stream;
    GenericItemReader** buffer;
    u32 bufferCapacity;
    u32 bufferStart;
    u32 bufferCount;
    GenericItemReader* current;
    ReaderStack stack;
};
CHECK_SIZE(GameReadersStorage, 0x24);

class ItemInterface
{
public:
    const GccVTableEntry* vtable;

    void Destroy(u32 flags)
    {
        CallVirtual<void>(this, vtable, 1, flags);
    }

    bool CanRead(u32 type)
    {
        return CallVirtual<u32>(this, vtable, 4, type) != 0;
    }

    SectionReader* GetReader(s32 index, struct ItemHeader* header, s32* size)
    {
        return CallVirtual<SectionReader*>(this, vtable, 5, index, header, size);
    }

    void SetCount(u32 count)
    {
        CallVirtual<void>(this, vtable, 7, count);
    }

    void Finish(s32 read, u32 count, u32 end)
    {
        CallVirtual<void>(this, vtable, 8, read, count, end);
    }

    void BaseDestroy(u32 flags) RETAIL(DestroyItem);
    void BaseSetCount(u32 count) RETAIL(FUN_00179528);
    void BaseFinish(s32 read, u32 count, u32 end) RETAIL(FUN_00179530);
};

struct ItemHeader
{
    u32 offset;
    s32 size;
    u32 id;
};

enum SectionType : u32
{
    DefaultSectionType = 1,
    GraphicsKindSectionType = 3,
};

union SectionFormat
{
    u32 value;
    struct
    {
        u32 type : 16;
        u32 version : 16;
    };
};
CHECK_SIZE(SectionFormat, 4);

constexpr u32 SectionVersions = 2;

struct SectionHeader
{
    SectionFormat format;
    u32 itemCount;
    u32 size;
};
CHECK_SIZE(SectionHeader, 0xC);

class PackageSectionReader
{
public:
    const GccVTableEntry* vtable;
    ItemInterface* item;
    u32 start;
    u8 unused0C;

    void Destroy(u32 flags) RETAIL(FUN_002b7390);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(LoadSectionItems);
};
CHECK_SIZE(PackageSectionReader, 0x10);

class ItemSectionReader
{
public:
    const GccVTableEntry* vtable;
    ItemInterface* item;
    u32 count;
    u32 size;
    u32 start;
    String path;

    void Destroy(u32 flags) RETAIL(FUN_002b6810);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(LoadItemSection);
};
CHECK_SIZE(ItemSectionReader, 0x20);

class ItemsReadSectionReader
{
public:
    const GccVTableEntry* vtable;
    ItemInterface* item;
    u32 count;
    s32 read;
    u32 end;

    void Destroy(u32 flags) RETAIL(FUN_002b6860);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(FUN_002b68b0);
};
CHECK_SIZE(ItemsReadSectionReader, 0x14);

extern "C"
{
    extern GameReadersStorage* g_ReadersStorages[ReadersStorageCount] RETAIL(G_GameReadersStorages);
    extern const GccVTableEntry g_ItemInterfaceVTable[] RETAIL(ItemInterface_methods);
    extern const GccVTableEntry g_PackageSectionReaderVTable[] RETAIL(PackageSecReader_methods);
    extern const GccVTableEntry g_ItemSectionReaderVTable[] RETAIL(ItemSectionReader_methods);
    extern const GccVTableEntry g_ItemsReadSectionReaderVTable[] RETAIL(D_00306EB0);

    void AddResourcePackageToLoadQueue(ItemInterface* item, const char* path, s32 inArchive);
    void AddSectionToLoadQueue(ItemInterface* item, u32 start);
    void ReadSectionHeader(const u8* data, ItemInterface* item, u32 start) RETAIL(FUN_002b4970);
    ItemHeader* ItemHeaderInFile(ItemHeader* header, const ItemHeader* entry, u32 start) RETAIL(SetNextItem);
    u32 SectionItemCount(const u8* section) RETAIL(GetItemsAmountInItem);
    u32 GetSectionSize(const u8* section);
    extern Archive* g_CurrentArchive RETAIL(D_0030A438);
    extern const GccVTableEntry g_GenericItemReaderVTable[] RETAIL(ItemReaderInterface_methods);
    extern const GccVTableEntry g_FileCloseReaderVTable[] RETAIL(D_00306BC0);
    extern const GccVTableEntry g_MemoryReaderVTable[] RETAIL(D_00306B88);
    extern const GccVTableEntry g_SubItemsReaderVTable[] RETAIL(SubSectionsReader_methods);
    extern const GccVTableEntry g_SoundBankReaderVTable[] RETAIL(D_00306AA8);
    extern const GccVTableEntry g_BdReaderVTable[] RETAIL(D_00306A70);
    extern s32 g_ReadersMode RETAIL(D_0030A430);
    extern u32 g_ReadersSteps RETAIL(D_0030A434);
    extern u8 g_ReadersCompact RETAIL(D_0030A423);

    GameReadersStorage* InitReadersStorage(u32 index);
    void AddItemReaderToReaderStorage(GameReadersStorage* storage, GenericItemReader* reader, s32 front);
    bool StorageStartNext(GameReadersStorage* storage) RETAIL(SetNextArchiveReader_);
    bool StorageStep(GameReadersStorage* storage, bool* started) RETAIL(ReadSections_);
    void LoadQueuedSectionsIntoMemory_();
    u32 ReadersStep(bool* started) RETAIL(FUN_002b54a8);
}

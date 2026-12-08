#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/string.h"

class GenericItemReader;
struct GameReadersStorage;
struct ReaderStack;

struct ArchiveEntry
{
    u32 start;
    u32 size;
};

struct ArchiveFile
{
    ArchiveEntry entry;
    String path;
};
CHECK_SIZE(ArchiveFile, 0x14);

struct StringList
{
    String* items;
    u32 count;
    u32 capacity;
    u32 growth;
};

struct StringListIterator
{
    const GccVTableEntry* vtable;
    StringList* list;
    s32 index;

    void Destroy(u32 flags) RETAIL(FUN_00101458);
    void BaseDestroy(u32 flags) RETAIL(FUN_00101428);
    void First() RETAIL(FUN_00101488);
    u32 IsDone() RETAIL(FUN_00101620);
    String* Current() RETAIL(FUN_001014b8);
    void Next() RETAIL(FUN_00101650);
    void Previous() RETAIL(FUN_001014a8);
    void Last() RETAIL(FUN_00101490);
    StringListIterator* Assign(const StringListIterator* other) RETAIL(FUN_00101660);
};
CHECK_SIZE(StringListIterator, 0xC);

struct Archive
{
    static constexpr u16 FilesGrowth = 0x40;
    static constexpr u32 LookupsGrowth = 10;

    ArchiveFile* files;
    u16 count;
    u16 capacity;
    u16 growth;
    ArchiveFile* lastFound;
    StringList lookups;
    String path;
};
CHECK_SIZE(Archive, 0x2C);
CHECK_OFFSET(Archive, path, 0x20);

class SectionReader
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        ReadSlot = 2,
        MissingSlot = 3,
    };

    const GccVTableEntry* vtable;

    void Destroy(u32 flags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, flags);
    }

    void Read(u8* data, u32 size, ReaderStack* readers)
    {
        CallVirtual<void>(this, vtable, ReadSlot, data, size, readers);
    }

    void Missing(u8* data, u32 size, ReaderStack* readers)
    {
        CallVirtual<void>(this, vtable, MissingSlot, data, size, readers);
    }

    void BaseDestroy(u32 flags) RETAIL(SectionReaderInterface_dtor);
};

class ArchiveSectionReader : public SectionReader
{
public:
    Archive* archive;
    String path;

    void Destroy(u32 flags) RETAIL(FUN_002b6de0);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(UnpackArchiveIntoMemory);
};
CHECK_SIZE(ArchiveSectionReader, 0x14);

class ArchiveFilesReleaser : public SectionReader
{
public:
    void Destroy(u32 flags) RETAIL(FUN_002b70d0);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(FUN_002b7100);
};

extern "C"
{
    extern const GccVTableEntry g_SectionReaderVTable[] RETAIL(SectionReaderInterface_Methods);
    extern const GccVTableEntry g_ArchiveSectionReaderVTable[] RETAIL(ArchiveLoader_Methods);

    void ArchiveLoad(Archive* archive, const char* path, s32 readNow, GameReadersStorage* storage) RETAIL(FUN_002b55b0);
    ArchiveEntry* ArchiveFind(Archive* archive, const char* path) RETAIL(FUN_002b7258);
    ArchiveFile* ArchiveSearch(Archive* archive, String* path) RETAIL(FUN_002b57e8);
    s32 ArchiveAddFile(Archive* archive, const ArchiveEntry* entry, String* path) RETAIL(LoadFileIntoMemory);
    void ArchiveInsertFile(Archive* archive, s32 index, const ArchiveEntry* entry, String* path) RETAIL(FUN_002b73e8);
    s32 StringListAdd(StringList* list, String* string) RETAIL(FUN_002b76d8);
}

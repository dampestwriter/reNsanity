#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/archive.h"
#include "game/graphicstables.h"
#include "game/readers.h"
#include "game/string.h"

class MemoryStream;
struct SoundTable;
class Sm2Loader;
struct ChunkData;
struct ChunkEntry;
struct InstanceSectionItem;
struct LayoutInstances;

struct CodeKindReader
{
    const GccVTableEntry* vtable;
    struct ResourceTable* table;
    void* objects;
};
CHECK_SIZE(CodeKindReader, 0xC);

struct ResourceSectionReader
{
    const GccVTableEntry* vtable;
    u32 id;
    s32 index;
    struct ResourceTable* table;
    void* objects;
};
CHECK_SIZE(ResourceSectionReader, 0x14);

struct CodeItem : ItemInterface
{
    struct GameResources* resources;
    CodeKindReader objects;
    CodeKindReader behaviours;
    CodeKindReader animations;
    CodeKindReader models;
    CodeKindReader codeModels;
    CodeKindReader sounds;
    CodeKindReader voices[6];

    static CodeItem* Construct(CodeItem* item, struct GameResources* resources, u32* objects) RETAIL(InitCodeItem);
    void Unload(u32 destroyFlags) RETAIL(UnloadCode);
    s32 SectionCount() RETAIL(GetSubSectionsAmount_0026A938);
    s32 SectionType() RETAIL(FUN_0026a940);
    bool CanRead(u32 type) RETAIL(FUN_0026a948);
    void ReleaseResources() RETAIL(FUN_0026a958);
    void QueueSubsection(u32 kind, u32 start) RETAIL(LoadCodeSubSection);
};
CHECK_SIZE(CodeItem, 0x98);

struct CodeSubsectionReader : SectionReader
{
    u32 kind;
    u32 start;
    CodeItem* item;

    void Destroy(u32 flags) RETAIL(FUN_00268408);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(LoadItem);
};
CHECK_SIZE(CodeSubsectionReader, 0x10);

struct SoundTableItem : ItemInterface
{
    SoundTable* table;
    void* objects;
};
CHECK_SIZE(SoundTableItem, 0xC);

extern "C"
{
    extern const GccVTableEntry g_SoundTableItemVTable[] RETAIL(CodeSfxItem_Methods);
    extern u8 g_Rm2Queued RETAIL(D_0030A230);
}

class Sm2Reader : public ItemInterface
{
public:
    enum FileKind : u32
    {
        FileSn = 0,
        FileLvl = 2,
        FileLgt = 3,
        FileSca = 4,
        FileLk = 5,
    };

    String path;
    u8 reading;
    u8 unused11[3];
    Sm2Loader* loader;
    GraphicsItem graphics;

    static Sm2Reader* Construct(Sm2Reader* reader, Sm2Loader* loader) RETAIL(CreateSM2);
    void Destroy(u32 flags) RETAIL(FUN_001f5950);
    s32 SectionCount() RETAIL(GetSubSectionsAmount_SM2);
    s32 SectionType() RETAIL(FUN_001f5cb8);
    bool CanRead(u32 type) RETAIL(FUN_001f5cc0);
    SectionReader* GetReader(s32 index, ItemHeader* header, s32* size) RETAIL(GetSm2ItemSectionReader);
    void Unload() RETAIL(FUN_001f5db8);
    void Finish(s32 read, u32 count, u32 end) RETAIL(FUN_001f5d50);
    void Queue(bool now, bool queue) RETAIL(FUN_001f5c30);
    void FilePath(u32 kind, String* file) RETAIL(FUN_001f5ae8);
};
CHECK_SIZE(Sm2Reader, 0x88);

union Rm2ReaderBits
{
    u32 value;
    struct
    {
        u32 defaultChunk : 1;
        u32 reading : 1;
        u32 unused2 : 30;
    };
};
CHECK_SIZE(Rm2ReaderBits, 4);

class Rm2Reader : public ItemInterface
{
public:
    static constexpr u32 Layouts = 8;

    enum FileKind : u32
    {
        FileMa2,
        FileMc2,
        FileMe2,
        FileGa2,
        FileGc2,
        FileGe2,
        FileGw2,
        FileSu2,
        FilePtl,
        FileTri,
    };

    Rm2ReaderBits bits;
    String path;
    struct GameResources* resources;
    u32* objects;
    struct CollisionData** collision;
    GraphicsItem graphics;
    CodeItem code;
    LayoutInstances* layouts[Layouts];
    InstanceSectionItem* instanceItems[Layouts];
    ChunkEntry* entry;

    static Rm2Reader* Construct(Rm2Reader* reader, ChunkEntry* entry) RETAIL(CreateRM2);
    static Rm2Reader* ConstructDefault(Rm2Reader* reader, const char* path, struct GameResources* resources, u32* objects)
        RETAIL(CreateDefaultRM2);
    void Destroy(u32 flags) RETAIL(DestroyRM2);
    s32 SectionCount() RETAIL(GetSubSectionsAmount_RM2);
    s32 SectionType() RETAIL(FUN_0026a348);
    bool CanRead(u32 type) RETAIL(FUN_0026a350);
    SectionReader* GetReader(s32 index, ItemHeader* header, s32* size) RETAIL(GetRm2ItemSectionReader);
    void Unload() RETAIL(FUN_0026a490);
    void Finish(s32 read, u32 count, u32 end) RETAIL(FUN_0026a418);
    void Queue(bool now, bool queue) RETAIL(AddRm2ToLoadQueue);
    void ReadSection(u32 id, u32 offset, MemoryStream* stream) RETAIL(ReadRM2);
    void DestroyInstances() RETAIL(FUN_0026a4f0);
    void FilePath(u32 kind, String* file) RETAIL(FUN_0026a070);
};
CHECK_SIZE(Rm2Reader, 0x16C);

class ChunkSectionReader : public SectionReader
{
public:
    u32 id;
    u32 offset;
    ItemInterface* item;
};
CHECK_SIZE(ChunkSectionReader, 0x10);

class Sm2SectionReader : public ChunkSectionReader
{
public:
    void Destroy(u32 flags) RETAIL(FUN_001f5920);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(LoadSM2);
};

class Rm2SectionReader : public ChunkSectionReader
{
public:
    void Destroy(u32 flags) RETAIL(FUN_00268588);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(LoadRM2);
};

class ScenerySectionReader : public SectionReader
{
public:
    MemoryStream* stream;
    s32 diskHandle;

    static ScenerySectionReader* Construct(ScenerySectionReader* reader, const u8* data, u32 size) RETAIL(FUN_002acca8);
    void Destroy(u32 flags) RETAIL(FUN_002acd70);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(FUN_002ace10);
    void Missing(u8* data, u32 size, ReaderStack* readers) RETAIL(FUN_002ace18);
};
CHECK_SIZE(ScenerySectionReader, 0xC);

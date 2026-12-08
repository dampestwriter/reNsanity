#pragma once

#include "common.h"
#include "gcc2.h"

union ResourceBits
{
    u32 value;
    struct
    {
        u32 references : 16;
        u32 unused16 : 1;
        u32 kept : 1;
        u32 unused18 : 14;
    };
};
CHECK_SIZE(ResourceBits, 4);

struct ResourceHeader
{
    ResourceBits bits;
    u32 id;
};

constexpr u32 NoResourceId = 0xFFFFFFFF;

constexpr u16 ResourceIndexMask = 0x7FFF;
constexpr u16 UndefinedId = 0xFFFF;

inline ResourceHeader* HeaderOf(void* resource)
{
    return static_cast<ResourceHeader*>(resource);
}

inline void ConstructResourceHeader(void* resource)
{
    ResourceHeader* header = HeaderOf(resource);
    header->bits.references = 0;
    header->bits.unused16 = 0;
    header->bits.kept = 0;
    header->id = NoResourceId;
}

inline void ConstructResourceHeader(void* resource, u32 id)
{
    ResourceHeader* header = HeaderOf(resource);
    header->bits.references = 0;
    header->bits.unused16 = 0;
    header->bits.kept = 0;
    header->id = id;
}

inline void TakeReference(void* resource)
{
    ResourceHeader* header = HeaderOf(resource);
    header->bits.kept = 0;
    header->bits.references++;
}

struct DeletionQueue
{
    static constexpr u32 Size = 0x2FF;

    u16 head;
    u16 count;
    void* items[Size];

    void Push(void* item)
    {
        u32 at = head + count;
        if (at >= Size)
        {
            at -= Size;
        }

        items[at] = item;
        count++;
    }

    template <typename Delete>
    bool DeleteFirst(Delete deleteItem)
    {
        if (count == 0)
        {
            return false;
        }

        void* item = items[head];
        if (item != nullptr)
        {
            deleteItem(item);
        }

        count--;
        head++;
        if (head >= Size)
        {
            head -= Size;
        }

        return true;
    }
};
CHECK_SIZE(DeletionQueue, 0xC00);

union ResourceTableBits
{
    u32 value;
    struct
    {
        u32 capacity : 14;
        u32 unused14 : 1;
        u32 unused15 : 1;
        u32 unused16 : 16;
    };
};
CHECK_SIZE(ResourceTableBits, 4);

struct ResourceTable
{
    ResourceTableBits bits;
    void** items;
    u16* order;
    u32 unused0C;
    DeletionQueue* queue;
    const GccVTableEntry* vtable;
};
CHECK_SIZE(ResourceTable, 0x18);

struct GameResources
{
    enum Slot : u32
    {
        DestroySlot = 1,
        SetUpCodeModelsSlot = 2,
    };

    u32 languageCount;
    const void* unused04;
    ResourceTable* objects;
    ResourceTable* scripts;
    ResourceTable* animations;
    ResourceTable* models;
    ResourceTable* codeModels;
    ResourceTable* sounds;
    ResourceTable** voices;
    DeletionQueue* objectQueue;
    DeletionQueue* scriptQueue;
    DeletionQueue* animationQueue;
    DeletionQueue* modelQueue;
    DeletionQueue* codeModelQueue;
    DeletionQueue* soundQueue;
    DeletionQueue** voiceQueues;
    const GccVTableEntry* vtable;

    static GameResources* ConstructBase(GameResources* resources, u32 languageCount, const void* agentsPath) RETAIL(InitResources);
    static GameResources* Construct(GameResources* resources) RETAIL(InitializeAllGameResources);
    ResourceTable* MakeObjectTable(u32 capacity) RETAIL(InitObjectTable);
    ResourceTable* MakeScriptTable(u32 capacity) RETAIL(InitScriptTable);
    ResourceTable* MakeAnimationTable(u32 capacity) RETAIL(InitAnimationTable);
    ResourceTable* MakeCodeModelTable(u32 capacity) RETAIL(InitCodeModelTable);
    ResourceTable* MakeModelTable(u32 capacity) RETAIL(InitOgiTable);
    ResourceTable* MakeSoundTable(u32 capacity) RETAIL(InitSoundTable);
    ResourceTable** MakeVoiceTables(u32 capacity) RETAIL(InitVoiceTables);
    void DestroyBase(u32 destroyFlags) RETAIL(FUN_00264c48);
    void TakeObjects(const u32* objects) RETAIL(FUN_00266180);
    void ReleaseObjects(const u32* objects) RETAIL(FUN_00266260);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0017a720);
    void SetUpCodeModels(u32 clear) RETAIL(FUN_00171c20);
    void Nothing3() RETAIL(FUN_0017a748);
};

extern "C"
{
    void ReleaseCodeResources(GameResources* resources) RETAIL(FUN_00265920);
    extern ResourceTable* g_ScriptTable RETAIL(G_ScriptTable);
    u16* CopyResourceId(u16* to, const u16* from) RETAIL(MoveShortFromS2toS1);
}
CHECK_OFFSET(GameResources, voiceQueues, 0x3C);
CHECK_SIZE(GameResources, 0x44);

#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/chunkdata.h"
#include "game/chunkfiles.h"
#include "game/hull.h"
#include "game/instances.h"
#include "game/math.h"
#include "game/place.h"
#include "game/readers.h"
#include "game/string.h"

class Stream;
struct AiNavigation;
struct AiPosition;
struct GameResources;
template <typename T>
struct PointerArray;
struct ChunkLoader;
struct ChunkManager;
struct InstanceContext;
struct PersistentFlags
{
    enum Slot : u32
    {
        WordsToReadSlot = 1,
        WordsSlot = 2,
        WordCountSlot = 3,
        CountSlot = 4,
        DestroySlot = 5,
        ReadSlot = 6,
        WriteSlot = 7,
    };

    const GccVTableEntry* vtable;

    const u32* WordsToRead()
    {
        return CallVirtual<const u32*>(this, vtable, WordsToReadSlot);
    }

    u32* Words()
    {
        return CallVirtual<u32*>(this, vtable, WordsSlot);
    }

    u32 WordCount()
    {
        return CallVirtual<u32>(this, vtable, WordCountSlot);
    }

    u32 Count()
    {
        return CallVirtual<u32>(this, vtable, CountSlot);
    }

    void Destroy(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, destroyFlags);
    }

    void Read(Stream* stream)
    {
        CallVirtual<void>(this, vtable, ReadSlot, stream);
    }

    void Write(Stream* stream)
    {
        CallVirtual<void>(this, vtable, WriteSlot, stream);
    }

    static PersistentFlags* ConstructBase(PersistentFlags* flags) RETAIL(FUN_002691b0);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_002691c8);
    void Clear() RETAIL(FUN_002691f8);
};
struct ReferencedObject;
struct Reference;
struct TimeClock;

struct LoaderReference
{
    ChunkLoader* loader;
    ReferenceBits bits;
};

class WantPolicy
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        WantsSlot = 2,
        DoesNotWantSlot = 3,
    };

    const GccVTableEntry* vtable;

    void BaseDestroy(u32 flags) RETAIL(FUN_001f6880);

    void Destroy(u32 flags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, flags);
    }

    bool Wants(ChunkLoader* loader)
    {
        return CallVirtual<u32>(this, vtable, WantsSlot, loader) != 0;
    }

    bool DoesNotWant(ChunkLoader* loader)
    {
        return CallVirtual<u32>(this, vtable, DoesNotWantSlot, loader) != 0;
    }
};

class Sm2WantPolicy : public WantPolicy
{
public:
    void Destroy(u32 flags) RETAIL(FUN_001f5800);
    bool Wants(ChunkLoader* loader) RETAIL(FUN_001f5838);
    bool DoesNotWant(ChunkLoader* loader) RETAIL(FUN_001f5848);
    bool JustPastWanted(ChunkLoader* loader) RETAIL(FUN_001f5860);
};

class Rm2WantPolicy : public WantPolicy
{
public:
    void Destroy(u32 flags) RETAIL(FUN_00269440);
    bool Wants(ChunkLoader* loader) RETAIL(FUN_00269478);
    bool DoesNotWant(ChunkLoader* loader) RETAIL(FUN_00269490);
    bool JustPastWanted(ChunkLoader* loader) RETAIL(FUN_002694a8);
};

class ChunkLoaderBase
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        StartLoadingSlot = 2,
        ContinueLoadingSlot = 3,
        StartUnloadingSlot = 4,
        ContinueUnloadingSlot = 5,
        HoldsSlot = 6,
        StepSlot = 7,
        IsWantedSlot = 8,
        IsUnwantedSlot = 9,
    };

    enum State : s32
    {
        None = 0,
        Queued = 1,
        WaitingToLoad = 2,
        Loading = 3,
        Loaded = 4,
        WaitingToUnload = 5,
        Unloading = 6,
        Unloaded = 7,
    };

    ChunkLoader* loader;
    WantPolicy* policy;
    s32 stateTime;
    s32 delay;
    s32 state;
    const GccVTableEntry* vtable;

    void Destroy(u32 flags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, flags);
    }

    bool StartLoading(s32 index, bool now)
    {
        return CallVirtual<u32>(this, vtable, StartLoadingSlot, index, now) != 0;
    }

    bool ContinueLoading(s32 index, bool now)
    {
        return CallVirtual<u32>(this, vtable, ContinueLoadingSlot, index, now) != 0;
    }

    bool StartUnloading(s32 index, bool now)
    {
        return CallVirtual<u32>(this, vtable, StartUnloadingSlot, index, now) != 0;
    }

    bool ContinueUnloading(s32 index, bool now)
    {
        return CallVirtual<u32>(this, vtable, ContinueUnloadingSlot, index, now) != 0;
    }

    bool Holds(ReferencedObject* object)
    {
        return CallVirtual<u32>(this, vtable, HoldsSlot, object) != 0;
    }

    bool Step(bool now)
    {
        return (CallVirtual<u32>(this, vtable, StepSlot, now) & 0xFF) != 0;
    }

    bool IsWanted()
    {
        return CallVirtual<u32>(this, vtable, IsWantedSlot) != 0;
    }

    bool IsUnwanted()
    {
        return CallVirtual<u32>(this, vtable, IsUnwantedSlot) != 0;
    }

    static ChunkLoaderBase* Construct(ChunkLoaderBase* base, ChunkLoader* loader) RETAIL(FUN_002ad1b0);
    void DestroyBase(u32 flags) RETAIL(FUN_002ad248);
    bool StepStates(bool now) RETAIL(FUN_002aa8a0);
    bool PolicyWants() RETAIL(FUN_002ad2a0);
    bool PolicyDoesNotWant() RETAIL(FUN_002ad318);

    bool IsQueued(bool any) RETAIL(FUN_002ad390);
    bool IsLoading(bool any) RETAIL(FUN_002ad3b0);
    bool IsLoaded(bool any) RETAIL(FUN_002ad3d0);
};
CHECK_SIZE(ChunkLoaderBase, 0x18);

struct ChunkEntry
{
    String path;
    u16 index;
    u16 unused0E;
    ChunkManager* manager;
    ChunkDataReference* data;
    u32* objects;
    PersistentFlags* savedFlags;
    PersistentFlags* unsavedFlags;
    u16 nextFlagSlot;
    u16 unused26;
    AiNavigation* navigation;
    PointerArray<void>* positions;
    u32 positionCount;
    PointerArray<void>* paths;

    void* OtherLayoutPosition(u32 index) RETAIL(FUN_00268788);
    u16 NextFlagSlot() RETAIL(NextPersistentFlagSlot);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00263fa8);
    void DestroyPositions() RETAIL(FUN_00263da8);
    void DestroyPaths() RETAIL(FUN_00263e98);
};
CHECK_OFFSET(ChunkEntry, savedFlags, 0x1C);
CHECK_OFFSET(ChunkEntry, navigation, 0x28);
CHECK_OFFSET(ChunkEntry, manager, 0x10);
CHECK_SIZE(ChunkEntry, 0x38);

union ChunkManagerFlags
{
    u16 value;
    struct
    {
        u16 queuesDefaultRm2 : 1;
        u16 takesNoObjects : 1;
        u16 unused2 : 14;
    };
};
CHECK_SIZE(ChunkManagerFlags, 2);

struct ChunkManager
{
    enum Slot : u32
    {
        AddChunkSlot = 1,
        RemoveChunkSlot = 2,
    };

    static constexpr u32 MaxChunks = 0x200;
    static constexpr u32 Counters = 1000;

    u16 count;
    ChunkManagerFlags flags;
    ChunkEntry* entries[MaxChunks];
    Rm2Reader* defaultReader;
    u32* defaultObjects;
    struct GameResources* resources;
    struct PathFinder* pathFinder;
    InstanceIds instanceIds;
    s32 counters[Counters];
    const GccVTableEntry* vtable;

    ChunkEntry* AddChunk(const char* path, ChunkData* chunk)
    {
        return CallVirtual<ChunkEntry*>(this, vtable, AddChunkSlot, path, chunk);
    }

    void RemoveChunk(ChunkEntry* entry)
    {
        CallVirtual<void>(this, vtable, RemoveChunkSlot, entry);
    }

    static ChunkManager* Construct(ChunkManager* manager, struct GameResources* resources, u32 queuesDefaultRm2,
                                   u32 takesNoObjects) RETAIL(FUN_00268b50);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00268c10);
    void LoadDefault(const char* path) RETAIL(LoadDefault);
    ChunkEntry* NewEntry(const char* path, ChunkData* chunk, void* unused, PersistentFlags* store) RETAIL(FUN_00268948);
    u32 RemoveChunkEntry(ChunkEntry* entry) RETAIL(FUN_00268a78);
    void ClearCounters() RETAIL(FUN_00268da8);
    ChunkEntry* AddChunkEntry(const char* path, ChunkData* chunk) RETAIL(FUN_00264248);
};
CHECK_OFFSET(ChunkManager, instanceIds, 0x814);
CHECK_OFFSET(ChunkManager, counters, 0x1018);
CHECK_OFFSET(ChunkManager, vtable, 0x1FB8);

extern "C"
{
    extern ChunkManager* g_ChunkManager RETAIL(G_ChunkManager_);
    void* ConstructChunkManager(void* manager, void* factory, u32 queuesDefaultRm2, u32 takesNoObjects) RETAIL(FUN_0017a508);
}

extern "C"
{
    ChunkEntry* ChunkOfInstance(void* chunks, struct InstanceContext* instance) RETAIL(GetChunkMetaFromInstanceContext);
    ChunkEntry* FindChunkEntry(ChunkManager* chunks, const char* path) RETAIL(FindChunkInfoByName);
    ChunkEntry* ChunkOfIndex(void* manager, u16 index) RETAIL(FUN_00268e60);
    void UnloadChunkEntry(ChunkEntry* chunk) RETAIL(FUN_002687e0);
    void SetUnsavedFlags(ChunkEntry* entry, PersistentFlags* flags) RETAIL(FUN_002688b0);
    void UnloadAllChunks(ChunkManager* chunks) RETAIL(UnloadAllChunks_);
    AiPosition* NearestAiPosition(ChunkEntry* chunk, const Vector4* point, u16* index) RETAIL(FUN_002688d0);
    AiPosition* NearestFlaggedAiPosition(ChunkEntry* chunk, const Vector4* point, u16* index, u32 required, u32 ruledOut)
        RETAIL(FUN_00268910);
    void ResetChunkInstances(ChunkManager* chunks, u32 entry, const u32* filter) RETAIL(FUN_00268fe0);
    void ResetChunks(ChunkManager* chunks, u32 entry, u32 dropInstances) RETAIL(FUN_00269038);
    void SetGameCounter(void* manager, u32 counter, s32 value) RETAIL(FUN_002690f8);
    void AddToGameCounter(void* manager, u32 counter, s32 value) RETAIL(FUN_00269108);
    s32 GameCounter(void* manager, u32 counter) RETAIL(FUN_00269130);
    InstanceContext* FindChunkInstance(ChunkEntry* chunk, u16 id) RETAIL(FUN_00264120);
    void ReadChunkStates(ChunkManager* chunks, Stream* stream) RETAIL(FUN_00264390);
    void WriteChunkStates(ChunkManager* chunks, Stream* stream) RETAIL(FUN_00268f08);
    void StopFilteredObjectNodes(ChunkManager* chunks, const u32* filter) RETAIL(FUN_00264488);
    void SetPersistentFlag(PersistentFlags* flags, u32 index, u32 value) RETAIL(SetPersistentFlag);
    void TogglePersistentFlag(PersistentFlags* flags, u32 index) RETAIL(FUN_00269330);
    u32 GetPersistentFlag(PersistentFlags* flags, u32 index) RETAIL(GetPersistentFlag);
}

struct GameChunkLink;

class Sm2Loader : public ChunkLoaderBase
{
public:
    Sm2Reader* reader;
    ChunkDataReference* data;

    static Sm2Loader* Construct(Sm2Loader* loader, ChunkLoader* chunk) RETAIL(FUN_001f4560);
    void Destroy(u32 flags) RETAIL(FUN_001f45c0);
    bool StartLoading(s32 index, bool now) RETAIL(StartLoadingSM2);
    bool ContinueLoading(s32 index, bool now) RETAIL(FUN_001f5a18);
    bool StartUnloading(s32 index, bool now) RETAIL(FUN_001f5a70);
    bool ContinueUnloading(s32 index, bool now) RETAIL(FUN_001f4998);
    bool Holds(ReferencedObject* object) RETAIL(FUN_001f5aa8);
    bool Step(bool now) RETAIL(FUN_001f47e8);
    void UpdateLink(GameChunkLink* link) RETAIL(FUN_001f4750);
    void Unlink(GameChunkLink* link) RETAIL(FUN_001f59d0);
};
CHECK_SIZE(Sm2Loader, 0x20);

class Rm2Loader : public ChunkLoaderBase
{
public:
    Rm2Reader* reader;
    ChunkEntry* entry;

    static Rm2Loader* Construct(Rm2Loader* loader, ChunkLoader* chunk) RETAIL(FUN_002694c0);
    void Destroy(u32 flags) RETAIL(FUN_00269520);
    bool StartLoading(s32 index, bool now) RETAIL(FUN_002647e8);
    bool ContinueLoading(s32 index, bool now) RETAIL(FUN_00269600);
    bool StartUnloading(s32 index, bool now) RETAIL(FUN_002696f0);
    bool ContinueUnloading(s32 index, bool now) RETAIL(FUN_00269780);
    bool Holds(ReferencedObject* object) RETAIL(FUN_00269788);
    void UpdateLink(GameChunkLink* link) RETAIL(FUN_00269588);
    void Unlink(GameChunkLink* link) RETAIL(FUN_002695f8);
};
CHECK_SIZE(Rm2Loader, 0x20);

union LinkHullFlags
{
    u32 value;
    struct
    {
        u32 hasNext : 1;
        u32 unused1 : 31;
    };
};
CHECK_SIZE(LinkHullFlags, 4);

struct LinkHullList
{
    static constexpr u32 TypeId = 0x1D02;

    LinkHullFlags flags;
    LinkHullList* next;
    CollisionHull hull;
};
CHECK_SIZE(LinkHullList, 0x28);

union ChunkLinkType
{
    u32 value;
    struct
    {
        u32 hasHulls : 1;
        u32 loadsWithoutPlayer : 1;
        u32 unused2 : 30;
    };
};
CHECK_SIZE(ChunkLinkType, 4);

struct GameChunkLink
{
    ChunkLinkType type;
    String path;
    LoaderReference* loader;
    u8 unused14[0x20 - 0x14];
    ChunkLinkData data;
    LinkHullList* hulls;
    GameChunkLink* next;
    GameChunkLink* previous;
    u32 unusedCC;
};
CHECK_OFFSET(GameChunkLink, data, 0x20);
CHECK_SIZE(GameChunkLink, 0xD0);

struct ChunkLoadingManager;

union ChunkLoaderBits
{
    u32 value;
    struct
    {
        u32 depth : 4;
        u32 keepDepth : 4;
        u32 queuesFiles : 1;
        u32 takesNoObjects : 1;
        u32 linkedLoaded : 1;
        u32 linkedQueued : 1;
        u32 unused12 : 20;
    };
};
CHECK_SIZE(ChunkLoaderBits, 4);

struct ChunkLoader
{
    static constexpr u32 NoDepth = 0xF;
    static constexpr u32 WantedDepths = 2;

    LoaderReference* self;
    ChunkLoaderBits bits;
    s32 frame;
    String path;
    ChunkLoadingManager* manager;
    TimeClock* clock;
    Rm2Loader* rm2;
    Sm2Loader* sm2;
    GameChunkLink* links;
    ChunkLoader* next;
    ChunkLoader* previous;

    void Destroy(u32 flags) RETAIL(FUN_002a9df0);
};
CHECK_SIZE(ChunkLoader, 0x34);
CHECK_OFFSET(ChunkLoader, next, 0x2C);

enum ChunkLoadingMode : u32
{
    LoadingQueuedOnly = 0,
    LoadingKnownAtOnce = 1,
    LoadingAllAtOnce = 2,
    LoadingAtOnce = 3,
    LoadingDelayed = 4,
    LoadingStreamed = 5,
};

union ChunkLoadingBits
{
    u32 value;
    struct
    {
        u32 loaderCount : 12;
        u32 loadedCount : 12;
        u32 mode : 4;
        u32 queuesFiles : 1;
        u32 takesNoObjects : 1;
        u32 unloading : 1;
        u32 unused31 : 1;
    };
};
CHECK_SIZE(ChunkLoadingBits, 4);

struct ChunkLoadingManager
{
    ChunkLoadingBits bits;
    String path;
    s32 frame;
    TimeClock* clock;
    ChunkLoader* loaders;
    ChunkLoader* focusLoader;
    Reference* focus;
};
CHECK_SIZE(ChunkLoadingManager, 0x24);

extern "C"
{
    ChunkLoadingManager* ConstructChunkLoadingManager(ChunkLoadingManager* manager, TimeClock* clock, u32 mode) RETAIL(FUN_002ad3f0);
    ChunkLoader* FindChunkLoader(ChunkLoadingManager* manager, String* path) RETAIL(FUN_002ab078);
    ChunkLoader* FindChunkLoaderOf(ChunkLoadingManager* manager, ReferencedObject* object) RETAIL(FUN_002ad578);
    void SetChunkLoadingFocus(ChunkLoadingManager* manager, ReferencedObject* object) RETAIL(FUN_002ad478);
    ChunkLoader* QueueChunk(ChunkLoadingManager* manager, String* path, u32 depth) RETAIL(FUN_002aae10);
    bool UpdateChunkLoading(ChunkLoadingManager* manager, bool now, u8* read) RETAIL(FUN_002ab150);
    void UnloadEverything(ChunkLoadingManager* manager, bool now, ChunkManager* chunks) RETAIL(FUN_002aac68);

    bool ChunkLoaderIsLoaded(ChunkLoader* loader, bool any) RETAIL(FUN_002ad130);
    bool ChunkLoaderStep(ChunkLoader* loader, s32 frame, bool now) RETAIL(FUN_002aa708);
    bool LinkedChunksLoaded(ChunkLoader* loader, bool any) RETAIL(FUN_002a9fc8);
    void ChunkLoaderRemoveLinks(ChunkLoader* loader) RETAIL(FUN_002ad070);
    void LoadLinkedChunks(ChunkLoader* loader, s32 frame, u32 keepDepth, u32 depth);
    void LoadChunkLinks(ChunkLoader* loader, Stream* reader);
    void ReadChunkLink(GameChunkLink* link, Stream* reader);
    void DestroyChunkLink(GameChunkLink* link, u32 flags) RETAIL(FUN_002a9c80);
    LoaderReference** AssignLoaderReference(LoaderReference** to, LoaderReference** from) RETAIL(FUN_002ace40);

    LinkHullList* InitLinkHullList(LinkHullList* list, Stream* reader);
    void FreeLinkHullList(LinkHullList* list, u32 flags);
    void* MakeChunkLinkItem(void* builder, u32 type) RETAIL(FUN_002add58);
    void DestroyChunkLinkItemBuilder(void* builder, u32 destroyFlags) RETAIL(FUN_002add28);
    bool IsPositionInLinkHulls(LinkHullList* list, const Vector4* position);
    void ReadLinkHullList(LinkHullList* list, Stream* reader);

    void LinkListRemove(GameChunkLink* link, GameChunkLink** head, s32 previous, s32 next) RETAIL(FUN_002ae3e8);
    void LinkListPushFront(GameChunkLink* link, GameChunkLink** head, s32 previous, s32 next) RETAIL(FUN_002ae460);
    bool LoaderListContains(ChunkLoader* loader, ChunkLoader** head, s32 previous, s32 next) RETAIL(FUN_002ae4a0);
    void LoaderListPushFront(ChunkLoader* loader, ChunkLoader** head, s32 previous, s32 next) RETAIL(FUN_002ae4d8);
    void LoaderListRemove(ChunkLoader* loader, ChunkLoader** head, s32 previous, s32 next) RETAIL(FUN_002ae518);
}

#pragma once

#include "abi.h"
#include "common.h"
#include "game/array.h"
#include "game/layout.h"
#include "game/readers.h"

struct AiNavigation;
struct ChunkEntry;
struct GameResources;
struct InstanceContext;

struct LayoutContexts
{
    InstanceContext** contexts;
    u32 capacity;
};
CHECK_SIZE(LayoutContexts, 0x8);

union LayoutInstancesFlags
{
    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 chunkOwn : 1;
        u32 contextCount : 14;
        u32 unused16 : 16;
    };
};
CHECK_SIZE(LayoutInstancesFlags, 4);

struct LayoutInstances
{
    enum Kind : u32
    {
        KindTemplates,
        KindObjectInstances,
        KindAiPositions,
        KindAiPaths,
        KindPositions,
        KindPaths,
        KindTriggers,
        KindCameras,
        KindSurfaces,
        KindCount,
    };

    LayoutInstancesFlags flags;
    GameResources* resources;
    ChunkEntry* chunk;
    PointerArray<void>* kinds[KindCount];
    LayoutContexts* contexts;
    AiNavigation* navigation;
    PointerArray<void>* positions;
    PointerArray<void>* paths;

    static LayoutInstances* Construct(LayoutInstances* layout, u32 unregistered, u32 chunkOwn, GameResources* resources,
                                      ChunkEntry* chunk) RETAIL(FUN_0026a978);
    void Finish() RETAIL(FUN_00266ba0);
    void ReleaseRead() RETAIL(FUN_00266d90);
    void DestroyElements() RETAIL(FUN_002670f0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00266628);

    void RegisterTemplate(u32 index, u32 count, InstanceTemplate* instanceTemplate) RETAIL(FUN_0026aae8);
    void RegisterObjectInstance(u32 index, u32 count, ObjectInstance* instance) RETAIL(FUN_002667e0);
    void RegisterAiPosition(u32 index, u32 count, struct AiPosition* position) RETAIL(FUN_0026abc0);
    void RegisterAiPath(u32 index, u32 count, struct AiPath* path) RETAIL(FUN_0026ac78);
    void RegisterPosition(u32 index, u32 count, LayoutPosition* position) RETAIL(FUN_0026ad30);
    void RegisterPath(u32 index, u32 count, LayoutPath* path) RETAIL(FUN_0026ae70);
    void RegisterTrigger(u32 index, u32 count, MessageTrigger* trigger) RETAIL(FUN_00266958);
    void RegisterCamera(u32 index, u32 count, CameraTrigger* camera) RETAIL(FUN_00266a90);
    void RegisterSurface(u32 index, u32 count, CollisionSurface* surface) RETAIL(FUN_0026af98);
};
CHECK_OFFSET(LayoutInstances, contexts, 0x30);
CHECK_SIZE(LayoutInstances, 0x40);

struct InstanceKindItem : ItemInterface
{
    LayoutInstances* layout;
    PointerArray<void>** list;
    u32 count;
};
CHECK_SIZE(InstanceKindItem, 0x10);

struct InstanceKindReader
{
    const GccVTableEntry* vtable;
    LayoutInstances* layout;
    PointerArray<void>** list;
    u32 count;
};
CHECK_SIZE(InstanceKindReader, 0x10);

struct InstanceSectionItem : ItemInterface
{
    LayoutInstances* layout;
    InstanceKindItem kinds[LayoutInstances::KindCount];

    static InstanceSectionItem* Construct(InstanceSectionItem* item, LayoutInstances* layout) RETAIL(InitInstanceSectionItem);
    void QueueKind(u32 section, u32 start) RETAIL(LoadInstanceSectionSubSection);
};
CHECK_SIZE(InstanceSectionItem, 0x98);

struct InstanceSectionReader
{
    const GccVTableEntry* vtable;
    InstanceSectionItem* item;
    u32 section;
    u32 offset;
};
CHECK_SIZE(InstanceSectionReader, 0x10);

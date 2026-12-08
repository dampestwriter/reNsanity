#pragma once

#include "common.h"

struct DiskNode;

enum DiskNodeState : u32
{
    DiskNodeFree = 1,
    DiskNodeUsed = 2,
    DiskNodeMoving = 3,
    DiskNodeMoveDestination = 4,
    DiskNodeMovedAway = 5,
    DiskNodeMovedAwayExpired = 6,
    DiskNodeReleased = 7,
    DiskNodeReleasedExpired = 8,
};

enum DiskLoadState : u32
{
    DiskNotReadInto = 0,
    DiskLoading = 1,
    DiskLoaded = 2,
};

union DiskNodeBits
{
    u32 value;
    struct
    {
        u32 state : 4;
        u32 waitCount : 10;
        u32 ready : 1;
        u32 loadState : 2;
        u32 deferRelease : 1;
        u32 unused18 : 14;
    };
};
CHECK_SIZE(DiskNodeBits, 4);

struct DiskNode
{
    s32 index;
    u8* memory;
    u32 size;
    DiskNode* previousFree;
    DiskNode* nextFree;
    DiskNode* previous;
    DiskNode* next;
    DiskNodeBits bits;
};
CHECK_OFFSET(DiskNode, bits, 0x1C);
CHECK_SIZE(DiskNode, 0x20);

struct DiskMove
{
    DiskNode* source;
    DiskNode* destination;
    u32 copied;
    u32 size;
    u32 active;
    struct DiskManager* manager;
};
CHECK_SIZE(DiskMove, 0x18);

struct DiskPendingRelease
{
    DiskNode* node;
    DiskPendingRelease* previous;
    DiskPendingRelease* next;
};
CHECK_SIZE(DiskPendingRelease, 0xC);

constexpr s32 NoDiskHandle = -1;
constexpr u32 DiskSizeClasses = 16;
constexpr u32 DiskHandles = 5500;

struct DiskManager
{
    u8* pool;
    u32 poolSize;
    DiskNode* lowestFree;
    DiskNode* freeLists[DiskSizeClasses];
    s32 freeCount;
    DiskNode* nodes;
    u8* poolEnd;
    DiskNode* handles[DiskHandles];
    s16 freeHandles[DiskHandles];
    s32 handlesUsed;
    DiskMove* move;
    DiskPendingRelease* pendingReleases;
    s32 pendingReleaseCount;
};
CHECK_SIZE(DiskManager, 0x8150);
CHECK_OFFSET(DiskManager, handles, 0x58);
CHECK_OFFSET(DiskManager, move, 0x8144);

extern "C"
{
    DiskManager* GetDiskManager() RETAIL(GetDiskManager_);
    void DestroyTheDiskManager() RETAIL(FUN_00182460);

    DiskManager* DiskManagerConstruct(DiskManager* manager) RETAIL(FUN_00205a28);
    void DiskManagerDestroy(DiskManager* manager, u32 flags) RETAIL(FUN_00205af8);
    void DiskManagerSetPool(DiskManager* manager, void* pool, u32 size) RETAIL(FUN_00203888);

    s32* DiskAllocate(s32* handle, DiskManager* manager, u32 size, bool readInto, u32 deferRelease) RETAIL(GetDiskNodeIndex);
    void DiskRelease(DiskManager* manager, const s32* handle) RETAIL(FUN_00205c18);
    u8* DiskMemory(DiskManager* manager, const s32* handle) RETAIL(FUN_00205c70);
    void DiskMarkLoaded(DiskManager* manager, const s32* handle) RETAIL(FUN_00205c88);
    u8* DiskLoadedMemory(DiskManager* manager, const s32* handle) RETAIL(GetReadDiskDataPosition_);
    bool DiskNodeIsLoaded(const DiskNode* node) RETAIL(IsDiskNodeLoaded_);

    bool DiskCompactStep(DiskManager* manager, bool immediately) RETAIL(FUN_00205d18);
    void DiskCompactAll(DiskManager* manager) RETAIL(FUN_00203de0);
    void DiskProcessReleases(DiskManager* manager) RETAIL(FUN_00203ae8);
    void DiskNothing() RETAIL(FUN_00205d10);
}

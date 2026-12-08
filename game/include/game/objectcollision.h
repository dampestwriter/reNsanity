#pragma once

#include "common.h"
#include "game/math.h"

struct CollisionHull;
struct CollisionSurface;
struct GameOGI;
struct InstanceContext;
struct ReferencedObject;

union ObjectCollisionBits
{
    u64 value;
    struct
    {
        u64 stopsBodies : 1;
        u64 keepsJointMatrices : 1;
        u64 thin : 1;
        u64 unused3 : 61;
    };
};
CHECK_SIZE(ObjectCollisionBits, 8);

struct ObjectCollision
{
    static constexpr s32 NoCell = -1;

    ReferencedObject* owner;
    CollisionHull* hull;
    CollisionHull* givenHull;
    struct SceneryCell* sceneryCell;
    struct InstanceContext** cells;
    s32 cell;
    ReferencedObject* leftOut;
    Matrix4x4* hullMatrix;
    ObjectCollisionBits bits;
    u8 unused28[8];
    Box box;
    Box ownBox;
    GameOGI* ogi;
    Matrix4x4* jointMatrices;
    s32 jointMatrixCount;
    GameOGI* jointMatricesOgi;
    u16* surfaces;
    u8 unused84[0xC];
};
CHECK_OFFSET(ObjectCollision, bits, 0x20);
CHECK_OFFSET(ObjectCollision, box, 0x30);
CHECK_OFFSET(ObjectCollision, ogi, 0x70);
CHECK_OFFSET(ObjectCollision, surfaces, 0x80);
CHECK_SIZE(ObjectCollision, 0x90);

extern "C"
{
    ObjectCollision* ConstructObjectCollision(ObjectCollision* collision, ReferencedObject* owner) RETAIL(InitCollisionInformation_);
    void DestroyObjectCollision(ObjectCollision* collision, u32 destroyFlags) RETAIL(FUN_001f0870);
    s32 GetHullCount(ObjectCollision* collision) RETAIL(GetHullCount);
    CollisionHull* GetCollisionModel(ObjectCollision* collision, u32 index) RETAIL(FUN_001f0d30);
    u16 HullOwnSurface(ObjectCollision* collision, u32 index) RETAIL(GetHullSurface);
    CollisionSurface* GetHullSurface(ObjectCollision* collision, u32 index) RETAIL(FUN_001ebb40);
    void AllocateHullSurfaces(ObjectCollision* collision, s32 count) RETAIL(FUN_001f0e78);
    void CopyHullSurfaces(ObjectCollision* collision) RETAIL(FUN_001f07a8);
    void SetAllHullSurfaces(ObjectCollision* collision, u16 surface) RETAIL(FUN_001f0dc8);
    void SetHullOwnSurface(ObjectCollision* collision, u8 index, u16 surface) RETAIL(FUN_001f0ec0);
    u16 HullSurfaceIndex(ObjectCollision* collision, u8 index) RETAIL(FUN_001f0f68);
    void GetHullAndMatrix(ObjectCollision* collision, const Matrix4x4* matrix, s32 index, CollisionHull** hull, Matrix4x4* out)
        RETAIL(GetHullAndMatrix);
    void GetInstanceHull(ObjectCollision* collision, s32 index, CollisionHull** hull, Matrix4x4* matrix) RETAIL(FUN_001f0cc8);
    void GetInstanceHullBounds(ObjectCollision* collision, const Matrix4x4* matrix, Box* box) RETAIL(GetInstanceHullBounds);
    void HullJointMatrix(ObjectCollision* collision, u32 joint, s32 hull, Matrix4x4* out) RETAIL(CopyMatrixAtIndex);
    void MakeJointMatrices(ObjectCollision* collision) RETAIL(FUN_001eb468);
    void SetCollisionBox(ObjectCollision* collision, const Vector4* min, const Vector4* max, u32 makeHull, u32 ownBoxToo)
        RETAIL(FUN_001f08f8);
    void SetCentredCollisionBox(ObjectCollision* collision, const Vector4* extent, u32 makeHull, u32 ownBoxToo)
        RETAIL(FUN_001f09a8);
    void SetCollisionMatrix(ObjectCollision* collision, const Matrix4x4* matrix) RETAIL(FUN_001f0a78);
    void SetCollisionOgi(ObjectCollision* collision, GameOGI* ogi) RETAIL(FUN_001eb400);
    void SetCollisionSolid(ObjectCollision* collision, u32 solid) RETAIL(FUN_001f06f0);
    void ReleaseCollisionHull(ObjectCollision* collision) RETAIL(FUN_001f06b8);
    void MarkThinAndCopySurfaces(ObjectCollision* collision) RETAIL(FUN_001eb6a0);
    void* StepObjectCollision(ObjectCollision* collision) RETAIL(FUN_001f0af8);
    struct ChunkData* UpdateCollisionCell(ObjectCollision* collision, InstanceContext* owner) RETAIL(FUN_001eb250);
}

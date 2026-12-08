#pragma once

#include "abi.h"
#include "common.h"
#include "game/collision.h"
#include "game/hull.h"
#include "game/math.h"

struct MovingPoint
{
    u8 unused00[0x20];
    Vector4 velocity;
    Vector4 position;
};

struct PlaneSet
{
    s32 count;
    Vector4* planes;
};

union ContactKind
{
    enum Mask : u32
    {
        Hull = 0x1,
        Triangle = 0x2,
        PushedOut = 0x4,
        Ridden = 0x8,
        Touched = 0x10,
        StoodOn = 0x20,
        Ground = 0x40,
        NoPush = 0x80,
        PushRefused = 0x100,
        SphereBit = 0x800,
        Sphere = Hull | SphereBit,
        ProbeStart = 0x1000,
        KeptBits = Hull | Triangle | Touched | StoodOn | Ground | SphereBit,
    };

    u32 value;
    struct
    {
        u32 hull : 1;
        u32 triangle : 1;
        u32 pushedOut : 1;
        u32 ridden : 1;
        u32 touched : 1;
        u32 stoodOn : 1;
        u32 ground : 1;
        u32 noPush : 1;
        u32 pushRefused : 1;
        u32 marked : 1;
        u32 pushShared : 1;
        u32 sphere : 1;
        u32 probeStart : 1;
        u32 unused13 : 19;
    };
};
CHECK_SIZE(ContactKind, 4);

struct Contact
{
    PlaneSet space;
    struct InstanceContext* instance;
    s32 hullIndex;
    ContactKind kind;
    s32 outside;
    u8 unused18[0x20 - 0x18];
    Vector4 point;
    Vector4 sphere;
    Vector4 spherePush;
};
CHECK_SIZE(Contact, 0x50);

struct ContactList
{
    static constexpr s32 MostContacts = 32;

    Contact contacts[MostContacts];
    CollisionHit triangles[MostContacts];
    s32 count;
};
CHECK_OFFSET(ContactList, triangles, 0xA00);
CHECK_OFFSET(ContactList, count, 0x1200);
CHECK_SIZE(ContactList, 0x1210);

struct ContactSet
{
    Box box;
    ContactList solid;
    ContactList others;
};
CHECK_OFFSET(ContactSet, solid, 0x20);
CHECK_OFFSET(ContactSet, others, 0x1230);
CHECK_SIZE(ContactSet, 0x2440);

struct HullPlaneCacheEntry
{
    PlaneSet space;
    u8 unused08[0x10 - 0x8];
    Vector4 triangle[3];
    const CollisionHull* hull;
};
CHECK_OFFSET(HullPlaneCacheEntry, hull, 0x40);
CHECK_SIZE(HullPlaneCacheEntry, 0x50);

struct HullPlaneCache
{
    static constexpr s32 Entries = 64;

    HullPlaneCacheEntry entries[Entries];
    s32 next;
};
CHECK_OFFSET(HullPlaneCache, next, 0x1400);

constexpr s32 StuckFalling = -2;
constexpr s32 NoProbeHit = -2;
enum SegmentClip : s32
{
    SegmentOutside = 0,
    SegmentEnters = 1,
    SegmentStartsInside = 2,
};

extern "C"
{
    extern HullPlaneCache g_HullPlaneCache RETAIL(D_003C2420);
    extern ContactSet g_Contacts RETAIL(D_003C4030);
    extern u8 g_ContactsInUse RETAIL(D_0030A211);

    Vector4* PlaneSetPlanes(PlaneSet* set) RETAIL(FUN_002881c0);
    u32 PointInsidePlanes(f32 margin, const PlaneSet* set, const Vector4* point, s32* outside) RETAIL_N32(FUN_00288200);

    HullPlaneCacheEntry* ConstructHullPlaneCacheEntry(HullPlaneCacheEntry* entry) RETAIL(FUN_00288368);
    HullPlaneCache* ConstructHullPlaneCache(HullPlaneCache* cache) RETAIL(FUN_002882e8);
    u32 HullPlaneCacheEntryMatches(const HullPlaneCacheEntry* entry, const CollisionHit* triangle, const CollisionHull* hull)
        RETAIL(FUN_002884e8);
    void* FillHullPlaneCacheEntry(HullPlaneCacheEntry* entry, const CollisionHit* triangle, const CollisionHull* hull,
                                  PlaneSet* space) RETAIL(FUN_00288430);

    u32 PointInsideSolidContact(f32 margin, ContactSet* set, const Vector4* point, u32 mask) RETAIL_N32(FUN_00284560);
    u32 PushOutOfSpace(const PlaneSet* space, const Vector4* point, Vector4* push, void* unused) RETAIL(FUN_00283d60);
    u32 PushOutOfSpaceAgain(const PlaneSet* space, const Vector4* point, Vector4* push) RETAIL(FUN_002881e0);
    void MarkInstanceContact(ContactSet* set, struct InstanceContext* instance, s32 after, u32 bits) RETAIL(FUN_002886e8);
    s32 MarkSphereContactBelow(ContactSet* set) RETAIL(FUN_00288778);
    void PushOutOfSpheres(f32 height, f32 halfWidth, ContactSet* set, const Vector4* position, const Vector4* offset, Vector4* push)
        RETAIL_N32(FUN_00285648);
    s32 CollectCrossedPlanes(ContactSet* set, const Vector4* from, const Vector4* motion, const Vector4** planes, s32* contacts,
                             s32 most, s32* lastContact) RETAIL(FUN_00285958);
    void TouchContact(ContactSet* set, s32 index, const Vector4* motion, const Vector4* from, const Vector4* to) RETAIL(FUN_00285cb8);
    extern const s32 g_NoContacts[2] RETAIL(D_0030A218);
    u32 SlideStep(ContactSet* set, const Vector4* from, const Vector4* motion, Vector4* to, u32 limitClimb) RETAIL(FUN_00285f88);
    s32 CountContactsContaining(f32 margin, ContactSet* set, const Vector4* point, u32 mask) RETAIL_N32(FUN_002846a8);
    s32 FindGround(ContactSet* set, const Vector4* point, Vector4* normal) RETAIL(FUN_002867f8);
    s32 ProbeAlong(ContactSet* set, const Vector4* from, const Vector4* motion, Vector4* lastOutside, Vector4* normal)
        RETAIL(FUN_00286a50);
    s32 Move(f32 frameTime, ContactSet* set, const Vector4* from, const Vector4* motion, Vector4* end, Vector4* groundNormal,
             u32 limitClimb) RETAIL_N32(FUN_002871c8);
    s32 MoveCharacter(f32 frameTime, ContactSet* set, const Vector4* from, const Vector4* motion, Vector4* end,
                      Vector4* groundNormal, u32 limitClimb) RETAIL_N32(FUN_00286f48);
    s32 ClipSegmentToSpace(const PlaneSet* space, const Vector4* start, const Vector4* end, Vector4* entry, Vector4* plane)
        RETAIL(FUN_00283b80);
    f32 CastDown(f32 above, f32 below, ContactSet* set, const Vector4* point, Vector4* hit, Vector4* normal,
                 CollisionHit** triangle, struct InstanceContext** instance) RETAIL_N32(FUN_00287cc8);
    u32 StepUp(ContactSet* set, const Vector4* position, const Vector4* velocity, Vector4* outVelocity, u32 allowed)
        RETAIL(FUN_00287798);
    u32 GroundAhead(ContactSet* set, const MovingPoint* point) RETAIL(FUN_00287fd8);
    void ClearContactMarks(ContactSet* set) RETAIL(FUN_002887e0);

    void Depenetrate(ContactSet* set, const Vector4* position, Vector4* push, u32 hulls, u32 triangles, u32 pushBodies,
                     f32* pushed) RETAIL(FUN_00285220);

    ContactSet* ConstructContactSet(ContactSet* set) RETAIL(FUN_00288608);
    void ClearContacts(ContactSet* set) RETAIL(FUN_002888b8);
    void InitPhysicsStatics(u32 initialise, u32 priority) RETAIL(FUN_00288158);
    void ConstructPhysicsModule() RETAIL(FUN_00288930);
    ContactSet* BeginContacts() RETAIL(FUN_00288818);
    void EndContacts() RETAIL(FUN_002888b0);
    void AddTriangleContact(ContactSet* set, const CollisionHit* triangle, const CollisionHull* hull, u32 solid) RETAIL(FUN_00284da8);
    u32 MakeTriangleHullSpace(PlaneSet* space, const CollisionHit* triangle, const CollisionHull* hull) RETAIL(FUN_00284278);
    extern CollisionHit g_GatheredTriangles[ContactList::MostContacts] RETAIL(D_003C3830);
    u32 GatherBoxTriangleContacts(ContactSet* set, ChunkData* chunk, const Box* box, const CollisionHull* hull) RETAIL(FUN_002847f0);
    u32 GatherTriangleContacts(ContactSet* set, ChunkData* chunk, const Vector4* position, Vector4* motion, const CollisionHull* hull)
        RETAIL(FUN_00284978);
    void GatherInstanceContacts(ContactSet* set, ChunkData* chunk, const Vector4* position, const Vector4* motion, const u32* mask,
                                struct InstanceContext** skipped, s32 skippedCount, const CollisionHull* hull) RETAIL(FUN_00284f40);
    void AddInstanceHullContacts(ContactSet* set, const Box* box, struct InstanceContext* instance, const CollisionHull* hull,
                                 u32 solid) RETAIL(FUN_00284c40);
    u32 MakeHullHullSpace(PlaneSet* space, const CollisionHull* hull, const Matrix4x4* matrix, const CollisionHull* other,
                          const Matrix4x4* otherMatrix) RETAIL(FUN_002843a8);
    u32 AddAxisPlanes(PlaneSet* space, Vector4* planes, Vector4* differences, s32 count, const Vector4* axes, s32 axisCount)
        RETAIL(FUN_002840d8);
    struct VertexDifferences
    {
        const Matrix4x4* matrix;
        const Vector4* vertices;
        u32 count;
        const Matrix4x4* otherMatrix;
        const Vector4* otherVertices;
        u32 otherCount;
        Vector4* differences;
        Vector4* moved;
    };
    void MakeVertexDifferences(const VertexDifferences* request) RETAIL(FUN_0029345c);
    void GroupPoints(Vector4* points, s32 groups) RETAIL(FUN_00293540);
    void GroupsRange(const Vector4* groups, s32 count, const Vector4* axis, f32* range) RETAIL(FUN_0029359c);
    void SixteenGroupsRange(const Vector4* groups, const Vector4* axis, f32* range) RETAIL(FUN_00293624);
    u32 HullsContact(const CollisionHull* hull, const Matrix4x4* matrix, const CollisionHull* other, const Matrix4x4* otherMatrix,
                     Vector4* push, Vector4* point) RETAIL(FUN_00282fd0);
    u32 TriangleHullContact(const CollisionHit* triangle, const CollisionHull* hull, const Matrix4x4* matrix, Vector4* push,
                            Vector4* point) RETAIL(FUN_00283470);
    void NearestPointOfSegment(const Vector4* lineStart, const Vector4* lineEnd, const Vector4* start, const Vector4* end,
                               Vector4* out) RETAIL(FUN_00283e98);
    s32 QueryChunkInstances(ChunkData* chunk, const Box* box, u32 mask, InstanceQuery* query) RETAIL(FUN_001ed750);
    void LoadTriangleHullSupport(const CollisionHit* triangle, const Vector4* hullVertices) RETAIL(FUN_002936d8);
    void TriangleHullSupportRange(const Vector4* axis, f32* range) RETAIL(FUN_002938bc);

    s32 HullHullAxes(const CollisionHull* hull, const Matrix4x4* matrix, const CollisionHull* other, const Matrix4x4* otherMatrix,
                     Vector4* axes) RETAIL(FUN_002829a0);
    s32 TriangleHullAxes(const CollisionHit* triangle, const CollisionHull* hull, const Matrix4x4* matrix, Vector4* axes)
        RETAIL(FUN_00282c30);
}

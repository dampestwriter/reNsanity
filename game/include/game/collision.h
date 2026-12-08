#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/archive.h"
#include "game/math.h"
#include "game/reference.h"

struct ChunkData;
struct CollisionHull;
struct CollisionSurface;
struct InstanceContext;

struct CollisionData
{
    u32 version;
    s32 nodeCount;
    s32 groupCount;
    s32 triangleCount;
    s32 vertexCount;
    s32 nodesHandle;
    s32 groupsHandle;
    s32 trianglesHandle;
    s32 verticesHandle;
    u8 queued;
};
CHECK_SIZE(CollisionData, 0x28);

constexpr u32 CollisionHeaderSize = offsetof(CollisionData, nodesHandle);

struct CollisionNode
{
    f32 min[3];
    s32 firstChild;
    f32 max[3];
    s32 secondChild;

    const Box* Bounds() const
    {
        return reinterpret_cast<const Box*>(this);
    }
};
CHECK_SIZE(CollisionNode, 0x20);

struct CollisionGroup
{
    s32 count;
    u32 firstTriangle;
};

union CollisionTriangle
{
    u64 value;
    struct
    {
        u64 firstVertex : 18;
        u64 secondVertex : 18;
        u64 thirdVertex : 18;
        u64 surface : 10;
    };
};
CHECK_SIZE(CollisionTriangle, 8);

struct CollisionHit
{
    Vector4 vertices[3];
    u16 surface;
    u16 unused32;
};
CHECK_OFFSET(CollisionHit, surface, 0x30);
CHECK_SIZE(CollisionHit, 0x40);

struct CollisionHitBlock
{
    static constexpr s32 CapacityShift = 3;
    static constexpr s32 Capacity = 1 << CapacityShift;

    CollisionHitBlock* next;
    CollisionHit hits[Capacity];
};
CHECK_OFFSET(CollisionHitBlock, hits, 0x10);
CHECK_SIZE(CollisionHitBlock, 0x210);

struct CollisionCache
{
    static constexpr u16 NotIterated = 0xFFFF;

    ReferencedObject* owner;
    u8 unused04[0x10 - 0x4];
    Box box;
    f32 margin;
    u32 surfaceMask;
    s16 count;
    u16 index;
    CollisionHitBlock* currentBlock;
    CollisionHitBlock* firstBlock;
};
CHECK_OFFSET(CollisionCache, box, 0x10);
CHECK_OFFSET(CollisionCache, firstBlock, 0x40);
CHECK_SIZE(CollisionCache, 0x50);

struct RayCastResult
{
    f32 distance;
    Vector4* position;
    CollisionHit* triangle;
};

struct RayCast
{
    const Vector4* vertices;
    const CollisionNode* nodes;
    const CollisionGroup* groups;
    const CollisionTriangle* triangles;
    const Vector4* start;
    const Vector4* end;
    u32 surfaceMask;
    u8 unused1C[4];
    RayCastResult result;
};
CHECK_OFFSET(RayCast, result, 0x20);

struct FastRayCast
{
    Vector4 nearest;
    Vector4 start;
    Vector4 end;
    const Vector4* vertices;
    const CollisionNode* nodes;
    const CollisionGroup* groups;
    const CollisionTriangle* triangles;
    u32 surfaceMask;
};
CHECK_OFFSET(FastRayCast, surfaceMask, 0x40);

union InstanceQueryBits
{
    static constexpr u32 AllWanted = 0x2;

    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 allWanted : 1;
        u32 unused2 : 30;
    };
};
CHECK_SIZE(InstanceQueryBits, 4);

struct InstanceQuery
{
    void** results;
    u16 count;
    u16 most;
    f32 distance;
    InstanceQueryBits bits;
    u32 wantedFlags;
    u32 unwantedFlags;
    void* skipped[2];
    void* instance;
};
CHECK_OFFSET(InstanceQuery, instance, 0x20);

enum SurfaceContactKind : u32
{
    ContactImpact = 0,
    ContactStep1 = 1,
    ContactStep2 = 2,
    ContactLand = 3,
    ContactHardImpact = 4,
    ContactScrape = 5,
};
constexpr u16 NoSurfaceEffect = 0xFFFF;

constexpr f32 NoHitDistance = Infinite;

class CollisionSectionReader : public SectionReader
{
public:
    u8 closesFile;
    s32 offset;
    CollisionData* collision;

    void Destroy(u32 flags) RETAIL(FUN_00282508);
    void Read(u8* header, u32 size, ReaderStack* readers) RETAIL(LoadCollisionData);
};
CHECK_SIZE(CollisionSectionReader, 0x10);

extern "C"
{
    extern const GccVTableEntry g_CollisionSectionReaderVTable[] RETAIL(CollisionDataSectionReader_Methods);
    extern s32 g_CollisionLeafCount RETAIL(D_0030A20C);

    CollisionData* ConstructCollisionData(CollisionData* collision) RETAIL(FUN_002823c8);
    void DestroyCollisionData(CollisionData* collision, u32 destroyFlags) RETAIL(FUN_0027f0c0);
    void ReadCollisionData(CollisionData* collision, u32 closesFile, s32 offset, const u8* header) RETAIL(FUN_0027f190);
    void QueueCollisionSection(CollisionData** holder, s32 offset) RETAIL(FUN_00282580);
    CollisionData** ConstructCollisionHolder(CollisionData** holder, CollisionData* collision) RETAIL(FUN_00282568);
    void* ConstructCollisionScratch(void* scratch) RETAIL(FUN_00282628);
    void DestroyCollisionScratch(void* scratch, u32 destroyFlags) RETAIL(FUN_00282630);

    void QueryCollisionBox(CollisionData* collision, const Box* box) RETAIL(FUN_0027f310);
    void QueryCollisionNode(CollisionData* collision, s32 node, const CollisionNode* nodes, const Box* box) RETAIL(FUN_00282408);
    CollisionSurface* GetCollisionSurface(const CollisionTriangle* triangle);
    CollisionSurface* GetTriangleSurface(const CollisionHit* hit);
    void GetCollisionTriangleWithCoordinates(CollisionHit* hit, const CollisionTriangle* triangle, const Vector4* vertices);
    void TransformCollisionHit(CollisionHit* hit, const Matrix4x4* matrix) RETAIL(FUN_002826a8);
    void MakeCollisionHit(CollisionHit* hit, const Vector4* first, const Vector4* second, const Vector4* third)
        RETAIL(FUN_00282708);

    CollisionSurface* ConstructCollisionSurface(CollisionSurface* surface) RETAIL(InitCollisionSurface);
    void InitCollisionStatics(u32 initialise, u32 priority) RETAIL(FUN_00281ff0);
    void ConstructCollisionModule() RETAIL(FUN_00282980);

    void AccelerateOnSurface(CollisionSurface* surface, f32 seconds, Vector4* velocity, const Vector4* wanted,
                             const Vector4* normal) RETAIL_N32(FUN_0027eb40);
    u32 HullOverlaps(ChunkData* chunk, const CollisionHull* hull, const Vector4* position, u32 unused, u32 instanceMask,
                     ReferencedObject* const* leftOut, s32 leftOutCount, InstanceContext** touched, s32 mostTouched,
                     s32* touchedCount, Vector4* away) RETAIL(FUN_002814b8);
    u32 CastHullDown(f32 distance, ChunkData* chunk, const CollisionHull* hull, const Vector4* from, u32 unused,
                     u32 instanceMask, Vector4* found, InstanceContext* const* leftOut, s32 leftOutCount)
        RETAIL_N32(FUN_002816f8);

    u32 GetSurfaceParticle(const CollisionSurface* surface, u32 kind);
    u32 GetSurfaceSoundId(const CollisionSurface* surface, u32 kind) RETAIL(func_002821B8);
    u32 GetSurfaceSound(const CollisionSurface* surface, u32 kind, f32* volume);

    u32 BoxesOverlap(const Box* box, const Box* other) RETAIL(FUN_001f8db0);
    f32 RayPlaneIntersection(const Vector4* plane, const Vector4* start, const Vector4* end, Vector4* point) RETAIL(FUN_001fcb08);
    void PlaneFromNormal(Vector4* plane, const Vector4* normal, const Vector4* point) RETAIL(FUN_0018d908);
    u32 PlaneThroughEdge(Vector4* plane, const Vector4* from, const Vector4* to, const Vector4* direction) RETAIL(FUN_001867e0);
    u32 PlaneThroughTriangle(Vector4* plane, const Vector4* first, const Vector4* second, const Vector4* third)
        RETAIL(FUN_0018d830);
    void StartTriangleEdgeTests(const Vector4* start, const Vector4* end, const CollisionHit* triangle, f32* values)
        RETAIL(FUN_00293340);
    void FinishTriangleEdgeTests(f32* values) RETAIL(FUN_002933e4);
    f32 CheckTriangleIntersection(const CollisionHit* triangle, const Vector4* start, const Vector4* end, Vector4* point);
    u32 CheckRayIsInsideVolume(const CollisionNode* node, const Vector4* start, const Vector4* end, Vector4* entry, f32* share);
    void CheckCollisionRayCast(CollisionData* collision, s32 node, RayCast* cast, RayCastResult* result);
    void CheckCollisionRayCastFast(CollisionData* collision, s32 node, FastRayCast* cast);
    void TriangleBounds(Box* box, const Vector4* first, const Vector4* second, const Vector4* third) RETAIL(FUN_00201b90);
    void TriangleBox(Box* box, const Vector4* first, const Vector4* second, const Vector4* third) RETAIL(FUN_001fff90);
    void BoxCorners(const Box* box, Vector4* corners, const Matrix4x4* matrix) RETAIL(FUN_001fa308);
    u32 PlaneCrossesBox(const Box* box, const Vector4* plane) RETAIL(FUN_001f8f98);
    u32 BoxInFrontOfPlane(const Box* box, const Vector4* plane) RETAIL(FUN_001f9060);
    u32 TriangleTouchesBox(const Vector4* first, const Vector4* second, const Vector4* third, const Box* box) RETAIL(FUN_00280e20);
    u32 SphereTouchesTriangle(f32 radius, const CollisionHit* triangle, const Vector4* centre, Vector4* out)
        RETAIL_N32(FUN_002801d8);
    u32 EllipsoidTouchesTriangle(f32 radiusX, f32 radiusY, f32 radiusZ, const CollisionHit* triangle, const Matrix4x4* matrix,
                                 Vector4* out) RETAIL_N32(FUN_00280ab0);
    s32 GatherBoxTriangles(CollisionData* collision, const Box* box, u32 surfaceMask, CollisionHit* triangles, s32 most)
        RETAIL(FUN_0027f3f8);
    s32 GatherBoxTrianglePointers(CollisionData* collision, const Box* box, u32 surfaceMask, const CollisionTriangle** triangles,
                                  s32 most) RETAIL(FUN_0027f648);
    s32 ChunkBoxTriangles(ChunkData* chunk, const Box* box, u32 surfaceMask, CollisionHit* triangles, s32 most)
        RETAIL(FUN_002828b8);
    s32 ChunkBoxTrianglePointers(ChunkData* chunk, const Box* box, u32 surfaceMask, const CollisionTriangle** triangles, s32 most)
        RETAIL(FUN_002828f0);
    const Vector4* ChunkCollisionVertices(ChunkData* chunk) RETAIL(FUN_00282928);
    u32 BoxInsideBox(const Box* box, const Box* outer) RETAIL(FUN_001f8e58);
    void GrowBox(f32 margin, Box* box) RETAIL_N32(FUN_00200088);
    void GrowBoxByVector(Box* box, const Vector4* vector) RETAIL(FUN_001fffb0);
    void GrowBoxByPoint(Box* box, const Vector4* point) RETAIL(FUN_001ffe08);
    void MergeBox(Box* into, const Box* box) RETAIL(MergeBBox);
    void ResetBox(Box* box) RETAIL(CreateDefaultBBox);
    void TransformBox(Box* box, const Matrix4x4* matrix) RETAIL(CreateBBoxFromModelMatrix);
    u32 SphereBoxPush(f32 radius, const Box* box, const Vector4* centre, Vector4* push) RETAIL_N32(FUN_001f9118);
    f32 GetBoxReach(const Box* box) RETAIL(GetMaxCoordDistInBB);
    u32 BoxContainsRegion(const Box* box, const Vector4* min, const Vector4* max) RETAIL(FUN_002000e0);
    f32 ChunkInstancesRayCast(ChunkData* chunk, const Vector4* segment, u32 kinds, InstanceQuery* hit, u32 hitFace)
        RETAIL(FUN_001f1ed0);
    f32 InstanceCellsRayCast(struct InstanceContext** cells, const Vector4* segment, u32 kinds, InstanceQuery* hit, u32 hitFace)
        RETAIL(FUN_001e98f8);
    void InstanceCellsInSphere(struct InstanceContext** cells, const Vector4* sphere, u32 kinds, InstanceQuery* query,
                               u32 boxTest) RETAIL(FUN_001e9678);
    void InstanceCellsInCylinder(f32 height, struct InstanceContext** cells, const Vector4* base, u32 kinds, InstanceQuery* query)
        RETAIL_N32(FUN_001e97a8);
    u32 ChunkInstancesInSphere(ChunkData* chunk, const Vector4* sphere, u32 kinds, InstanceQuery* query, u32 boxTest)
        RETAIL(FUN_001f1f08);
    u32 ChunkInstancesInCylinder(f32 height, ChunkData* chunk, const Vector4* base, u32 kinds, InstanceQuery* query)
        RETAIL_N32(FUN_001f2080);
    u32 ChunkInstancesInHull(ChunkData* chunk, struct CollisionHull* hull, const Matrix4x4* matrix, u32 kinds,
                             InstanceQuery* query, u32 byPlace) RETAIL(FUN_001f1f58);
    u32 InstancesInDamageHull(struct InstanceContext* instance, u32 hull, u32 kinds, InstanceQuery* query) RETAIL(FUN_001415c8);
    extern struct CollisionHull g_DamageHulls[] RETAIL(D_0030BB00);
    u32 SegmentHitsInstances(ChunkData* chunk, const Vector4* start, const Vector4* end, InstanceQuery* hit, u32 kinds,
                             f32* share, Vector4* point, u32 hitFace) RETAIL(FUN_00282770);
    u32 SegmentHitsAnything(ChunkData* chunk, const Vector4* start, const Vector4* end, u32 surfaceMask, InstanceQuery* hit,
                            u32 instanceMask, f32* share, Vector4* point, CollisionHit* triangle) RETAIL(FUN_00281c60);
    void TriangleNormal(const CollisionHit* hit, Vector4* normal) RETAIL(FUN_0013e4f8);
    CollisionHit* FirstCollisionHit(CollisionCache* cache) RETAIL(FUN_00293298);
    CollisionHit* NextCollisionHit(CollisionCache* cache) RETAIL(FUN_002932c0);
    u32 TriangleListRayCast(CollisionCache* cache, const Vector4* start, const Vector4* end, f32* distance, Vector4* point,
                            CollisionHit* triangle) RETAIL(FUN_00293140);
    void FreeCollisionCacheBlocks(CollisionCache* cache) RETAIL(FUN_00292fb8);
    void SkipInQuery(InstanceQuery* query, ReferencedObject* object) RETAIL(FUN_001f0458);
    u32 QueryTakes(const InstanceQuery* query, const struct InstanceContext* instance, u32 kinds) RETAIL(FUN_001ea978);
    u32 QueryAdd(InstanceQuery* query, struct InstanceContext* instance) RETAIL(FUN_001f0478);
    u16 QueryCellList(InstanceQuery* query, struct InstanceContext* first, u32 kinds) RETAIL(FUN_001f05b8);
    CollisionCache* ConstructCollisionCache(CollisionCache* cache, ReferencedObject* owner, u32 surfaceMask) RETAIL(FUN_00292f28);
    void DestroyCollisionCache(CollisionCache* cache, u32 destroyFlags) RETAIL(FUN_00292f70);
    void MakeCollisionCacheBlocks(CollisionCache* cache, s32 count) RETAIL(FUN_00290c58);
    u32 RefreshCollisionCache(CollisionCache* cache, const Box* box) RETAIL(FUN_00293048);
    u32 SegmentHitsTrianglesOrInstances(ChunkData* chunk, CollisionCache* cache, const Vector4* start, const Vector4* end,
                                        InstanceQuery* hit, u32 instanceMask, f32* share, Vector4* point, CollisionHit* triangle)
        RETAIL(FUN_002818e8);
    u32 LineOfSight(ChunkData* chunk, const Vector4* from, Vector4* way, u32 surfaceMask, InstanceQuery* hit, u32 instanceMask)
        RETAIL(FUN_002811b0);
    u32 RayCrossesBox(const CollisionNode* node, const Vector4* start, const Vector4* end) RETAIL(FUN_001f97e8);
    extern u32 g_SolidKinds RETAIL(D_0030A118);
    extern u32 g_CoverKinds RETAIL(D_0030A104);
    u32 CheckCollision(CollisionData* collision, const Vector4* start, const Vector4* end, u32 surfaceMask, f32* distance,
                       Vector4* position, CollisionHit* triangle);
    u32 GetCollisionCheck(ChunkData* chunk, const Vector4* start, const Vector4* end, u32 surfaceMask, f32* distance,
                          Vector4* position, CollisionHit* triangle);
}

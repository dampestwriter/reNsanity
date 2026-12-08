#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/archive.h"
#include "game/math.h"
#include "game/pools.h"

class Stream;
struct ChunkData;
struct ChunkList;
struct ChunkLinkData;
struct InstanceContext;
struct InstanceQuery;
struct ObjectPlace;
struct RenderView;
struct RigidModel;
struct Lod;
struct BoundingVolume;
struct CollisionHull;
struct ReaderStack;
struct ObjectCollision;

struct alignas(16) ChunkView
{
    enum Visibility : u32
    {
        OutOfView = 0,
        InView = 1,
        PartlyInView = 2,
    };

    enum Slot : u32
    {
        SlotTestBox = 2,
        SlotTestBoxAt = 3,
        SlotLoad = 10,
        SlotLoadModel = 11,
        SlotTestCell = 12,
    };

    enum MatrixIndex : u32
    {
        CameraMatrix = 0,
        ToScreenMatrix = 1,
        DrawMatrix = 2,
        DrawInverseMatrix = 3,
    };

    Matrix4x4 toClip;
    Matrix4x4 clipped;
    Matrix4x4 toScreen;
    Vector4 clip;
    Vector4 origin;
    Vector4 camera;
    s32 distance;
    RenderView* view;
    u32 visibility;
    u32 lastVisibility;
    Matrix4x4* matrices;
    const GccVTableEntry* vtable;

    static ChunkView* Construct(ChunkView* view) RETAIL(FUN_001f62f0);
    static ChunkView* ConstructFor(ChunkView* view, RenderView* renderView) RETAIL(FUN_001f6330);
    void Destroy(u32 flags) RETAIL(FUN_001f6368);
    void UseRendererView() RETAIL(FUN_001f6398);
    void Reset() RETAIL(FUN_001f63b0);
    void TakeViewMatrix() RETAIL(FUN_001f66a8);

    void TestBox(const Box* box) RETAIL(FUN_001f65e0);
    void TestBoxAt(const Box* box, const Matrix4x4* matrix) RETAIL(FUN_001f6640);
    void TestPoint(const Vector4* point) RETAIL(FUN_001f5520);
    const Matrix4x4* ChunkMatrix(const Matrix4x4* matrix) RETAIL(FUN_001f5888);
    u32 IsLinked() RETAIL(FUN_001f5890);
    u32 Unused7() RETAIL(FUN_001f58a0);
    u32 Unused8() RETAIL(FUN_001f58a8);
    u32 Faces(const Vector4* direction) RETAIL(FUN_001f58b0);
    void Load() RETAIL(FUN_001f55e0);
    void LoadModel(const Matrix4x4* model) RETAIL(FUN_001f6700);
    void TestCell(const struct SceneryCell* cell) RETAIL(FUN_001f6720);

    u32 CellResult() RETAIL(FUN_001f6740);
    u32 MeshResult() RETAIL(FUN_001f67b8);
    u32 InstanceResult() RETAIL(FUN_001f6838);
    void DrawnModelResult() RETAIL(FUN_001f66d8);
    void TestBoxOnVu0(const Box* box, const Matrix4x4* matrix) RETAIL(FUN_001f6778);

    void VirtualTestBox(const Box* box)
    {
        CallVirtual<void>(this, vtable, SlotTestBox, box);
    }

    void VirtualLoad()
    {
        CallVirtual<void>(this, vtable, SlotLoad);
    }

    void VirtualLoadModel(const Matrix4x4* model)
    {
        CallVirtual<void>(this, vtable, SlotLoadModel, model);
    }

    void VirtualTestCell(const struct SceneryCell* cell)
    {
        CallVirtual<void>(this, vtable, SlotTestCell, cell);
    }
};
CHECK_OFFSET(ChunkView, clip, 0xC0);
CHECK_OFFSET(ChunkView, distance, 0xF0);
CHECK_OFFSET(ChunkView, vtable, 0x104);
CHECK_SIZE(ChunkView, 0x110);

struct LinkedChunkView : ChunkView
{
    Matrix4x4 link;

    static LinkedChunkView* Construct(LinkedChunkView* view, const Matrix4x4* chunkMatrix, const Matrix4x4* objectMatrix)
        RETAIL(FUN_001f5748);
    void Destroy(u32 flags) RETAIL(FUN_001f6430);
    void TestBox(const Box* box) RETAIL(FUN_001f64a0);
    void TestBoxAt(const Box* box, const Matrix4x4* matrix) RETAIL(FUN_001f64c0);
    void TestPoint(const Vector4* point) RETAIL(FUN_001f6510);
    Matrix4x4* ChunkMatrix(const Matrix4x4* matrix) RETAIL(FUN_001f6460);
    u32 IsLinked() RETAIL(FUN_001f6498);
    u32 Faces(const Vector4* direction) RETAIL(FUN_001f6548);
};
CHECK_SIZE(LinkedChunkView, 0x150);

struct SceneryMeshes
{
    static constexpr s32 TypeId = 0x1613;
    static constexpr s32 NoTypeId = 3;

    u16 meshCount;
    u16 lodCount;
    Box* boxes;
    void** items;
    Matrix4x4* matrices;

    static SceneryMeshes* Construct(SceneryMeshes* meshes, s16 meshCount, s16 lodCount) RETAIL(FUN_001f3320);
    static SceneryMeshes* ConstructRead(SceneryMeshes* meshes, Stream* stream) RETAIL(FUN_001f33d8);
    void Destroy(u32 flags) RETAIL(FUN_001f3408);
    void Read(Stream* stream) RETAIL(FUN_001f34a8);
    void ReadItems(Stream* stream) RETAIL(FUN_001e9f48);
    void Release() RETAIL(FUN_001efd08);
    void SetMesh(RigidModel* mesh, s32 index) RETAIL(FUN_001efcd0);
    void SetLod(Lod* lod, s32 index) RETAIL(FUN_001efce8);
    void SetMatrix(const ObjectPlace* place, s32 index) RETAIL(FUN_001f3478);
    void SetBox(f32 extra, const Box* box, s32 index) RETAIL_N32(FUN_001e9e90);
    u32 Draw(ChunkView* view) RETAIL(RenderDynamicScenery_);
    u32 DrawCulled(ChunkView* view) RETAIL(FUN_001ee8c0);
};
CHECK_SIZE(SceneryMeshes, 0x10);

struct InstanceCollector
{
    enum Pool : u32
    {
        WhollyInsidePool = 0,
        PartlyInsidePool = 1,
        PoolCount = 2,
    };

    static constexpr u32 BothPools = 1 << WhollyInsidePool | 1 << PartlyInsidePool;

    ItemPools<InstanceContext*> instances;
    ItemPools<SceneryCell*> cells;
    u32 wantedFlags;
    u32 unwantedFlags;
    u32 unused18;
};
CHECK_SIZE(InstanceCollector, 0x1C);

struct alignas(16) SceneryCell
{
    static constexpr u32 TypeId = 0x1612;

    enum Slot : u32
    {
        SlotDestroy = 1,
        SlotRelease = 2,
        SlotRender = 3,
        SlotCollectInstances = 4,
        SlotCollectCells = 6,
        SlotFindCell = 7,
        SlotSetChunk = 9,
        SlotCollectVisible = 10,
        SlotDrawContents = 11,
        SlotDrawContentsCulled = 12,
        SlotReleaseMeshes = 13,
        SlotCollect = 14,
        SlotCellOf = 15,
        SlotHasInstances = 21,
        SlotSleepInstances = 22,
        SlotReleaseInstances = 23,
        SlotRead = 25,
        SlotAddInstanceAt = 26,
        SlotSetItemAt = 27,
        SlotCellAt = 28,
        SlotMakeChild = 30,
        SlotSetLight = 31,
        SlotChildCount = 32,
        SlotChildren = 33,
        SlotOtherChildren = 34,
    };

    Vector4 min;
    Vector4 max;
    InstanceContext* instances;
    InstanceContext* dynamicInstances;
    SceneryCell* parent;
    SceneryMeshes* meshes;
    ChunkData* chunk;
    u8 lights[0x10];
    const GccVTableEntry* vtable;

    void ConstructBase();
    void Destroy(u32 flags) RETAIL(FUN_001ef660);
    void Release(u32 instances, u32 queue) RETAIL(FUN_001efb40);
    u32 Render(s32 visibility, ChunkView* view, ChunkData* chunk) RETAIL(FUN_001ef920);
    void CollectInstances(s32 visibility, InstanceCollector* collector, u32 kinds, ChunkView* view) RETAIL(FUN_001ef730);
    void CollectCells(InstanceCollector* collector) RETAIL(FUN_001ef6d8);
    SceneryCell* FindCell() RETAIL(FUN_001ef2b8);
    void SetChunk(ChunkData* chunk) RETAIL(FUN_001ef2c0);
    u32 CollectVisible(BoundingVolume* volume, InstanceCollector* collector) RETAIL(FUN_001ef2e0);
    u32 DrawContents(ChunkView* view) RETAIL(FUN_001ef7e0);
    u32 DrawContentsCulled(ChunkView* view) RETAIL(FUN_001ef880);
    void ReleaseMeshes(u32 keep) RETAIL(FUN_001efae8);
    u32 Collect() RETAIL(FUN_001ef300);
    u32 CellOf() RETAIL(FUN_001ef308);
    u32 CellOfBox() RETAIL(FUN_001ef310);
    f32 Unused17() RETAIL(FUN_001ef318);
    s32 Depth() RETAIL(FUN_001ef328);
    u16 QueryInstances(InstanceQuery* query) RETAIL(FUN_001ef5f0);
    u32 HasInstances() RETAIL(FUN_001ef338);
    void SleepInstances(const u32* filter) RETAIL(FUN_001e9d60);
    void ReleaseInstances(const u32* filter) RETAIL(FUN_001e9df8);
    u32 Type() RETAIL(FUN_001ef348);
    void Read(Stream* stream) RETAIL(ReadSceneryBase);
    SceneryCell* AddInstanceAt(const s16* path, InstanceContext* instance) RETAIL(FUN_001ef9d8);
    SceneryCell* SetItemAt(const s16* path, RigidModel* mesh, Lod* lod, u32 unused4, s32 index) RETAIL(FUN_001efa08);
    SceneryCell* CellAt() RETAIL(FUN_001efae0);
    SceneryCell* Parent() RETAIL(FUN_001ef350);
    void SetLight() RETAIL(FUN_001ef358);

    void AddInstance(InstanceContext* instance) RETAIL(FUN_001efc88);
    void SetChunkField(ChunkData* chunk) RETAIL(FUN_001ef330);
    u32 CollectVisibleCells(BoundingVolume* volume, InstanceCollector* collector) RETAIL(FUN_001efa60);

    void VirtualDestroy(u32 flags)
    {
        CallVirtual<void>(this, vtable, SlotDestroy, flags);
    }

    void VirtualRelease(u32 instances, u32 queue)
    {
        CallVirtual<void>(this, vtable, SlotRelease, instances, queue);
    }

    u32 VirtualRender(s32 visibility, ChunkView* view, ChunkData* chunk)
    {
        return CallVirtual<u32>(this, vtable, SlotRender, visibility, view, chunk);
    }
};
CHECK_OFFSET(SceneryCell, instances, 0x20);
CHECK_OFFSET(SceneryCell, lights, 0x34);
CHECK_OFFSET(SceneryCell, vtable, 0x44);
CHECK_SIZE(SceneryCell, 0x50);

struct SceneryLeaf : SceneryCell
{
    static constexpr u32 TypeId = 0x1605;

    static SceneryLeaf* Construct(SceneryLeaf* leaf) RETAIL(FUN_001eff30);
    void Destroy(u32 flags) RETAIL(FUN_001effb8);
    u32 IsLeaf() RETAIL(FUN_001efdd0);
    void RemoveChild() RETAIL(FUN_001eff18);
    u32 DrawContents(ChunkView* view) RETAIL(FUN_001efdd8);
    u32 DrawContentsCulled(ChunkView* view) RETAIL(FUN_001efe78);
    u32 IsEmpty() RETAIL(FUN_001f0030);
    u32 Type() RETAIL(FUN_001efdc8);
    SceneryCell* SetItemAt(const s16* path, RigidModel* mesh, Lod* lod, u32 unused4, s32 index, u32 unused6, u32 set)
        RETAIL(FUN_001f0058);
    SceneryCell* MakeChild() RETAIL(FUN_001eff20);
};

struct SceneryTree : SceneryCell
{
    s32 depth;

    static SceneryTree* Construct(SceneryTree* tree) RETAIL(FUN_001f3658);
    static SceneryTree* ConstructBox(SceneryTree* tree, const Vector4* middle, const Vector4* halfSize, SceneryCell* parent,
                                     s32 depth) RETAIL(FUN_001f3540);
    void Destroy(u32 flags) RETAIL(FUN_001f3750);
    u32 Render(s32 visibility, ChunkView* view, ChunkData* chunk) RETAIL(RenderScenery_);
    void CollectInstances(s32 visibility, InstanceCollector* collector, u32 kinds, ChunkView* view) RETAIL(FUN_001eee88);
    u32 IsLeaf() RETAIL(FUN_001f0688);
    void CollectCells(InstanceCollector* collector) RETAIL(FUN_001f37c8);
    void SetChunk(ChunkData* chunk) RETAIL(FUN_001f39a8);
    void CollectVisible(BoundingVolume* volume, InstanceCollector* collector) RETAIL(FUN_001f3890);
    void ReleaseMeshes(u32 keep) RETAIL(FUN_001f3e00);
    s32 Depth() RETAIL(FUN_001f0690);
    u32 HasInstances() RETAIL(FUN_001f3a50);
    SceneryCell* AddInstanceAt(const s16* path, InstanceContext* instance, u32 unused) RETAIL(FUN_001f3b18);
    SceneryCell* SetItemAt(const s16* path, RigidModel* mesh, Lod* lod, u32 unused4, s32 index, u32 unused6, u32 set)
        RETAIL(FUN_001f3c20);
    SceneryCell* CellAt(const s16* path, u32 make) RETAIL(FUN_001f3d30);
    void SetLight(u32 bit) RETAIL(FUN_001f3ed8);
    s32 ChildCount() RETAIL(FUN_001f0670);
    SceneryCell** Children() RETAIL(FUN_001f0678);
    SceneryCell** OtherChildren() RETAIL(FUN_001f0680);
    void ClearChildren() RETAIL(FUN_001f36d0);

    s32 VirtualChildCount()
    {
        return CallVirtual<s32>(this, vtable, SlotChildCount);
    }

    SceneryCell** VirtualChildren()
    {
        return CallVirtual<SceneryCell**>(this, vtable, SlotChildren);
    }

    SceneryCell** VirtualOtherChildren()
    {
        return CallVirtual<SceneryCell**>(this, vtable, SlotOtherChildren);
    }
};
CHECK_OFFSET(SceneryTree, depth, 0x50);
CHECK_SIZE(SceneryTree, 0x60);

struct SceneryNode : SceneryTree
{
    static constexpr u32 TypeId = 0x1600;
    static constexpr u32 Octants = 8;

    alignas(16) SceneryCell* children[Octants];

    static SceneryNode* Construct(SceneryNode* node) RETAIL(FUN_001f1028);
    void Destroy(u32 flags) RETAIL(FUN_001f1068);
    void Release(u32 instances, u32 queue) RETAIL(FUN_001ec250);
    SceneryCell* FindCell(const Vector4* min, const Vector4* max, s32 depth) RETAIL(FUN_001ebbf8);
    void RemoveChild(SceneryCell* child) RETAIL(FUN_001f1140);
    u32 IsEmpty() RETAIL(FUN_001f10f8);
    void SleepInstances(const u32* filter) RETAIL(FUN_001f11b0);
    void ReleaseInstances(const u32* filter) RETAIL(FUN_001f1230);
    u32 Type() RETAIL(FUN_001f06b0);
    void Read(Stream* stream) RETAIL(ReadScenery_Type_0x1600);
    SceneryCell* MakeChild(u32 octant, s32 depth) RETAIL(FUN_001ebe00);
    void OctantOffset(f32* offset, u32 octant) RETAIL(FUN_001eeac0);
    s32 ChildCount() RETAIL(GetChildrenAmount);
    SceneryCell** Children() RETAIL(GetSceneryChildren);
    SceneryCell** OtherChildren() RETAIL(FUN_001f06a8);
};
CHECK_OFFSET(SceneryNode, children, 0x60);
CHECK_SIZE(SceneryNode, 0x80);

struct SceneryRoot : SceneryNode
{
    static constexpr u32 TypeId = 0x160A;

    u32 treeDepth;

    void Destroy(u32 flags) RETAIL(FUN_001f12c8);
    void Collect(u32 kinds, InstanceCollector* collector) RETAIL(FUN_001f13b8);
    SceneryCell* CellOf(InstanceContext* instance, const Matrix4x4* matrix) RETAIL(FUN_001ec3a0);
    SceneryCell* CellOfBox(const Vector4* min, const Vector4* max) RETAIL(FUN_001f1358);
    u32 Type() RETAIL(FUN_001f12b0);
    void Read(Stream* stream) RETAIL(ReadSceneryRoot);
};
CHECK_OFFSET(SceneryRoot, treeDepth, 0x80);
CHECK_SIZE(SceneryRoot, 0x90);

class SceneryCellReader : public SectionReader
{
public:
    Stream* stream;
    SceneryCell* cell;

    void Destroy(u32 flags) RETAIL(FUN_001ef220);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(LoadSceneryType);
};

class SceneryReleaseReader : public SectionReader
{
public:
    SceneryCell* cell;
    u8 instances;
    u8 queue;

    void Destroy(u32 flags) RETAIL(FUN_001ef250);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(FUN_001efc18);
};

class SceneryDestroyReader : public SectionReader
{
public:
    SceneryCell* cell;

    void Destroy(u32 flags) RETAIL(FUN_001ef280);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(FUN_001efc50);
};

enum InstanceFilterWord : u32
{
    FilterKinds = 0,
    FilterWantedFlags = 1,
    FilterUnwantedFlags = 2,
};

extern "C"
{
    extern const GccVTableEntry g_SceneryCellVTable[] RETAIL(SceneryBase_Methods);
    extern const GccVTableEntry g_SceneryLeafVTable[] RETAIL(SceneryLeaf_Methods);
    extern const GccVTableEntry g_SceneryTreeVTable[] RETAIL(SceneryType_0x1612_Methods);
    extern const GccVTableEntry g_SceneryNodeVTable[] RETAIL(SceneryNode_Methods);
    extern const GccVTableEntry g_SceneryRootVTable[] RETAIL(SceneryRoot_Methods);
    extern const GccVTableEntry g_ChunkViewVTable[] RETAIL(ChunkRenderingRelated__Methods);
    extern const GccVTableEntry g_LinkedChunkViewVTable[] RETAIL(ChunkRenderingRelated__Type0_Methods);
    extern Vector4 g_CullDirection RETAIL(D_003B49D0);

    void ReadScenery(ChunkData* chunk, Stream* stream) RETAIL(ReadScenery);
    void CellListAdd(InstanceContext** list, InstanceContext* instance) RETAIL(FUN_001f03a0);
    void CellListRemove(InstanceContext** list, InstanceContext* instance) RETAIL(FUN_001f03d0);
    void CellListRelease(InstanceContext** list) RETAIL(FUN_001f0400);
    InstanceContext** CellListConstruct(InstanceContext** list) RETAIL(FUN_001f0348);
    void CellListDestroy(InstanceContext** list, u32 flags) RETAIL(FUN_001f0358);

    u32 DrawCellInstances(InstanceContext** list, ChunkView* view) RETAIL(FUN_001ea530);
    u32 DrawCellInstancesCulled(InstanceContext** list, ChunkView* view) RETAIL(FUN_001ea720);
    void CollectCellInstancesAll(SceneryCell* cell, InstanceCollector* collector, u32 kinds) RETAIL(FUN_001e9a60);
    void CollectCellInstancesInView(SceneryCell* cell, InstanceCollector* collector, u32 kinds, ChunkView* view) RETAIL(FUN_001e9b08);
    InstanceCollector* InstanceCollectorConstruct(InstanceCollector* collector, u32 wantedFlags, u32 unwantedFlags,
                                                  u32 unused) RETAIL(FUN_001f2670);
    void InstanceCollectorDestroy(InstanceCollector* collector, u32 flags) RETAIL(FUN_001ee290);
    void InstanceCollectorClear(InstanceCollector* collector) RETAIL(FUN_001f2780);
    u32 InstanceCollectorFound(const InstanceCollector* collector) RETAIL(FUN_001f2f10);
    u32 CollectCellInstances(InstanceCollector* collector, u32 kinds) RETAIL(FUN_001ee390);
    u32 CollectChunksInstances(ChunkList* list, u32 kinds, InstanceCollector* collector) RETAIL(FUN_001f1750);
    void ChunkListMakeGlobalWhere(ChunkList* list, u32 way, const u32* filter) RETAIL(FUN_001f17c8);

    s32 CellLevel(const Box* box) RETAIL(FUN_001e93a0);
    s32 InstanceCell(InstanceContext* instance) RETAIL(FUN_001e9418);
    s32 CellsOfVolume(s32* cells, const BoundingVolume* volume) RETAIL(FUN_001e94e0);
    u16 CellListInSphere(InstanceQuery* query, InstanceContext* first, const Vector4* sphere, u32 kinds, u32 boxTest)
        RETAIL(FUN_001ea9d0);
    u16 CellListInCylinder(f32 height, InstanceQuery* query, InstanceContext* first, const Vector4* base, u32 kinds)
        RETAIL_N32(FUN_001eac90);
    u16 CellListInHull(InstanceQuery* query, InstanceContext* first, BoundingVolume* volume, const CollisionHull* hull,
                       const Matrix4x4* matrix, u32 kinds, u32 points) RETAIL(FUN_001eae50);
    f32 InstanceRayCast(InstanceQuery* query, const Box* box, const Vector4* segment, InstanceContext* instance, void* hit)
        RETAIL(FUN_001eb0b0);
    f32 CellListRayCast(InstanceQuery* query, InstanceContext* first, const Vector4* segment, u32 kinds, void* hit)
        RETAIL(FUN_001f04c8);
    s32 QueryChunkInstancesOfKinds(ChunkData* chunk, u32 kinds, InstanceQuery* query) RETAIL(FUN_001f1e40);
    void InitCellBases(s32 initialise, s32 priority) RETAIL(FUN_001ef018);
    void CellsStaticInit() RETAIL(FUN_001f4540);
    u32 CellHoldsBox(f32 margin, SceneryCell* cell, const Vector4* min, const Vector4* max) RETAIL_N32(FUN_001fa4b0);

    u32 SortIntoCells(ObjectCollision* collision, SceneryCell* root, InstanceContext** cells, InstanceContext* instance)
        RETAIL(FUN_001eb7b0);
    ChunkData* MoveToCell(ObjectCollision* collision, InstanceContext* instance, SceneryCell* cell) RETAIL(FUN_001f0ba8);
    u32 ChunkRemoveInstance(ChunkData* chunk, InstanceContext* instance) RETAIL(FUN_001ed838);
    u32 ChunkMakeGlobal(ChunkData* chunk, u32 checkState, u32 way, InstanceContext* instance) RETAIL(FUN_001f22d0);
    u32 ChunkMakeGlobalWhere(ChunkData* chunk, u32 checkState, u32 way, const u32* filter) RETAIL(FUN_001f2380);
    u32 LinkTakesInstance(const ChunkLinkData* link, InstanceContext* instance) RETAIL(FUN_001ea2d8);
    void ChunkSceneryRead(ChunkData* chunk) RETAIL(FUN_001f22a0);

    void TransformPlanes(Vector4* planes, const Matrix4x4* matrix) RETAIL(FUN_002015a8);
    void TransformPlaneOf(const Vector4* planes, s32 index, const Matrix4x4* matrix, Vector4* out) RETAIL(FUN_00201600);
    void FacePlaneTowards(Vector4* planes, s32 index, const Vector4* point) RETAIL(FUN_00201628);
    void PlaneOfCorners(Vector4* planes, s32 index, const Vector4* corners) RETAIL(FUN_00201698);

    void SetUpChunkView(Matrix4x4* matrices, ChunkView* view, const ObjectPlace* place) RETAIL(FUN_001e8f08);
    void SetUpLinkedChunkView(Matrix4x4* matrices, ChunkView* view, const ObjectPlace* place, const Vector4* portal)
        RETAIL(FUN_001e90a0);
    void DrawLinkedChunk(ChunkLinkData* link, ChunkView* view, const ObjectPlace* place, s32 depth) RETAIL(FUN_001ea3a8);
    void LinksVisibility(ChunkData* chunk, ChunkView* view) RETAIL(FUN_001ed188);
    void DrawChunk(ChunkData* chunk, ChunkView* view, const ObjectPlace* place, s32 depth, const Vector4* portal)
        RETAIL(FUN_001ed2e8);
    void DrawChunkShadows(ChunkData* chunk, s32 depth, const Matrix4x4* toCamera, const Matrix4x4* matrix) RETAIL(FUN_001ed468);
    void DrawScene(ChunkData* chunk, const ObjectPlace* place, RenderView* view) RETAIL(FUN_001f1968);
    void DrawShadows(ChunkData* chunk, const Matrix4x4* toCamera, const Matrix4x4* matrix) RETAIL(FUN_001f1a10);
    void DrawDeferredInstances(ChunkView* view) RETAIL(FUN_002016c8);
}

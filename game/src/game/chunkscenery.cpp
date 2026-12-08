#include "game/scenery.h"
#include "game/volumes.h"

#include "game/chunkdata.h"
#include "game/clock.h"
#include "game/collision.h"
#include "game/controllers.h"
#include "game/hull.h"
#include "game/instances.h"
#include "game/math.h"
#include "game/memory.h"
#include "game/objectcollision.h"
#include "game/objectnode.h"
#include "game/objects.h"
#include "game/physics.h"
#include "game/place.h"
#include "game/shadows.h"
#include "game/stream.h"
#include "game/string.h"
#include "game/view.h"
#include "platform/graphics.h"

EABI_EXPORT(FUN_001e97a8, InstanceCellsInCylinder);
EABI_EXPORT(FUN_001eac90, CellListInCylinder);

extern "C"
{
    extern const f32 g_CellSizes[4] RETAIL(D_002FBEB0);
    extern const f32 g_CellMargins[4] RETAIL(D_002FBEC0);
    extern const s32 g_CellRows[4] RETAIL(D_002FBED0);
    extern const s32 g_CellCounts[4] RETAIL(D_002FBEE0);
    extern const s32 g_CellMasks[4] RETAIL(D_002FBEF0);
    extern s32 g_CellBases[4] RETAIL(D_003B49C0);
    extern u32 g_CellsUnused RETAIL(D_0030A908);
    extern u8 g_ChangingChunk RETAIL(D_00309FF3);
    extern u8 g_DrawLinkedChunks RETAIL(D_00309FF2);
    extern s32 g_DeferredInViewCount RETAIL(D_0030ACA8);
    extern s32 g_DeferredClippedCount RETAIL(D_0030ACA4);
    extern s32 g_DeferredUnusedCount RETAIL(D_0030ACAC);
    extern InstanceContext** g_DeferredInView[256] RETAIL(D_003D8600);
    extern InstanceContext** g_DeferredClipped[256] RETAIL(D_003D8A00);
    extern const char g_NonAgentObject[] RETAIL(D_002FB610);
}

namespace
{
constexpr u32 CellCount = ChunkData::InstanceCells;
constexpr u32 LastCell = ChunkData::InstanceCells - 1;
constexpr u32 LevelCount = 3;
constexpr u32 CellPrevious = 0x148 + 1;
constexpr u32 CellNext = 0x14C + 1;
constexpr f32 CellMargin = Epsilon;
constexpr u32 ViewPlaneCount = 6;
constexpr u32 WallCorners = 4;
constexpr f32 WallReach = 2.0f;

void PushCell(InstanceContext** list, InstanceContext* instance)
{
    InstanceListPushFront(instance, reinterpret_cast<void**>(list), CellPrevious, CellNext);
}

void RemoveCell(InstanceContext** list, InstanceContext* instance)
{
    ListRemove(instance, reinterpret_cast<void**>(list), CellPrevious, CellNext);
}

bool Skipped(const InstanceQuery* query, const InstanceContext* instance)
{
    return query->skipped[0] == instance || query->skipped[1] == instance;
}

void Add(InstanceQuery* query, InstanceContext* instance)
{
    u16 count = query->count;
    if (count < query->most)
    {
        query->count = count + 1;
        query->results[count] = instance;
        return;
    }

    query->bits.unused0 = 1;
}

SceneryCell* RootOf(ChunkData* chunk)
{
    return chunk->scenery;
}

void CopyHit(CollisionHit* to, const CollisionHit* from)
{
    to->vertices[0] = from->vertices[0];
    to->vertices[1] = from->vertices[1];
    to->vertices[2] = from->vertices[2];
    to->surface = from->surface;
    to->unused32 = from->unused32;
}

SceneryCell* CellOfInstance(SceneryCell* root, InstanceContext* instance, const Matrix4x4* matrix)
{
    return CallVirtual<SceneryCell*>(root, root->vtable, SceneryCell::SlotCellOf, instance, matrix);
}

InstanceContext** MakeCells(ChunkData* chunk)
{
    if (chunk->instanceCells == nullptr)
    {
        auto* cells = static_cast<InstanceContext**>(MemoryAllocate(CellCount * sizeof(InstanceContext*)));
        for (s32 cell = LastCell; cell >= 0; cell--)
        {
            cells[cell] = nullptr;
        }

        chunk->instanceCells = cells;
    }

    return chunk->instanceCells;
}

void LeaveCells(InstanceContext* instance)
{
    ObjectCollision* collision = &instance->collision;
    SceneryCell* cell = collision->sceneryCell;
    if (cell != nullptr)
    {
        if (instance->flags.dynamicScenery)
        {
            CellListRemove(&cell->dynamicInstances, instance);
        }
        else
        {
            CellListRemove(&cell->instances, instance);
        }

        collision->sceneryCell = nullptr;
    }

    InstanceContext** cells = collision->cells;
    if (cells != nullptr && collision->cell != -1)
    {
        RemoveCell(&cells[collision->cell], instance);
        collision->cell = -1;
    }
}

u32 SphereBoxOverlaps(const Vector4* sphere, const Box* box)
{
    f32 radius = sphere->w;
    if (sphere->x + radius < box->min.x || box->max.x < sphere->x - radius)
    {
        return 0;
    }

    if (sphere->y + radius < box->min.y || box->max.y < sphere->y - radius)
    {
        return 0;
    }

    if (sphere->z + radius < box->min.z || box->max.z < sphere->z - radius)
    {
        return 0;
    }

    return 1;
}
}

extern "C"
{
s32 CellLevel(const Box* box)
{
    f32 size = __builtin_fmaxf(box->max.z - box->min.z, box->max.x - box->min.x);
    if (size < g_CellMargins[0])
    {
        return 0;
    }

    if (size < g_CellMargins[1])
    {
        return 1;
    }

    if (size < g_CellMargins[2])
    {
        return 2;
    }

    return 3;
}

s32 InstanceCell(InstanceContext* instance)
{
    ObjectPlace* place = instance->place;
    RotateAndTranslate(place);
    s32 level = CellLevel(&instance->collision.box);
    f32 size = g_CellSizes[level];
    s32 mask = g_CellMasks[level];
    s32 z = static_cast<s32>(place->matrix.m[3][2] / size);
    s32 x = static_cast<s32>(place->matrix.m[3][0] / size);
    return g_CellBases[level] + (x & mask) + (z & mask) * g_CellRows[level];
}

s32 CellsOfVolume(s32* cells, const BoundingVolume* volume)
{
    s32 count = 0;
    for (u32 level = 0; level < LevelCount; level++)
    {
        f32 margin = g_CellMargins[level];
        f32 size = g_CellSizes[level];
        s32 rows = g_CellRows[level];
        s32 lowX = static_cast<s32>((volume->min.x - margin) / size);
        s32 lowZ = static_cast<s32>((volume->min.z - margin) / size);
        s32 highX = static_cast<s32>((volume->max.x + margin) / size);
        s32 highZ = static_cast<s32>((volume->max.z + margin) / size);
        if (!(highX < lowX + rows - 1))
        {
            highX = lowX + rows - 1;
        }

        if (!(highZ < lowZ + rows - 1))
        {
            highZ = lowZ + rows - 1;
        }

        for (s32 x = lowX; x <= highX; x++)
        {
            s32 mask = g_CellMasks[level];
            s32 column = g_CellBases[level] + (x & mask);
            for (s32 z = lowZ; z <= highZ; z++)
            {
                count++;
                *cells++ = (z & mask) * g_CellRows[level] + column;
            }
        }
    }

    *cells = LastCell;
    return count + 1;
}

void InstanceCellsInSphere(InstanceContext** cells, const Vector4* sphere, u32 kinds, InstanceQuery* query, u32 boxTest)
{
    s32 list[CellCount];
    BoundingVolume volume;
    Vector4 high = *sphere;
    Vector4 low = *sphere;
    f32 radius = sphere->w;
    high.x = high.x + radius;
    low.x = low.x - radius;
    low.y = low.y - radius;
    low.z = low.z - radius;
    high.y = high.y + radius;
    volume.vtable = g_BoxVolumeVTable;
    high.z = high.z + radius;
    SetBoundingVolume(&volume, &low, &high);
    s32 count = CellsOfVolume(list, &volume);
    InstanceContext** lists = cells;
    for (s32 index = 0; index < count; index++)
    {
        CellListInSphere(query, lists[list[index]], sphere, kinds, boxTest);
    }

    volume.vtable = g_VolumeVTable;
}

void InstanceCellsInCylinder(f32 height, InstanceContext** cells, const Vector4* base, u32 kinds, InstanceQuery* query)
{
    s32 list[CellCount];
    BoundingVolume volume;
    f32 half = height * 0.5f;
    Vector4 low = *base;
    Vector4 high = *base;
    f32 radius = base->w;
    low.x = low.x - radius;
    low.y = low.y - half;
    volume.vtable = g_BoxVolumeVTable;
    low.z = low.z - radius;
    low.w = 1.0f;
    high.x = high.x + radius;
    high.y = high.y + half;
    high.z = high.z + radius;
    high.w = 1.0f;
    SetBoundingVolume(&volume, &low, &high);
    s32 count = CellsOfVolume(list, &volume);
    InstanceContext** lists = cells;
    for (s32 index = 0; index < count; index++)
    {
        CellListInCylinder(height, query, lists[list[index]], base, kinds);
    }

    volume.vtable = g_VolumeVTable;
}

f32 InstanceCellsRayCast(InstanceContext** cells, const Vector4* segment, u32 kinds, InstanceQuery* hit, u32 hitFace)
{
    s32 list[CellCount];
    BoundingVolume volume;
    volume.vtable = g_BoxVolumeVTable;
    Box box;
    ResetBox(&box);
    f32 nearest = NoHitDistance;
    GrowBoxByPoint(&box, &segment[0]);
    GrowBoxByPoint(&box, &segment[1]);
    SetBoundingVolume(&volume, &box.min, &box.max);
    s32 count = CellsOfVolume(list, &volume);
    if (count > 0)
    {
        CollisionHit record;
        auto* out = reinterpret_cast<CollisionHit*>(hitFace);
        void* wanted = out != nullptr ? &record : nullptr;
        InstanceContext** lists = cells;
        for (s32 index = 0; index < count; index++)
        {
            f32 share = CellListRayCast(hit, lists[list[index]], segment, kinds, wanted);
            if (share < nearest)
            {
                nearest = share;
                if (out != nullptr)
                {
                    CopyHit(out, &record);
                }
            }
        }
    }

    volume.vtable = g_VolumeVTable;
    return nearest;
}

u16 CellListInSphere(InstanceQuery* query, InstanceContext* first, const Vector4* sphere, u32 kinds, u32 boxTest)
{
    u16 before = query->count;
    if (boxTest != 0)
    {
        for (InstanceContext* instance = first; instance != nullptr; instance = instance->cellNext)
        {
            if (Skipped(query, instance) || QueryTakes(query, instance, kinds) == 0)
            {
                continue;
            }

            if (SphereBoxOverlaps(sphere, &instance->collision.box) != 0)
            {
                Add(query, instance);
            }
        }

        return static_cast<u16>(query->count - before);
    }

    f32 squared = sphere->w * sphere->w;
    for (InstanceContext* instance = first; instance != nullptr; instance = instance->cellNext)
    {
        if (Skipped(query, instance) || QueryTakes(query, instance, kinds) == 0)
        {
            continue;
        }

        ObjectPlace* place = instance->place;
        place->SyncPosition();
        Vector4 position = place->position;
        f32 dx = sphere->x - position.x;
        f32 dy = sphere->y - position.y;
        f32 dz = sphere->z - position.z;
        if ((dx * dx + dy * dy) + dz * dz < squared)
        {
            Add(query, instance);
        }
    }

    return static_cast<u16>(query->count - before);
}

u16 CellListInCylinder(f32 height, InstanceQuery* query, InstanceContext* first, const Vector4* base, u32 kinds)
{
    f32 half = height * 0.5f;
    f32 top = base->y + half;
    f32 squared = base->w * base->w;
    u16 before = query->count;
    f32 bottom = base->y - half;
    for (InstanceContext* instance = first; instance != nullptr; instance = instance->cellNext)
    {
        if (Skipped(query, instance) || QueryTakes(query, instance, kinds) == 0)
        {
            continue;
        }

        if (!(bottom < instance->collision.box.max.y) || !(instance->collision.box.min.y < top))
        {
            continue;
        }

        ObjectPlace* place = instance->place;
        place->SyncPosition();
        Vector4 position = place->position;
        f32 dx = base->x - position.x;
        f32 dz = base->z - position.z;
        if (dx * dx + dz * dz < squared)
        {
            Add(query, instance);
        }
    }

    return static_cast<u16>(query->count - before);
}

u16 CellListInHull(InstanceQuery* query, InstanceContext* first, BoundingVolume* volume, const CollisionHull* hull,
                   const Matrix4x4* matrix, u32 kinds, u32 points)
{
    u16 before = query->count;
    if (points != 0)
    {
        Matrix4x4 inverse = *matrix;
        VuInvertRigidInPlace(&inverse);
        for (InstanceContext* instance = first; instance != nullptr; instance = instance->cellNext)
        {
            if (Skipped(query, instance) || QueryTakes(query, instance, kinds) == 0)
            {
                continue;
            }

            auto* place = static_cast<ObjectPlace*>(UpdateObjectMatrix(instance));
            if (IsPointInsideHullAt(hull, reinterpret_cast<const Vector4*>(&place->matrix.m[3][0]), &inverse))
            {
                Add(query, instance);
            }
        }

        return static_cast<u16>(query->count - before);
    }

    for (InstanceContext* instance = first; instance != nullptr; instance = instance->cellNext)
    {
        if (Skipped(query, instance) || QueryTakes(query, instance, kinds) == 0)
        {
            continue;
        }

        ObjectCollision* collision = &instance->collision;
        if (VolumeTouchesBox(volume, &collision->box) == 0)
        {
            continue;
        }

        u32 touches = 0;
        if (hull == nullptr)
        {
            touches = 1;
        }
        else
        {
            s32 count = GetHullCount(collision);
            for (s32 index = 0; index < count;)
            {
                CollisionHull* own;
                Matrix4x4 ownMatrix;
                GetInstanceHull(collision, index, &own, &ownMatrix);
                touches = HullsTouch(hull, matrix, own, &ownMatrix);
                index++;
                if (touches != 0)
                {
                    break;
                }
            }
        }

        if (touches != 0)
        {
            Add(query, instance);
        }
    }

    return static_cast<u16>(query->count - before);
}

f32 InstanceRayCast(InstanceQuery* query, const Box* box, const Vector4* segment, InstanceContext* instance, void* hit)
{
    f32 nearest = NoHitDistance;
    if (BoxesOverlap(&instance->collision.box, box) == 0)
    {
        return nearest;
    }

    ObjectCollision* collision = &instance->collision;
    s32 count = GetHullCount(collision);
    if (count > 0)
    {
        CollisionHit record;
        void* wanted = hit != nullptr ? &record : nullptr;
        for (s32 index = 0; index < count; index++)
        {
            Matrix4x4 matrix;
            CollisionHull* hull;
            GetInstanceHull(collision, index, &hull, &matrix);
            f32 share;
            u32 result = HullRayCast(hull, &matrix, &segment[0], &segment[1], &share, wanted);
            if (!(result - 1 < 2) || !(share < nearest))
            {
                continue;
            }

            nearest = share;
            if (hit != nullptr)
            {
                CopyHit(static_cast<CollisionHit*>(hit), &record);
            }
        }
    }

    if (nearest == NoHitDistance)
    {
        return NoHitDistance;
    }

    Add(query, instance);
    return nearest;
}

f32 CellListRayCast(InstanceQuery* query, InstanceContext* first, const Vector4* segment, u32 kinds, void* hit)
{
    Box box;
    ResetBox(&box);
    GrowBoxByPoint(&box, &segment[0]);
    GrowBoxByPoint(&box, &segment[1]);
    for (InstanceContext* instance = first; instance != nullptr; instance = instance->cellNext)
    {
        if (Skipped(query, instance) || QueryTakes(query, instance, kinds) == 0)
        {
            continue;
        }

        f32 share = InstanceRayCast(query, &box, segment, instance, hit);
        if (share < query->distance)
        {
            query->distance = share;
            query->instance = instance;
        }
    }

    return query->distance;
}

s32 QueryChunkInstances(ChunkData* chunk, const Box* box, u32 mask, InstanceQuery* query)
{
    InstanceContext** lists = chunk->instanceCells;
    if (lists == nullptr)
    {
        return 0;
    }

    s32 list[CellCount];
    BoundingVolume volume;
    volume.vtable = g_BoxVolumeVTable;
    u16 before = query->count;
    SetBoundingVolume(&volume, &box->min, &box->max);
    s32 count = CellsOfVolume(list, &volume);
    for (s32 index = 0; index < count; index++)
    {
        CellListInHull(query, lists[list[index]], &volume, nullptr, nullptr, mask, 0);
    }

    volume.vtable = g_VolumeVTable;
    return static_cast<u16>(query->count - before);
}

s32 QueryChunkInstancesOfKinds(ChunkData* chunk, u32 kinds, InstanceQuery* query)
{
    InstanceContext** lists = chunk->instanceCells;
    if (lists == nullptr)
    {
        return 0;
    }

    u16 before = query->count;
    for (s32 cell = LastCell; cell >= 0; cell--)
    {
        QueryCellList(query, *lists++, kinds);
    }

    return static_cast<u16>(query->count - before);
}

u32 ChunkInstancesInHull(ChunkData* chunk, CollisionHull* hull, const Matrix4x4* matrix, u32 kinds, InstanceQuery* query,
                         u32 byPlace)
{
    if (chunk->instanceCells == nullptr)
    {
        return 0;
    }

    s32 list[CellCount];
    BoundingVolume volume;
    volume.vtable = g_BoxVolumeVTable;
    u16 before = query->count;
    GetHullBounds(hull, matrix, &volume);
    InstanceContext** lists = chunk->instanceCells;
    s32 count = CellsOfVolume(list, &volume);
    for (s32 index = 0; index < count; index++)
    {
        CellListInHull(query, lists[list[index]], &volume, hull, matrix, kinds, byPlace);
    }

    volume.vtable = g_VolumeVTable;
    return static_cast<u16>(query->count - before);
}

void InitCellBases(s32 initialise, s32 priority)
{
    if (priority != DefaultInitPriority || initialise == 0)
    {
        return;
    }

    s32 first = g_CellCounts[0];
    s32 second = first + g_CellCounts[1];
    g_CellBases[0] = 0;
    g_CellBases[1] = first;
    g_CellBases[3] = second + g_CellCounts[2];
    g_CellBases[2] = second;
    g_CellsUnused = 0;
}

void CellsStaticInit()
{
    InitCellBases(1, DefaultInitPriority);
}

ChunkData* UpdateCollisionCell(ObjectCollision* collision, InstanceContext* instance)
{
    if (collision->owner->flags.solidModel)
    {
        return MoveToCell(collision, instance, RootOf(collision->sceneryCell->chunk));
    }

    if (CellHoldsBox(CellMargin, collision->sceneryCell, &collision->box.min, &collision->box.max) != Volume::Inside)
    {
        SceneryCell* root = RootOf(collision->sceneryCell->chunk);
        if (root == nullptr)
        {
            auto* node = static_cast<ObjectNodeBase*>(GetGameNode(&instance->nodes, NodeObject));
            String name = {};
            if (node == nullptr)
            {
                StringAssign(&name, g_NonAgentObject);
            }
            else if (node->sourceNode == nullptr)
            {
                StringAssign(&name, node->object->name.string);
            }
            else
            {
                StringAssign(&name, SourceObject(node->sourceNode)->name.string);
            }

            StringDestroy(&name);
        }

        SceneryCell* volatile owner = root;
        SceneryCell* cell = CellOfInstance(owner, instance, nullptr);
        if (cell != nullptr)
        {
            return MoveToCell(collision, instance, cell);
        }

        return static_cast<ChunkData*>(UpdateInstanceChunk(instance));
    }

    InstanceContext** cells = collision->cells;
    if (cells != nullptr)
    {
        s32 cell = InstanceCell(instance);
        s32 old = collision->cell;
        if (old == -1)
        {
            PushCell(&cells[cell], instance);
            collision->cell = cell;
        }
        else if (old != cell)
        {
            RemoveCell(&cells[old], instance);
            PushCell(&cells[cell], instance);
            collision->cell = cell;
        }

        collision->cells = cells;
    }

    return static_cast<ChunkData*>(UpdateInstanceChunk(instance));
}

u32 SortIntoCells(ObjectCollision* collision, SceneryCell* root, InstanceContext** cells, InstanceContext* instance)
{
    if (collision->hullMatrix == nullptr)
    {
        ObjectPlace* place = instance->place;
        RotateAndTranslate(place);
        GetInstanceHullBounds(collision, &place->matrix, &collision->box);
    }

    if (collision->sceneryCell != nullptr)
    {
        return 0;
    }

    collision->sceneryCell = CellOfInstance(root, instance, nullptr);
    if (collision->sceneryCell == nullptr)
    {
        collision->sceneryCell = root;
    }

    if (instance->flags.dynamicScenery)
    {
        CellListAdd(&collision->sceneryCell->dynamicInstances, instance);
    }
    else
    {
        CellListAdd(&collision->sceneryCell->instances, instance);
    }

    s32 cell = InstanceCell(instance);
    s32 old = collision->cell;
    if (old != -1)
    {
        if (old == cell)
        {
            collision->cells = cells;
            return 1;
        }

        RemoveCell(&cells[old], instance);
    }

    PushCell(&cells[cell], instance);
    collision->cell = cell;
    collision->cells = cells;
    return 1;
}

ChunkData* MoveToCell(ObjectCollision* collision, InstanceContext* instance, SceneryCell* cell)
{
    SceneryCell* old = collision->sceneryCell;
    if (old != nullptr)
    {
        if (instance->flags.dynamicScenery)
        {
            CellListRemove(&old->dynamicInstances, instance);
        }
        else
        {
            CellListRemove(&old->instances, instance);
        }
    }

    if (instance->flags.dynamicScenery)
    {
        CellListAdd(&cell->dynamicInstances, instance);
    }
    else
    {
        CellListAdd(&cell->instances, instance);
    }

    collision->sceneryCell = cell;
    return cell->chunk;
}

u32 ChunkRemoveInstance(ChunkData* chunk, InstanceContext* instance)
{
    if (instance->chunk == nullptr)
    {
        return 0;
    }

    if (!instance->flags.asleep)
    {
        LeaveCells(instance);
    }

    instance->chunk = nullptr;
    return chunk->instances->RemoveInstance(instance) & 0xFF;
}

u32 MoveToChunk(ChunkData* chunk, ReferencedObject* object)
{
    auto* instance = static_cast<InstanceContext*>(object);
    g_ChangingChunk = 0;
    ChunkData* old = instance->chunk;
    u32 awake = !instance->flags.asleep;
    if (old != nullptr)
    {
        g_ChangingChunk = 1;
        if (awake != 0)
        {
            LeaveCells(instance);
        }

        instance->chunk = nullptr;
        if ((old->instances->RemoveInstance(instance) & 0xFF) == 0)
        {
            return 0;
        }

        g_ChangingChunk = 0;
    }

    if (chunk->instances == nullptr)
    {
        return CallVirtual<u32>(instance, instance->vtable, InstanceContext::ReleaseSlot);
    }

    instance->chunk = chunk;
    if (awake != 0)
    {
        InstanceContext** cells = MakeCells(chunk);
        SortIntoCells(&instance->collision, RootOf(chunk), cells, instance);
    }

    return chunk->instances->AddInstance(instance) & 0xFF;
}

u32 ChunkSleepInstance(ChunkData* chunk, InstanceContext* instance)
{
    if (instance->chunk == nullptr)
    {
        return 0;
    }

    if (!instance->flags.asleep)
    {
        LeaveCells(instance);
    }

    return chunk->instances->SleepInstance(instance);
}

ChunkData* ChunkUpdateInstanceChunk(ChunkData* chunk, InstanceContext* instance)
{
    u32 deepest = 1;
    ChunkLinkData* found = nullptr;
    for (ChunkLinkData* link = chunk->links; link != nullptr; link = link->next)
    {
        u32 depth = link->flags.keep;
        if (deepest < depth && LinkTakesInstance(link, instance) != 0)
        {
            deepest = depth;
            found = link;
        }
    }

    if (found == nullptr)
    {
        if (CellOfInstance(RootOf(chunk), instance, nullptr) != nullptr)
        {
            return chunk;
        }

        for (found = chunk->links; found != nullptr; found = found->next)
        {
            if (LinkTakesInstance(found, instance) != 0)
            {
                break;
            }
        }

        if (found == nullptr)
        {
            return nullptr;
        }
    }

    return instance->ChangeChunk(found);
}

u32 ChunkWakeInstance(ChunkData* chunk, InstanceContext* instance)
{
    if (instance->chunk == nullptr)
    {
        return 0;
    }

    u32 woken = chunk->instances->WakeInstance(instance);
    if (!instance->flags.asleep)
    {
        return woken;
    }

    InstanceContext** cells = MakeCells(chunk);
    SortIntoCells(&instance->collision, RootOf(chunk), cells, instance);
    return woken;
}

u32 ChunkReleaseInstance(ChunkData* chunk, InstanceContext* instance)
{
    u32 removed = ChunkRemoveInstance(chunk, instance);
    if (chunk->instances == nullptr)
    {
        FreeInstance(instance);
    }
    else
    {
        chunk->instances->ReleaseInstance(instance);
    }

    return removed;
}

void ChunkSceneryRead(ChunkData* chunk)
{
    SceneryCell* root = RootOf(chunk);
    CallVirtual<void>(root, root->vtable, SceneryCell::SlotSetChunk, chunk);
}

u32 ChunkMakeGlobal(ChunkData* chunk, u32 checkState, u32 way, InstanceContext* instance)
{
    if (checkState != 0)
    {
        u32 state = chunk->flags.state;
        if (state == ChunkReleasing || state == ChunkReleased)
        {
            return 0;
        }
    }

    if (!instance->flags.asleep)
    {
        CallVirtual<void>(instance, instance->vtable, InstanceContext::SleepSlot);
    }

    if (chunk->instances != nullptr)
    {
        chunk->instances->MakeGlobal(way, instance);
    }

    return 1;
}

u32 ChunkMakeGlobalWhere(ChunkData* chunk, u32 checkState, u32 way, const u32* filter)
{
    if (checkState != 0)
    {
        u32 state = chunk->flags.state;
        if (state == ChunkReleasing || state == ChunkReleased)
        {
            return 0;
        }
    }

    if (chunk->rigidBodies != nullptr)
    {
        ReleaseChunkRigidBodies(chunk->rigidBodies);
    }

    SceneryCell* root = RootOf(chunk);
    if (root != nullptr)
    {
        CallVirtual<void>(root, root->vtable, SceneryCell::SlotSleepInstances, filter);
    }

    if (chunk->instances != nullptr)
    {
        chunk->instances->MakeGlobalWhere(way, filter);
    }

    return 1;
}

u32 CollectChunksInstances(ChunkList* list, u32 kinds, InstanceCollector* collector)
{
    for (ChunkData* chunk = list->first; chunk != nullptr; chunk = chunk->next)
    {
        SceneryCell* root = chunk->scenery;
        if (root != nullptr)
        {
            CallVirtual<void>(root, root->vtable, SceneryCell::SlotCollect, kinds, collector);
        }
    }

    return InstanceCollectorFound(collector);
}

void ChunkListMakeGlobalWhere(ChunkList* list, u32 way, const u32* filter)
{
    ChunkData* current = list->current != nullptr ? list->current->chunk : nullptr;
    if (current != nullptr)
    {
        ChunkMakeGlobalWhere(current, 1, way, filter);
    }

    for (ChunkData* chunk = list->first; chunk != nullptr; chunk = chunk->next)
    {
        current = list->current != nullptr ? list->current->chunk : nullptr;
        if (chunk != current)
        {
            ChunkMakeGlobalWhere(chunk, 1, way, filter);
        }
    }
}

u32 LinkedChunkTakeInstance(ChunkLinkData* link, InstanceContext* instance)
{
    if (link->linkedData == nullptr)
    {
        return 0;
    }

    return MoveToChunk(link->linkedData, instance);
}

u32 MoveThroughLink(ChunkLinkData* link, InstanceContext* instance)
{
    ObjectPlace* place = instance->place;
    RotateAndTranslate(place);
    Matrix4x4 moved;
    VuMultiplyMatrices(&place->matrix, &link->objectMatrix, &moved);
    if (SetPlaceMatrix(instance->place, &moved) == 0)
    {
        return 0;
    }

    QueueObject(instance);
    return 1;
}

ChunkRigidBodies* ChunkRigidBodiesOf(ChunkData* chunk)
{
    if (chunk->rigidBodies == nullptr)
    {
        chunk->rigidBodies = ConstructChunkRigidBodies(MemoryAllocate(sizeof(ChunkRigidBodies)));
    }

    return chunk->rigidBodies;
}

ChunkLinkData* FindLinkTo(ChunkData* chunk, ChunkData* linked)
{
    for (ChunkLinkData* link = chunk->links; link != nullptr; link = link->next)
    {
        if (link->linkedData == linked)
        {
            return link;
        }
    }

    return nullptr;
}

void TransformThroughLink(const ChunkLinkData* link, Matrix4x4* matrix, u32 whole)
{
    Matrix4x4 out;
    const Matrix4x4* object = &link->objectMatrix;
    if (whole != 0)
    {
        VuMultiplyMatrices(matrix, object, &out);
    }
    else
    {
        Matrix4x4 turn;
        *RowOf(&turn, 0) = *RowOf(object, 0);
        *RowOf(&turn, 1) = *RowOf(object, 1);
        *RowOf(&turn, 2) = *RowOf(object, 2);
        *RowOf(&turn, 3) = g_DefaultBox.min;
        turn.m[3][3] = 1.0f;
        VuMultiplyMatrices(matrix, &turn, &out);
    }

    *matrix = out;
}

void TransformVectorThroughLink(const ChunkLinkData* link, Vector4* vector, u32 whole)
{
    Matrix4x4 rows;
    rows.m[0][0] = 1.0f;
    rows.m[0][1] = 0.0f;
    rows.m[0][2] = 0.0f;
    rows.m[0][3] = 1.0f;
    rows.m[1][0] = 0.0f;
    rows.m[1][3] = 1.0f;
    rows.m[1][1] = 1.0f;
    rows.m[1][2] = 0.0f;
    rows.m[2][0] = 0.0f;
    rows.m[2][3] = 1.0f;
    rows.m[2][1] = 0.0f;
    rows.m[2][2] = 1.0f;
    *RowOf(&rows, 3) = *vector;
    Matrix4x4 out;
    const Matrix4x4* object = &link->objectMatrix;
    if (whole != 0)
    {
        VuMultiplyMatrices(&rows, object, &out);
    }
    else
    {
        Matrix4x4 turn;
        *RowOf(&turn, 0) = *RowOf(object, 0);
        *RowOf(&turn, 1) = *RowOf(object, 1);
        *RowOf(&turn, 2) = *RowOf(object, 2);
        *RowOf(&turn, 3) = g_DefaultBox.min;
        turn.m[3][3] = 1.0f;
        VuMultiplyMatrices(&rows, &turn, &out);
    }

    *vector = *RowOf(&out, 3);
}

u32 LinkTakesInstance(const ChunkLinkData* link, InstanceContext* instance)
{
    auto* wall = static_cast<const LoadWall*>(link->loadWall);
    if (wall != nullptr)
    {
        ObjectPlace* place = instance->place;
        place->SyncPosition();
        Vector4 position = place->position;
        return LoadWallHolds(wall, &position);
    }

    if (link->linkedData == nullptr || link->flags.linkedRm2Loaded == 0 || link->flags.keep == 0)
    {
        return 0;
    }

    SceneryCell* root = RootOf(link->linkedData);
    return CellOfInstance(root, instance, &link->objectMatrix) != nullptr;
}

void BuildLoadWall(LoadWall* wall, const Vector4* corners)
{
    PlaneFromTriangle(&wall->plane, &corners[0], &corners[2], &corners[1]);
    PlaneSideOf(&wall->plane, &g_DefaultBox.min);
    Vector4 middle = g_DefaultBox.min;
    for (u32 corner = 0; corner < WallCorners; corner++)
    {
        wall->corners[corner] = corners[corner];
        middle.x = middle.x + corners[corner].x;
        middle.y = middle.y + corners[corner].y;
        middle.z = middle.z + corners[corner].z;
    }

    middle.z = middle.z * 0.25f;
    middle.x = middle.x * 0.25f;
    middle.y = middle.y * 0.25f;
    Vector4 planes[WallCorners];
    Vector4 along = {wall->plane.x, wall->plane.y, wall->plane.z, 1.0f};
    for (u32 edge = 0; edge < WallCorners; edge++)
    {
        Vector4 from = corners[edge];
        Vector4 to = corners[(edge + 1) % WallCorners];
        PlaneThroughEdge(&planes[edge], &from, &to, &along);
        if (PlaneSideOf(&planes[edge], &middle) == BehindPlane)
        {
            planes[edge].x = -planes[edge].x;
            planes[edge].y = -planes[edge].y;
            planes[edge].z = -planes[edge].z;
            planes[edge].w = -planes[edge].w;
        }
    }

    for (u32 edge = 0; edge < WallCorners; edge++)
    {
        const f32* plane = &planes[edge].x;
        for (u32 component = 0; component < 4; component++)
        {
            wall->edges.m[component][edge] = plane[component];
        }
    }
}

void PortalPlanes(const LoadWall* wall, Vector4* planes, const Vector4* eye)
{
    Vector4 middle = wall->corners[0];
    for (u32 corner = 1; corner < WallCorners; corner++)
    {
        middle.x = middle.x + wall->corners[corner].x;
        middle.y = middle.y + wall->corners[corner].y;
        middle.z = middle.z + wall->corners[corner].z;
    }

    middle.z = middle.z * 0.25f;
    middle.x = middle.x * 0.25f;
    middle.y = middle.y * 0.25f;
    Vector4 triangle[3];
    triangle[2] = wall->corners[2];
    triangle[0] = wall->corners[0];
    triangle[1] = wall->corners[1];
    PlaneOfCorners(planes, 0, triangle);
    FacePlaneTowards(planes, 0, &middle);
    triangle[0] = *eye;
    for (s32 edge = 0; edge < static_cast<s32>(WallCorners); edge++)
    {
        s32 next = edge + 1 < static_cast<s32>(WallCorners) ? edge + 1 : 0;
        triangle[1] = wall->corners[edge];
        triangle[2] = wall->corners[next];
        PlaneOfCorners(planes, edge + 1, triangle);
        FacePlaneTowards(planes, edge + 1, &middle);
    }

    PlaneOfCorners(planes, ViewPlaneCount - 1, triangle);
}

u32 LoadWallHolds(const LoadWall* wall, const Vector4* point)
{
    f32 distance = ((wall->plane.x * point->x + wall->plane.y * point->y) + wall->plane.z * point->z) + wall->plane.w;
    if (!(distance < WallReach) || !(0.0f < distance))
    {
        return 0;
    }

    if (PlaneSideOf(&wall->plane, point) != InFrontOfPlane)
    {
        return 0;
    }

    Vector4 sides;
    VuTransformByRows(&wall->edges, point, &sides);
    return 0.0f <= sides.x && 0.0f <= sides.y && 0.0f <= sides.z && 0.0f <= sides.w;
}

ChunkLinkData* ConstructChunkLinkData(ChunkLinkData* link)
{
    link->linkedData = nullptr;
    link->next = nullptr;
    link->previous = nullptr;
    link->loadWall = nullptr;
    link->flags.value = 0;
    return link;
}

void DestroyChunkLinkData(ChunkLinkData* link, u32 flags)
{
    if (link->loadWall != nullptr)
    {
        LoadWallDestroy(static_cast<LoadWall*>(link->loadWall), DestroyAndFree);
    }

    if ((flags & 1) != 0)
    {
        MemoryDeallocate2_(link);
    }
}

void ReadChunkLinkData(ChunkLinkData* link, Stream* reader)
{
    reader->Read(&link->flags, sizeof(link->flags), 1);
    link->flags.inList = 0;
    link->flags.hasLinkedData = 0;
    link->flags.linkedRm2Loaded = 0;
    reader->Read(&link->objectMatrix, sizeof(link->objectMatrix), 1);
    reader->Read(&link->chunkMatrix, sizeof(link->chunkMatrix), 1);
    if (link->flags.hasLoadWall == 0)
    {
        link->loadWall = nullptr;
        return;
    }

    link->loadWall = LoadLoadWall(static_cast<LoadWall*>(MemoryAllocate(sizeof(LoadWall))), reader);
}

void TransformRotationThroughLink(const ChunkLinkData* link, Vector4* rotation)
{
    Matrix4x4 turn;
    MatrixFromRotation(&turn, rotation);
    *RowOf(&turn, 3) = g_DefaultBox.min;
    turn.m[3][3] = 1.0f;
    Matrix4x4 turned;
    VuMultiplyMatrices(&turn, &link->objectMatrix, &turned);
    GetRotationVec(rotation, &turned);
}

LoadWall* LoadLoadWall(LoadWall* wall, Stream* reader)
{
    ReadLoadWall(wall, reader);
    return wall;
}

LoadWall* LoadWallConstruct(LoadWall* wall)
{
    return wall;
}

void LoadWallDestroy(LoadWall* wall, u32 flags)
{
    if ((flags & 1) != 0)
    {
        MemoryDeallocate2_(wall);
    }
}

void ReadLoadWall(LoadWall* wall, Stream* reader)
{
    reader->Read(wall->corners, sizeof(wall->corners), 1);
    BuildLoadWall(wall, wall->corners);
}

void WallMiddle(const Vector4* corners, Vector4* middle)
{
    middle->x = 0.0f;
    middle->w = 1.0f;
    middle->y = 0.0f;
    middle->z = 0.0f;
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
    for (u32 corner = 0; corner < WallCorners; corner++)
    {
        x = middle->x + corners[corner].x;
        middle->x = x;
        y = middle->y + corners[corner].y;
        middle->y = y;
        z = middle->z + corners[corner].z;
        middle->z = z;
    }

    middle->z = z * 0.25f;
    middle->x = x * 0.25f;
    middle->y = y * 0.25f;
}

void TransformPlanes(Vector4* planes, const Matrix4x4* matrix)
{
    for (u32 plane = 0; plane < ViewPlaneCount; plane++)
    {
        TransformPlaneInPlace(&planes[plane], matrix);
    }
}

void TransformPlaneOf(const Vector4* planes, s32 index, const Matrix4x4* matrix, Vector4* out)
{
    TransformPlane(&planes[index], matrix, out);
}

void FacePlaneTowards(Vector4* planes, s32 index, const Vector4* point)
{
    Vector4* plane = &planes[index];
    if (PlaneSideOf(plane, point) == BehindPlane)
    {
        plane->x = -plane->x;
        plane->y = -plane->y;
        plane->z = -plane->z;
        plane->w = -plane->w;
    }
}

void PlaneOfCorners(Vector4* planes, s32 index, const Vector4* corners)
{
    PlaneFromTriangle(&planes[index], &corners[0], &corners[1], &corners[2]);
}

void SetUpChunkView(Matrix4x4* matrices, ChunkView* view, const ObjectPlace* place)
{
    matrices[ChunkView::CameraMatrix] = place->matrix;
    Platform::Graphics::LoadChunkPlanes(&matrices[ChunkView::CameraMatrix]);
    view->matrices = matrices;
    VuMultiplyMatrices(&matrices[ChunkView::DrawMatrix], &view->view->toScreen, &matrices[ChunkView::ToScreenMatrix]);
    VuInvertRigid(&matrices[ChunkView::DrawInverseMatrix], &matrices[ChunkView::DrawMatrix]);
}

void SetUpLinkedChunkView(Matrix4x4* matrices, ChunkView* view, const ObjectPlace* place, const Vector4* portal)
{
    matrices[ChunkView::CameraMatrix] = place->matrix;
    Platform::Graphics::LoadPortalPlanes(&matrices[ChunkView::CameraMatrix], portal);
    view->matrices = matrices;
    VuMultiplyMatrices(&matrices[ChunkView::DrawMatrix], &view->view->toScreen, &matrices[ChunkView::ToScreenMatrix]);
    VuInvertRigid(&matrices[ChunkView::DrawInverseMatrix], &matrices[ChunkView::DrawMatrix]);
}

void DrawLinkedChunk(ChunkLinkData* link, ChunkView* view, const ObjectPlace* place, s32 depth)
{
    ChunkData* linked = link->linkedData;
    if (linked == nullptr || link->flags.hasLinkedData == 0 || link->flags.visibility == ChunkLinkData::VisibilityHidden)
    {
        return;
    }

    const Matrix4x4* chunkMatrix = &link->chunkMatrix;
    const Matrix4x4* objectMatrix = &link->objectMatrix;
    linked->drawMatrix = *chunkMatrix;
    LinkedChunkView linkedView;
    LinkedChunkView::Construct(&linkedView, chunkMatrix, objectMatrix);
    linkedView.camera = view->camera;
    ObjectPlace moved;
    VuMultiplyMatrices(&place->matrix, objectMatrix, &moved.matrix);
    Vector4 portal[ViewPlaneCount];
    const Vector4* through = nullptr;
    bool walled = false;
    if (link->loadWall != nullptr)
    {
        walled = link->flags.visibility >= ChunkLinkData::VisibilityThroughWall;
    }

    if (walled && link->flags.wallView == ChunkView::InView)
    {
        PortalPlanes(static_cast<const LoadWall*>(link->loadWall), portal, reinterpret_cast<const Vector4*>(&place->matrix.m[3][0]));
        TransformPlanes(portal, objectMatrix);
        through = portal;
    }

    DrawChunk(link->linkedData, &linkedView, &moved, depth, through);
    linkedView.vtable = g_LinkedChunkViewVTable;
    linkedView.ChunkView::Destroy(DestroyOnly);
}

void LinksVisibility(ChunkData* chunk, ChunkView* view)
{
    ChunkLinkData* tested = nullptr;
    for (ChunkLinkData* link = chunk->links; link != nullptr; link = link->next)
    {
        auto* wall = static_cast<const LoadWall*>(link->loadWall);
        if (wall == nullptr || link->flags.visibility == ChunkLinkData::VisibilityAlways)
        {
            link->flags.wallView = ChunkView::InView;
            continue;
        }

        Box box;
        ResetBox(&box);
        for (u32 corner = 0; corner < WallCorners; corner++)
        {
            GrowBoxByPoint(&box, &wall->corners[corner]);
        }

        if (tested != nullptr)
        {
            tested->flags.wallView = view->CellResult();
        }

        CallVirtual<void>(view, view->vtable, ChunkView::SlotTestCell, &box);
        tested = link;
    }

    if (tested != nullptr)
    {
        tested->flags.wallView = view->CellResult();
    }
}

void DrawChunk(ChunkData* chunk, ChunkView* view, const ObjectPlace* place, s32 depth, const Vector4* portal)
{
    bool hasRoot = chunk->scenery != nullptr;
    chunk->flags.hasRoot = hasRoot;
    u32 frame = g_RenderedFrames;
    if (!hasRoot || chunk->flags.drawStamp == static_cast<u16>(frame))
    {
        return;
    }

    chunk->flags.drawStamp = frame;
    auto* matrices = &chunk->matrix;
    if (portal == nullptr)
    {
        SetUpChunkView(matrices, view, place);
    }
    else
    {
        SetUpLinkedChunkView(matrices, view, place, portal);
    }

    chunk->drawnFrame = frame;
    SceneryCell* root = RootOf(chunk);
    s32 drawn = static_cast<s32>(root->VirtualRender(ChunkView::PartlyInView, view, chunk));
    DrawDeferredInstances(view);
    chunk->flags.drawn = 0 < drawn;
    if (g_DrawLinkedChunks == 0 || !(0 < depth))
    {
        return;
    }

    LinksVisibility(chunk, view);
    for (ChunkLinkData* link = chunk->links; link != nullptr; link = link->next)
    {
        if (link->flags.wallView != ChunkView::OutOfView)
        {
            DrawLinkedChunk(link, view, place, depth - 1);
        }
    }
}

void DrawChunkShadows(ChunkData* chunk, s32 depth, const Matrix4x4* toCamera, const Matrix4x4* matrix)
{
    ChunkShadows* shadows = chunk->shadows;
    if (chunk->flags.state == ChunkShown && shadows != nullptr && *shadows->currentCount != 0)
    {
        if (chunk->flags.drawn == 0)
        {
            shadows->Swap();
        }
        else
        {
            Vector4 planes[ViewPlaneCount];
            const Vector4* view = Platform::Graphics::ViewPlanes();
            for (u32 plane = 0; plane < ViewPlaneCount; plane++)
            {
                planes[plane] = view[plane];
            }

            TransformPlanes(planes, &chunk->matrix);
            Matrix4x4 through;
            VuMultiplyMatrices(matrix, toCamera, &through);
            shadows->Draw(planes, &through, matrix);
        }
    }

    if (!(0 < depth))
    {
        return;
    }

    for (ChunkLinkData* link = chunk->links; link != nullptr; link = link->next)
    {
        ChunkData* linked = link->linkedData;
        if (linked != nullptr && link->flags.hasLinkedData != 0 && link->flags.visibility != ChunkLinkData::VisibilityHidden)
        {
            DrawChunkShadows(linked, depth - 1, toCamera, &link->chunkMatrix);
        }
    }
}

void DrawScene(ChunkData* chunk, const ObjectPlace* place, RenderView* renderView)
{
    constexpr s32 LastDrawnSlot = sizeof(g_DrawnInstances) / sizeof(g_DrawnInstances[0]) - 1;
    ChunkView view;
    ChunkView::ConstructFor(&view, renderView);
    g_DeferredClippedCount = 0;
    g_DrawnClippedEnd = LastDrawnSlot;
    g_DeferredInViewCount = 0;
    g_DeferredUnusedCount = 0;
    g_DrawnInViewCount = 0;
    g_DrawnInstanceCount = 0;
    view.camera = *reinterpret_cast<const Vector4*>(&place->matrix.m[3][0]);
    view.Load();
    DrawChunk(chunk, &view, place, 1, nullptr);
    DrawQueuedInstances();
    view.Destroy(DestroyOnly);
}

void DrawShadows(ChunkData* chunk, const Matrix4x4* toCamera, const Matrix4x4* matrix)
{
    if (chunk->shadows == nullptr)
    {
        return;
    }

    Platform::Graphics::BeginShadows();
    DrawChunkShadows(chunk, 1, toCamera, matrix);
    Platform::Graphics::EndShadows();
}

void DrawDeferredInstances(ChunkView* view)
{
    if (g_DeferredInViewCount != 0)
    {
        for (s32 index = 0; index < g_DeferredInViewCount; index++)
        {
            DrawCellInstances(g_DeferredInView[index], view);
        }
    }

    if (g_DeferredClippedCount != 0)
    {
        for (s32 index = 0; index < g_DeferredClippedCount; index++)
        {
            DrawCellInstancesCulled(g_DeferredClipped[index], view);
        }
    }

    g_DeferredInViewCount = 0;
    g_DeferredClippedCount = 0;
}

void SetChunkReverb(ChunkData* chunk, const void* arguments)
{
    const auto* given = static_cast<const ReverbSettings*>(arguments);
    ReverbSettings* reverb = &chunk->reverb;
    reverb->bits.type = given->bits.type;
    reverb->bits.unused8 = given->bits.unused8;
    reverb->bits.unused9 = given->bits.unused9;
    reverb->depth = given->depth;
    reverb->delay = given->delay;
    reverb->feedback = given->feedback;
}

void SetChunkBoxReverb(ChunkData* chunk, const void* arguments)
{
    const auto* given = static_cast<const ReverbSettings*>(arguments);
    ReverbSettings* reverb = &chunk->boxReverb;
    reverb->bits.type = given->bits.type;
    reverb->bits.unused8 = given->bits.unused8;
    reverb->bits.unused9 = given->bits.unused9;
    reverb->depth = given->depth;
    reverb->delay = given->delay;
    reverb->feedback = given->feedback;
}
}

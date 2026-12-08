#include "game/instancefactory.h"

#include "game/animation.h"
#include "game/camerarig.h"
#include "game/chunkdata.h"
#include "game/controllers.h"
#include "game/hull.h"
#include "game/instances.h"
#include "game/math.h"
#include "game/memory.h"
#include "game/objects.h"
#include "game/place.h"
#include "game/reference.h"
#include "game/resources.h"

extern "C"
{
    u16* CopyHalfword(u16* to, const u16* from) RETAIL(MoveShortFromS2toS1);
    extern CollisionHull* g_CameraHull RETAIL(D_0030A13C);
}

namespace
{
constexpr f32 CameraBoxReach = 0x1.99999Ap-4f;

GameOGI* ModelOgi(u16 model)
{
    ResourceTable* models = G_GameResourcesObjectPointer->models;
    u16 id;
    CopyHalfword(&id, &model);
    return id != NoModelId ? static_cast<GameOGI*>(models->items[id & ResourceIndexMask]) : nullptr;
}

ModelNode* NewModelNode()
{
    return ModelNode::Construct(static_cast<ModelNode*>(MemoryAllocate(sizeof(ModelNode))));
}

void PlaceInstance(InstanceContext* instance, const Matrix4x4* matrix)
{
    ObjectPlace* place = instance->place;
    place->SyncPosition();
    if (place->MoveTo(RowOf(matrix, 3)))
    {
        QueueObject(instance);
    }

    place = instance->place;
    place->SyncRotation();
    Vector4 rotation;
    GetRotationVec(&rotation, matrix);
    if (place->TurnTo(&rotation))
    {
        QueueObject(instance);
    }
}

InstanceContext* NewInstance()
{
    return InstanceContext::Construct(static_cast<InstanceContext*>(MemoryAllocate(sizeof(InstanceContext))));
}
}

GameNode* MakeObjectModelNode(GameObject* object)
{
    u16 model;
    GetObjectModelId(&model, object, 0);
    GameOGI* ogi = ModelOgi(model);
    u32 reactJoints = object->header.reactJoints;
    u32 exitPoints = object->header.exitPoints;
    ModelNode* node = NewModelNode();
    node->SetOgi(ogi, reactJoints, exitPoints);
    return node;
}

ModelNode* MakePlainModelNode(u16 model)
{
    GameOGI* ogi = ModelOgi(model);
    ModelNode* node = NewModelNode();
    node->SetOgi(ogi, 0, 0);
    return node;
}

InstanceContext* MakeModelInstance(ChunkData* chunk, u16 model, const Matrix4x4* matrix)
{
    InstanceContext* instance = NewInstance();
    if (matrix != nullptr)
    {
        PlaceInstance(instance, matrix);
    }

    ModelNode* node = MakePlainModelNode(model);
    instance->flags.visible = 1;
    RegisterNode(instance, AttachNode, node);
    node->AttachCollision();
    ChunkData::AddInstance(chunk, instance);
    return instance;
}

InstanceContext* MakeCameraInstance(ChunkData* chunk, const Matrix4x4* matrix)
{
    InstanceContext* instance = NewInstance();
    s32 fov = g_DefaultFov;
    if (matrix != nullptr)
    {
        PlaceInstance(instance, matrix);
    }

    Box box = {{-CameraBoxReach, -CameraBoxReach, -CameraBoxReach, 1.0f}, {CameraBoxReach, CameraBoxReach, CameraBoxReach, 1.0f}};
    if (g_CameraHull == nullptr)
    {
        g_CameraHull = HullConstruct(static_cast<CollisionHull*>(MemoryAllocate(sizeof(CollisionHull))));
        BuildBoxHull(g_CameraHull, &box.min, &box.max);
    }

    instance->collision.givenHull = g_CameraHull;
    instance->collision.ownBox = box;
    auto* lens = CameraLensNode::Construct(static_cast<CameraLensNode*>(MemoryAllocate(sizeof(CameraLensNode))));
    lens->bits.projectionChanged = 1;
    lens->fov = fov;
    RegisterNode(instance, AttachNode, lens);
    ChunkData::AddInstance(chunk, instance);
    return instance;
}

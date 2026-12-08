#include "game/followcamera.h"

#include "game/agents.h"
#include "game/chunkdata.h"
#include "game/chunkloading.h"
#include "game/clock.h"
#include "game/controls.h"
#include "game/gamecontroller.h"
#include "game/instances.h"
#include "game/objectnode.h"
#include "game/player.h"
#include "game/reference.h"

#include <cstddef>
#include <cstdint>

extern "C"
{
    extern const GccVTableEntry g_ControlsNodeVTable[] RETAIL(D_002F4D90);
    extern const GccVTableEntry g_FollowNodeVTable[] RETAIL(UnkNode_0x16_Methods);
    extern const GccVTableEntry g_GameNodeBaseVTable[] RETAIL(D_002F54B8);
    InstanceContext* MakeCameraInstance(ChunkData* chunk, const Matrix4x4* matrix) RETAIL(FUN_00259ce0);
}

namespace
{
constexpr u32 ControlsType = 0x9006;
constexpr u32 FollowType = 0x9007;

const Vector4* FrameMove(InstanceContext* instance)
{
    return &static_cast<ObjectNodeBase*>(GetGameNode(&instance->nodes, NodeObject))->frameMove;
}

void DestroyReplacement(ControlsNode* node)
{
    ControlsHandler* replacement = node->replacement;
    if (replacement != nullptr)
    {
        CallVirtual<void>(replacement, replacement->vtable, ControlsHandler::DestroySlot, u32{DestroyAndFree});
    }
}

ReferencedObject* FollowedOf(const FollowNode* node)
{
    return node->cameraInstance != nullptr ? node->cameraInstance->object : nullptr;
}

void ReleaseFollowed(FollowNode* node)
{
    ReferencedObject* object = FollowedOf(node);
    if (object == nullptr)
    {
        return;
    }

    CallVirtual<u32>(object, object->vtable, ReferencedObject::ReleaseSlot);
    if (FollowedOf(node) != nullptr)
    {
        RemoveReference(&node->cameraInstance);
        node->cameraInstance = nullptr;
    }
}

void RestartCamera(FollowNode* node, ChunkData* chunk)
{
    InstanceContext* camera = node->MakeCamera(chunk);
    RestartFollowCamera(&node->camera, g_AgentNodesGameController, camera, node->owner);
    RestoreCameraDefaults(node);
    node->unused760 = 0.0f;
}
}

ControlsNode* ConstructControlsNode(void* memory)
{
    auto* node = static_cast<ControlsNode*>(memory);
    GameNode::Construct(node);
    node->pad = nullptr;
    node->vtable = g_ControlsNodeVTable;
    CharacterControls::Construct(&node->handler);
    node->replacement = nullptr;
    node->bits.motionDriven = 0;
    return node;
}

void ReplaceControlsHandler(ControlsNode* controls, void* handler)
{
    DestroyReplacement(controls);
    controls->replacement = static_cast<ControlsHandler*>(handler);
}

void ControlsNode::Destroy(u32 destroyFlags)
{
    vtable = g_ControlsNodeVTable;
    DestroyReplacement(this);
    handler.Destroy(DestroyOnly);
    vtable = g_GameNodeBaseVTable;
    GameNode::Destroy(destroyFlags);
}

u32 ControlsNode::Kind()
{
    return NodeControls;
}

void ControlsNode::Step(TimeClock*, u32)
{
    DestroyReplacement(this);
    replacement = nullptr;
    bits.motionDriven = 0;
    handler.Reset();
}

u32 ControlsNode::Update(TimeClock* clock)
{
    if (clock->flags.running != 0)
    {
        if (bits.motionDriven != 0)
        {
            Vector4 velocity = *FrameMove(owner);
            f32 inverse = 1.0f / (static_cast<f32>(static_cast<s32>(clock->advance)) * g_SecondsPerClockUnit);
            velocity.x *= inverse;
            velocity.y *= inverse;
            velocity.z *= inverse;
            handler.MoveBy(clock, &velocity, owner);
        }
        else if (pad != nullptr)
        {
            auto* follow = static_cast<FollowNode*>(GetGameNode(&owner->nodes, NodeFollow));
            ControlsHandler* controls = replacement != nullptr ? replacement : &handler;
            controls->FrameVirtual(clock, pad, owner);
            controls->ReadButtons(pad, owner);
            FollowCameraReadPad(&follow->camera, pad);
        }
    }

    return GameNode::Update(clock);
}

u32 ControlsNode::Type()
{
    return ControlsType;
}

FollowNode* ConstructFollowNode(FollowNode* node, ChunkEntry* chunk)
{
    GameNode::Construct(node);
    node->chunk = chunk;
    node->cameraInstance = nullptr;
    node->vtable = g_FollowNodeVTable;
    ConstructFollowCamera(&node->camera);
    node->bits.value = 0;
    return node;
}

void RestoreCameraDefaults(FollowNode* node)
{
    auto* player = static_cast<PlayerNode*>(GetGameNode(&node->owner->nodes, NodeCharacter));
    RestoreFollowCameraDefaults(&node->camera, player->character);
}

InstanceContext* FollowNode::MakeCamera(ChunkData* chunk)
{
    AssignReference(&cameraInstance, MakeCameraInstance(chunk, nullptr));
    static_cast<InstanceContext*>(FollowedOf(this))->clockIndex = FirstClock;
    return static_cast<InstanceContext*>(FollowedOf(this));
}

void FollowNode::StopFollowing()
{
    UnregisterNode(owner, 0, this);
    ReferencedObject* object = FollowedOf(this);
    if (object != nullptr)
    {
        CallVirtual<u32>(object, object->vtable, ReferencedObject::SleepSlot);
    }
}

void FollowNode::Destroy(u32 destroyFlags)
{
    vtable = g_FollowNodeVTable;
    ReleaseFollowed(this);
    DestroyFollowCamera(&camera, DestroyOnly);
    RemoveReference(&cameraInstance);
    vtable = g_GameNodeBaseVTable;
    GameNode::Destroy(destroyFlags);
}

void FollowNode::SetOwner(InstanceContext* instance)
{
    ChunkDataReference* data = chunk->data;
    ChunkData* chunkData = data != nullptr ? data->chunk : nullptr;
    GameNode::SetOwner(instance);
    RestartCamera(this, chunkData);
}

u32 FollowNode::CanChangeChunk(ChunkData*, ChunkLinkData* link)
{
    if (link->flags.linkedRm2Loaded == 0)
    {
        return 0;
    }

    std::uintptr_t followed = reinterpret_cast<std::uintptr_t>(FollowedOf(this));
    if (reinterpret_cast<const ReferencedObjectFlags*>(followed + offsetof(ReferencedObject, flags))->movesBetweenChunks)
    {
        return 0;
    }

    return static_cast<InstanceContext*>(FollowedOf(this))->ChangeChunk(link) != nullptr;
}

u32 FollowNode::Kind()
{
    return NodeFollow;
}

void FollowNode::LeftChunk(u32)
{
    ReleaseFollowed(this);
}

void FollowNode::Step(TimeClock* clock, u32)
{
    ChunkData* chunk = owner->chunk;
    if (chunk == nullptr)
    {
        return;
    }

    time = clock->time;
    RestartCamera(this, chunk);
}

u32 FollowNode::Update(TimeClock* clock)
{
    GameProgress& progress = g_AgentNodesGameController->progress;
    InstanceContext* player = progress.Instance(progress.play.character);
    if (player != owner && player != nullptr)
    {
        StopFollowing();
        return GameNode::Update(clock);
    }

    auto* playerNode = static_cast<PlayerNode*>(GetGameNode(&owner->nodes, NodeCharacter));
    PlayerCharacter* character = playerNode->character;
    if (clock->flags.running == 0)
    {
        bits.unused0 = 1;
        return GameNode::Update(clock);
    }

    unused760 -= static_cast<f32>(static_cast<s32>(clock->advance)) * g_SecondsPerClockUnit;
    if (unused760 < 0.0f)
    {
        unused760 = 0.0f;
    }

    StepFollowCamera(&camera, clock, character, static_cast<InstanceContext*>(cameraInstance->object));
    bits.unused0 = 0;
    return GameNode::Update(clock);
}

u32 FollowNode::Type()
{
    return FollowType;
}

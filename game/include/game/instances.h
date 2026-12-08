#pragma once

#include "common.h"
#include "game/controls.h"
#include "game/layout.h"
#include "game/math.h"
#include "game/place.h"
#include "game/properties.h"
#include "game/reference.h"
#include "game/string.h"

struct ChunkLights;
struct GameOGI;
struct Light;
struct GamePad;
struct InstanceContext;
struct OgiAnimator;
struct PlayerCharacter;
struct TimeClock;

enum NodeKind : u32
{
    NodeMovement = 0x0,
    NodeObject = 0x1,
    NodeModel = 0x3,
    NodeDynamicScenery = 0x4,
    NodeRigidBody = 0x5,
    NodeAttachments = 0x6,
    NodeMessageTrigger = 0x7,
    NodeCameraTrigger = 0x8,
    NodeCameraLens = 0x9,
    NodeShadow = 0xA,
    NodeControls = 0xB,
    NodeCharacter = 0xC,
    NodeCrate = 0xD,
    NodePickup = 0xE,
    NodeCreature = 0xF,
    NodeGenericObject = 0x10,
    NodeGrabbable = 0x11,
    NodePayGate = 0x12,
    NodeGraple = 0x13,
    NodeProjectile = 0x14,
    NodeUnusedObjectType = 0x15,
    NodeFollow = 0x16,
};

constexpr u32 ObjectNodeKinds = 1u << NodeObject;
constexpr u32 SolidObjectNodeKinds =
    1u << NodeDynamicScenery | 1u << NodeCrate | 1u << NodeCreature | 1u << NodeGenericObject | 1u << NodePayGate;
constexpr u32 SolidNodeKinds = SolidObjectNodeKinds | 1u << NodeCharacter;
constexpr u32 SolidOrProjectileNodeKinds = SolidNodeKinds | 1u << NodeProjectile;
constexpr u32 DamageableNodeKinds = 1u << NodeCharacter | 1u << NodeCrate | 1u << NodePickup | 1u << NodeCreature |
                                    1u << NodeGenericObject | 1u << NodePayGate;

union GameNodeFlags
{
    u16 value;
    struct
    {
        u16 keepsTime : 1;
        u16 listed : 1;
        u16 unused2 : 14;
    };
};
CHECK_SIZE(GameNodeFlags, 2);

class GameNode
{
public:
    enum Slot : u32
    {
        HandleEventSlot = 1,
        DestroySlot = 2,
        SetOwnerSlot = 3,
        CanChangeChunkSlot = 4,
        KindSlot = 5,
        LeftChunkSlot = 6,
        StepSlot = 7,
        UpdateSlot = 8,
        RemovedSlot = 9,
    };

    static constexpr u16 AnyNearDistance = 0xFFFF;

    InstanceContext* owner;
    GameNodeFlags flags;
    u16 nearDistance;
    u32 time;
    GameNode* previous;
    GameNode* next;
    const GccVTableEntry* vtable;

    static GameNode* Construct(GameNode* node) RETAIL(InitGameNode_);
    void HandleEvent(Reference** event) RETAIL(FUN_00192588);
    void Destroy(u32 destroyFlags) RETAIL(DestroyNode_);
    void SetOwner(InstanceContext* instance) RETAIL(SetContextIfNone);
    u32 CanChangeChunk(struct ChunkData* from, struct ChunkLinkData* link) RETAIL(FUN_0019a328);
    void LeftChunk(u32 way) RETAIL(FUN_0019a330);
    void Step(TimeClock* clock, u32 way) RETAIL(FUN_0019a338);
    u32 Update(TimeClock* clock) RETAIL(UpdateNode);
    void Removed() RETAIL(FUN_0019a348);
};
CHECK_SIZE(GameNode, 0x18);

struct NodeList
{
    static constexpr u32 Kinds = 24;

    u32 mask;
    GameNode* nodes[Kinds];

    static NodeList* Construct(NodeList* list) RETAIL(FUN_00192608);
    void Destroy(u32 destroyFlags) RETAIL(DestroyNodesList);
    void LeftChunk(u32 way) RETAIL(FUN_001926c8);
    void Step(TimeClock* clock, u32 way) RETAIL(FUN_00192738);
    u32 Add(GameNode* node) RETAIL(AttachNodeToContext);
    u32 Remove(GameNode* node) RETAIL(FUN_00192830);
};
CHECK_SIZE(NodeList, 0x64);

struct QueuedEvent
{
    Reference* event;
    QueuedEvent* previous;
    QueuedEvent* next;
};

union InstancePlacementFlags
{
    u32 value;
    struct
    {
        u32 stays : 1;
        u32 unused1 : 31;
    };
};
CHECK_SIZE(InstancePlacementFlags, 4);

struct alignas(16) InstancePlacement
{
    Vector4 rotation;
    Vector4 position;
    InstancePlacementFlags flags;
    String chunk;

    static InstancePlacement* Construct(InstancePlacement* placement, struct ChunkData* chunk) RETAIL(FUN_001958c8);
    InstancePlacement* Assign(const InstancePlacement* other) RETAIL(FUN_001959a8);
    void Take(InstanceContext* instance, u32 stays) RETAIL(FUN_00195a08);
    void TakeInChunk(InstanceContext* instance, struct ChunkData* chunk, u32 stays) RETAIL(FUN_00195b28);
    void Apply(InstanceContext* instance) RETAIL(FUN_00195c38);
};
CHECK_SIZE(InstancePlacement, 0x30);

extern "C"
{
    InstancePlacement* CopyInstancePlacement(InstancePlacement* placement, const InstancePlacement* other) RETAIL(FUN_00195938);
}

struct InstancePlaces
{
    static constexpr u32 MostPlaces = 8;

    u32 count;
    String lastChunk;
    InstancePlacement places[MostPlaces];
};
CHECK_SIZE(InstancePlaces, 0x190);

struct NodeIterator
{
    const GccVTableEntry* vtable;
    NodeList* list;
    u32 index;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0019a658);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_0019a628);
    void First() RETAIL(FUN_0019a688);
    u32 IsDone() RETAIL(HasNodeSpaceInList);
    GameNode** Current() RETAIL(FUN_0019a6f0);
    void Next() RETAIL(FUN_0019a708);
};

struct ChunkInstances
{
    InstanceContext* sleeping;
    u8 steppingKind;
    u8 unused05[3];
    GameNode* nodes[NodeList::Kinds];

    static ChunkInstances* Construct(ChunkInstances* chunkInstances) RETAIL(FUN_001991a0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001991d8);
    u32 HasNoNodes() RETAIL(FUN_00199170);
    u32 IsEmpty() RETAIL(FUN_00199a70);
    u32 AddNode(GameNode* node) RETAIL(FUN_001993b0);
    u32 RemoveNode(GameNode* node) RETAIL(FUN_00199430);
    void AddNodes(InstanceContext* instance) RETAIL(FUN_00198ec0);
    void RemoveNodes(InstanceContext* instance) RETAIL(FUN_00199018);
    u32 WakeInstance(InstanceContext* instance) RETAIL(FUN_00199200);
    u32 SleepInstance(InstanceContext* instance) RETAIL(FUN_00199260);
    u32 AddInstance(InstanceContext* instance) RETAIL(FUN_001992c0);
    u32 RemoveInstance(InstanceContext* instance) RETAIL(FUN_00199320);
    void ReleaseInstance(InstanceContext* instance) RETAIL(FUN_00199380);
    void MakeGlobal(u32 way, InstanceContext* instance) RETAIL(FUN_00199508);
    void MakeGlobalWhere(u32 way, const u32* filter) RETAIL(FUN_00199558);
    u32 Update(struct GameTimeController* clock, void* clocks, s32 kindMask) RETAIL(FUN_00199848);
    void Release() RETAIL(FUN_001997d0);
};
CHECK_SIZE(ChunkInstances, 0x68);

struct InstanceIds
{
    static constexpr u32 MostIds = 256;

    struct Entry
    {
        InstanceContext* instance;
        InstanceContext* spawner;
    };

    Entry entries[MostIds];
    u16 count;

    static InstanceIds* Construct(InstanceIds* ids) RETAIL(FUN_00199bf0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00199c48);
    void Add(InstanceContext* instance) RETAIL(FUN_00199ca0);
    void Remove(InstanceContext* instance) RETAIL(FUN_00199cd8);
};
CHECK_OFFSET(InstanceIds, count, 0x800);

struct InstanceContext : ReferencedObject
{
    static constexpr u32 SoundSeenLimit = 0x1FA4;
    static constexpr u32 NeverSeen = 0xFFFFFF;
    static constexpr s32 NoId = -1;

    Vector4 box;
    InstanceContext* parent;
    NodeList nodes;
    QueuedEvent* events;
    InstancePlaces* places;
    InstanceContext* previous;
    InstanceContext* next;
    InstanceContext* cellPrevious;
    InstanceContext* cellNext;
    union
    {
        u32 seenWord;
        struct
        {
            u32 seen : 24;
            u32 clockIndex : 8;
        };
    };
    s32 id;

    static InstanceContext* Construct(InstanceContext* instance) RETAIL(FUN_001979f0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00197ab8);
    void LeaveChunk(u32 way) RETAIL(FUN_00197b88);
    void Step(TimeClock* clocks, u32 way) RETAIL(FUN_00197bb8);
    u32 Wake() RETAIL(FUN_00197c58);
    u32 Sleep() RETAIL(FUN_00197c98);
    u32 Release() RETAIL(FUN_00197d00);
    void StepQueued() RETAIL(FUN_00197fa8);
    struct ChunkData* ChangeChunk(struct ChunkLinkData* link) RETAIL(FUN_00197de0);
    void ClearEvents() RETAIL(FUN_00198328);
};
CHECK_OFFSET(InstanceContext, box, 0xC0);
CHECK_OFFSET(InstanceContext, nodes, 0xD4);
CHECK_OFFSET(InstanceContext, events, 0x138);
CHECK_OFFSET(InstanceContext, seenWord, 0x150);
CHECK_SIZE(InstanceContext, 0x160);

union MovementNodeBits
{
    u32 value;
    struct
    {
        u32 carries : 1;
        u32 captured : 1;
        u32 unused2 : 30;
    };
};
CHECK_SIZE(MovementNodeBits, 4);

struct MovementNode : GameNode
{
    static constexpr u32 ClassId = 0x1309;

    f32 seconds;
    MovementNodeBits bits;
    Matrix4x4 previousMatrix;
    Matrix4x4 matrix;

    Matrix4x4* PreviousMatrix() RETAIL(FUN_00192af0);
    Matrix4x4* CurrentMatrix() RETAIL(FUN_00192b38);
    f32 Seconds() RETAIL(FUN_00192b80);
    void Capture() RETAIL(CaptureMovementNodeTransform);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001929d8);
    u32 Update(TimeClock* clock) RETAIL(FUN_00192a00);
    u32 Kind() RETAIL(GetNodeIndex_0019A7D8);
    u32 GetClassId() RETAIL(FUN_0019a7e0);
};
CHECK_OFFSET(MovementNode, previousMatrix, 0x20);
CHECK_OFFSET(MovementNode, matrix, 0x60);
CHECK_SIZE(MovementNode, 0xA0);

extern "C"
{
    extern const GccVTableEntry g_MovementNodeVTable[] RETAIL(UnkMatricesNode__Methods);
    GameNode* ConstructMovementNode(void* node) RETAIL(InitMovementNode);
    void MovementVelocity(MovementNode* node, Vector4* velocity) RETAIL(GetMovementNodeDelta);
}

union ModelNodeBits
{
    u32 value;
    struct
    {
        u32 unseen : 24;
        u32 ogiChanged : 1;
        u32 alwaysAnimated : 1;
        u32 matricesMade : 1;
        u32 solid : 1;
        u32 unused28 : 4;
    };
};
CHECK_SIZE(ModelNodeBits, 4);

struct ModelNode : GameNode
{
    static constexpr u32 ClassId = 0x141E;

    ModelNodeBits bits;
    GameOGI* ogi;
    GameOGI* drawnOgi;
    OgiAnimator* animator;
    OgiAnimator* drawnAnimator;
    Light* lighting;

    static ModelNode* Construct(ModelNode* node) RETAIL(InitOgiNode);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001a1818);
    void SetOwner(InstanceContext* instance) RETAIL(FUN_001a18b8);
    u32 Kind() RETAIL(GetNodeIndex_001A0280);
    void Step(TimeClock* clock, u32 way) RETAIL(FUN_001a1910);
    u32 Update(TimeClock* clock) RETAIL(FUN_0019e5d0);
    u32 GetClassId() RETAIL(FUN_001a0288);
    void SetOgi(GameOGI* ogi, u32 reactJoints, u32 exitPoints) RETAIL(SetInstanceOGI_);
    void AttachCollision() RETAIL(FUN_001a1960);
    void SetSolid(u32 solid) RETAIL(FUN_001a1990);
    void Draw(const Matrix4x4* matrix, const Matrix4x4* chunkMatrix, ChunkLights* lights, u32 mode) RETAIL(FUN_001a1a00);
};
CHECK_SIZE(ModelNode, 0x30);

struct PlayerNode : GameNode
{
    PlayerCharacter* character;
};
CHECK_OFFSET(PlayerNode, character, 0x18);

union ControlsNodeBits
{
    u32 value;
    struct
    {
        u32 motionDriven : 1;
        u32 unused1 : 31;
    };
};
CHECK_SIZE(ControlsNodeBits, 4);

struct ControlsNode : GameNode
{
    GamePad* pad;
    CharacterControls handler;
    ControlsHandler* replacement;
    ControlsNodeBits bits;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0017b2b0);
    u32 Kind() RETAIL(GetNodeIndex_0017B208);
    void Step(TimeClock* clock, u32 way) RETAIL(FUN_0017b380);
    u32 Update(TimeClock* clock) RETAIL(FUN_00172528);
    u32 Type() RETAIL(FUN_0017b210);
};
CHECK_OFFSET(ControlsNode, pad, 0x18);
CHECK_OFFSET(ControlsNode, replacement, 0x2C);
CHECK_SIZE(ControlsNode, 0x34);

extern "C"
{
    ControlsNode* ConstructControlsNode(void* node) RETAIL(CreateButtonBindingsNode);
    void ReplaceControlsHandler(ControlsNode* controls, void* handler) RETAIL(FUN_0017b330);
}

class AgentPart;
struct InstanceCreator;

union AgentEventFlags
{
    u32 value;
    struct
    {
        u32 eventsOff : 1;
        u32 unused1 : 31;
    };
};
CHECK_SIZE(AgentEventFlags, 4);

constexpr u16 NoInstanceId = 0xFFFF;

class Agent
{
public:
    enum Slot : u32
    {
        ApplyStateSlot = 1,
        DestroySlot = 2,
        IsCrateSlot = 3,
        StartFallSlot = 4,
        UnsupportedSlot = 5,
        CollidedSlot = 7,
        BumpedSlot = 8,
        ContactSlot = 9,
        CanChangeChunkSlot = 10,
        VelocitySlot = 11,
        IsCharacterSlot = 12,
        RecoverSlot = 13,
        CollisionCenterSlot = 14,
        FreezeSlot = 15,
        UnfreezeSlot = 16,
        PlayRideSoundSlot = 17,
        LeaveFootprintsSlot = 18,
        TouchedSlot = 19,
        AttackedSlot = 20,
        LaunchSlot = 21,
        FrameSlot = 22,
    };

    static constexpr u32 Counters = 4;
    static constexpr s32 CounterMax = 0xFF;

    InstanceContext* instance;
    u16 spawnScript;
    u16 objectId;
    struct GameObject* object;
    PropertyHolder* properties;
    AgentPart* part;
    u16 chunkIndex;
    u16 id;
    u8 counters[Counters];
    AgentEventFlags eventFlags;
    ContactMessage contact;
    const GccVTableEntry* vtable;
    u8 unused44[0x60 - 0x44];

    static Agent* Construct(Agent* agent, InstanceCreator* creator, PropertyHolder* holder, AgentPart* part)
        RETAIL(FUN_002631f0);
    void ApplyState(u32 way) RETAIL(RETURN_BACK);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002632f0);
    void ClearCounters() RETAIL(FUN_00263410);
    void Nothing6() RETAIL(FUN_00262380);
    u32 Collided(void* other, const Vector4* point, const Vector4* impulse) RETAIL(FUN_00262388);
    void Bumped(InstanceContext* other, const Vector4* motion, const Vector4* normal) RETAIL(FUN_00262390);
    void Contact(const ContactMessage* message, InstanceContext* sender, u32 physical) RETAIL(FUN_00262398);
    u32 CanChangeChunk(struct ChunkData* from, struct ChunkLinkData* link) RETAIL(FUN_002623a0);
    u32 IsCharacter() RETAIL(FUN_002623a8);
    void Recover() RETAIL(FUN_002623b0);
    void CollisionCenter(Vector4* center) RETAIL(FUN_00263630);
    void Freeze() RETAIL(FUN_002623b8);
    void Unfreeze() RETAIL(FUN_002623c0);
    void PlayRideSound() RETAIL(FUN_002623c8);
    void LeaveFootprints(u32 kind) RETAIL(FUN_002623d0);
};
CHECK_OFFSET(Agent, properties, 0xC);
CHECK_OFFSET(Agent, id, 0x16);
CHECK_OFFSET(Agent, contact, 0x20);
CHECK_OFFSET(Agent, vtable, 0x40);
CHECK_SIZE(Agent, 0x60);

struct AgentNode : GameNode
{
    Agent* agent;
};
CHECK_SIZE(AgentNode, 0x1C);

extern "C"
{
    AgentNode* ConstructAgentNode(AgentNode* node, Agent* agent) RETAIL(FUN_0017a978);
    AgentNode* ConstructCharacterNode(AgentNode* node, Agent* agent) RETAIL(FUN_0017ac08);
    AgentNode* ConstructCrateNode(AgentNode* node, Agent* agent) RETAIL(FUN_0017ac50);
    AgentNode* ConstructPickupAgentNode(AgentNode* node, Agent* agent) RETAIL(FUN_0017b140);
    AgentNode* ConstructCreatureNode(AgentNode* node, Agent* agent) RETAIL(FUN_0017ad18);
    AgentNode* ConstructGenericObjectNode(AgentNode* node, Agent* agent) RETAIL(FUN_0017aea8);
    AgentNode* ConstructGrabbableNode(AgentNode* node, Agent* agent) RETAIL(FUN_0017ab90);
    AgentNode* ConstructPayGateNode(AgentNode* node, Agent* agent) RETAIL(FUN_0017af70);
    AgentNode* ConstructGrapleNode(AgentNode* node, Agent* agent) RETAIL(FUN_0017ade0);
    u32 IsHookGrabbable(AgentNode* node) RETAIL(FUN_0017abd8);
    Vector4* GrabbableLandingPoint(AgentNode* node, ObjectPlace* place) RETAIL(FUN_00172358);
    InstancePlaces* ConstructInstancePlaces(InstancePlaces* places, InstanceContext* instance, struct ChunkData* chunk)
        RETAIL(FUN_001987f8);
    InstancePlaces* MakeInstancePlaces(InstanceContext* instance, struct ChunkData* chunk) RETAIL(FUN_001985d0);
    u32 KeepLoadedPlaces(InstancePlaces* places) RETAIL(FUN_00198628);
    u32 DropPlacesInChunk(InstancePlaces* places, struct ChunkData* chunk) RETAIL(FUN_00198730);
    u32 AddInstancePlace(InstancePlaces* places, InstanceContext* instance, struct ChunkData* chunk) RETAIL(FUN_001988c0);
    void DismissPlaces(InstancePlaces* places, InstanceContext* instance) RETAIL(FUN_00198a18);
    u32 PlacePlacesInChunk(InstancePlaces* places, InstanceContext* instance, struct ChunkData* chunk) RETAIL(FUN_00198a50);
}

union TriggerNodeBits
{
    u32 value;
    struct
    {
        u32 kind : 8;
        u32 instanceCount : 8;
        u32 tellsFirstEntry : 1;
        u32 tellsEveryEntry : 1;
        u32 tellsEntryOrStay : 1;
        u32 tellsExit : 1;
        u32 neverPolled : 1;
        u32 wasEntered : 1;
        u32 unused22 : 10;
    };
};
CHECK_SIZE(TriggerNodeBits, 4);

struct TriggerNode : GameNode
{
    TriggerNodeBits bits;
    s32 checkTicks;
    u32 eventKinds;
    struct ChunkData* chunk;
    u8 unused28[8];
    InstancePlacement placement;
    ReferenceSet inside;
    InstanceContext* instances[(0x170 - 0xE4) / 4];

    static TriggerNode* Construct(TriggerNode* node, struct ChunkData* chunk, class LayoutTrigger* trigger) RETAIL(FUN_001f6028);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001f60d0);
    void AddInstance(InstanceContext* instance) RETAIL(FUN_001f6298);
    void SetOwner(InstanceContext* instance) RETAIL(FUN_001f6160);
    void Reset() RETAIL(FUN_001f61a8);
    u32 Update(TimeClock* clock) RETAIL(FUN_001f5428);
    void Nothing16() RETAIL(FUN_001f5fe0);
    void Compare(const ReferenceSet* now) RETAIL(FUN_001f4ec0);
    void CheckWith(InstanceContext* instance) RETAIL(FUN_001f6208);
};
CHECK_OFFSET(TriggerNode, checkTicks, 0x1C);
CHECK_OFFSET(TriggerNode, chunk, 0x24);

extern "C"
{
    ReferenceSet* GatherTriggerInstances(ReferenceSet* set, struct ChunkData* chunk, u32 kinds, InstanceContext* owner)
        RETAIL(FUN_001f4cd0);
}
CHECK_OFFSET(TriggerNode, placement, 0x30);
CHECK_OFFSET(TriggerNode, inside, 0x60);
CHECK_OFFSET(TriggerNode, instances, 0xE4);
CHECK_SIZE(TriggerNode, 0x170);

struct GameEvent;

union MessageTriggerBits
{
    u16 value;
    struct
    {
        u16 forceOn : 1;
        u16 anyCharacter : 1;
        u16 unused2 : 14;
    };
};
CHECK_SIZE(MessageTriggerBits, 2);

struct MessageTriggerNode : TriggerNode
{
    Vector4 force;
    MessageTriggerBits messageBits;
    u16 messages[4];
    GameEvent* events[4];
    u32 unused19C;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00209e38);
    u32 Kind() RETAIL(FUN_00209d30);
    void Reset() RETAIL(FUN_00209de8);
    u32 ItemType() RETAIL(FUN_00209d38);
    void BeginCheck() RETAIL(FUN_00209d60);
    void EnteredFirstTime(InstanceContext* instance) RETAIL(FUN_00209d78);
    void EnteredEveryTime(InstanceContext* instance) RETAIL(FUN_00209db0);
    void EnteredOrStayed(InstanceContext* instance) RETAIL(FUN_00207c00);
    void Left(InstanceContext* instance) RETAIL(FUN_00207ee0);
    GameEvent* Tell(u16 message, InstanceContext* instance, GameEvent* event) RETAIL(CreateTriggerEvent);
};
CHECK_OFFSET(MessageTriggerNode, messageBits, 0x180);
CHECK_OFFSET(MessageTriggerNode, events, 0x18C);
CHECK_SIZE(MessageTriggerNode, 0x1A0);

extern "C"
{
    TriggerNode* ConstructMessageTriggerNode(void* node, struct ChunkData* chunk, class LayoutTrigger* trigger)
        RETAIL(InitTriggerNode);
}

struct CameraNode : TriggerNode
{
    static constexpr u32 TypeId = 0x1C01;

    struct MainCamera* camera;
    struct CameraEvent* event;
    u8 unused178[0x180 - 0x178];

    static CameraNode* Construct(CameraNode* node, struct ChunkData* chunk, class CameraTrigger* trigger) RETAIL(InitCameraNode);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027e440);
    u32 Kind() RETAIL(FUN_0027b7e8);
    u32 Type() RETAIL(FUN_0027b7f0);
    void ForgetEvent() RETAIL(FUN_0027e3c8);
    void EnteredFirstTime(InstanceContext* instance) RETAIL(FUN_0027e3d0);
    void EnteredEveryTime(InstanceContext* instance) RETAIL(FUN_0027e3d8);
    void Left(InstanceContext* instance) RETAIL(FUN_0027e3e0);
    void EnteredOrStayed(InstanceContext* entering) RETAIL(FUN_0027aa80);
};
CHECK_OFFSET(CameraNode, event, 0x174);
CHECK_SIZE(CameraNode, 0x180);

struct FollowNode;

constexpr u32 AttachNode = 1;

extern "C"
{
    extern const GccVTableEntry g_GameNodeVTable[] RETAIL(GameNode_Methods);
    extern const GccVTableEntry g_InstanceContextVTable[] RETAIL(InstanceContext_methods);
    extern const GccVTableEntry g_CameraNodeVTable[] RETAIL(CameraNode_Methods);
    extern const GccVTableEntry g_ModelNodeVTable[] RETAIL(OgiNode_Methods);

    void* GetGameNode(NodeList* nodes, u32 kind) RETAIL(GetGameNode_);
    extern InstanceContext* g_DrawnInstances[1024] RETAIL(G_InstanceContextCache_);
    extern s32 g_DrawnInViewCount RETAIL(G_InstanceContextListIndex);
    extern s32 g_DrawnClippedEnd RETAIL(G_InstanceContextListEndIndex);
    extern s32 g_DrawnInstanceCount RETAIL(D_0030AC9C);
    void DrawInstanceModel(InstanceContext* instance, const Matrix4x4* chunkMatrix, ChunkLights* lights, u32 mode)
        RETAIL(FUN_001fe290);
    void DrawQueuedInstances() RETAIL(FUN_001fe358);
    void ReleaseEvent(Reference** event) RETAIL(FUN_0011e890);
    TimeClock* GetContextClock(InstanceContext* instance) RETAIL(GetContextClock);
    extern InstanceContext* g_InstancesToFree RETAIL(D_00309B94);
    extern InstanceContext* g_GlobalInstances RETAIL(G_InstContext2);
    extern u32 g_ResetWay RETAIL(D_00309B98);
    extern GameNode* g_NodesToFree RETAIL(g_GameNodeList);
    extern GameNode* g_NodesTakenOut[] RETAIL(D_003D3F40);
    extern u32 g_NodesTakenOutCount RETAIL(D_00309BA0);
    extern u8 g_StepKinds[] RETAIL(D_003D3F28);
    extern u32 g_StepKindCount RETAIL(G_SizeOfByteArrayAt_0x3D3F28_0x18);
    extern const GccVTableEntry g_NodeIteratorVTable[] RETAIL(NodeRelatedStruct_Methods);
    extern const GccVTableEntry g_NodeIteratorBaseVTable[] RETAIL(D_002F6140);
    s32 StepIndexOf(u32 kind) RETAIL(FUN_00198b78);
    void FreeInstance(InstanceContext* instance) RETAIL(FUN_00199a20);
    extern ReferenceArray g_InstancesWithEvents RETAIL(G_UnkResourceTable);
    u32 FreeOne() RETAIL(FUN_00198e38);
    void MakeGlobal(u32 way, InstanceContext* instance) RETAIL(FUN_00199630);
    void StepQueuedObjects() RETAIL(FUN_00198d50);
    void StepQueuedObjects2() RETAIL(FUN_00198e18);
    void DeliverEvents() RETAIL(FUN_00198bc0);
    void DropEvents() RETAIL(FUN_00198c88);
    void UpdateGlobalInstances() RETAIL(FUN_00199720);
    void UpdateInstances() RETAIL(FUN_00199820);
    void FreeAll(u32 way) RETAIL(FUN_00199670);
    void ReleaseGlobalInstances() RETAIL(FUN_001996b0);
    void HandOutEvents(InstanceContext* instance) RETAIL(FUN_00198380);
    u32 ChunkWakeInstance(struct ChunkData* chunk, InstanceContext* instance) RETAIL(FUN_001f2188);
    u32 ChunkSleepInstance(struct ChunkData* chunk, InstanceContext* instance) RETAIL(FUN_001edaf8);
    u32 ChunkReleaseInstance(struct ChunkData* chunk, InstanceContext* instance) RETAIL(FUN_001f2240);
    u32 MoveThroughLink(struct ChunkLinkData* link, InstanceContext* instance) RETAIL(FUN_001f0160);
    u32 LinkedChunkTakeInstance(struct ChunkLinkData* link, InstanceContext* instance) RETAIL(FUN_001f0130);
    u32 ReleasePlaces(InstancePlaces* places, InstanceContext* instance) RETAIL(FUN_00198938);
    extern struct InstanceIds* g_InstanceIds RETAIL(D_00309B8C);
    void InitStepKinds() RETAIL(FUN_00199aa0);
    u32 InsertStepKindBefore(u32 kind, u32 before) RETAIL(FUN_00199ae0);
    u32 InsertStepKindAfter(u32 kind, u32 after) RETAIL(FUN_00199b60);
    u32 FreeOneAgain() RETAIL(FUN_00199a00);
    u32 HasParent(InstanceContext* instance, InstanceContext* other) RETAIL(FUN_00198178);
    void SetObjectPlace(ReferencedObject* object, const ObjectPlace* place) RETAIL(FUN_001978b0);
    void* UpdateInstanceChunk(InstanceContext* instance) RETAIL(FUN_00198138);
    struct ChunkData* ChunkUpdateInstanceChunk(struct ChunkData* chunk, InstanceContext* instance) RETAIL(FUN_001ede20);
    void* UpdateObjectMatrix(ReferencedObject* object) RETAIL(FUN_001978e0);
    void ListPushFront(void* node, void** head, u32 previous, u32 next) RETAIL(FUN_0019a088);
    void ListRemove(void* node, void** head, u32 previous, u32 next) RETAIL(FUN_0019a0c8);
    void InstanceListPushFront(void* node, void** head, u32 previous, u32 next) RETAIL(FUN_0019a140);
    void NodeListPushFront(void* node, void** head, u32 previous, u32 next) RETAIL(AddGameNodeToList);
    void NodeListRemove(void* node, void** head, u32 previous, u32 next) RETAIL(UnloadNode);
    u32 RemoveNode(InstanceContext* instance, void* node) RETAIL(FUN_00197c10);
    void FreeNode(void* node) RETAIL(FUN_00199a48);
    u32 RegisterNode(InstanceContext* instance, u32 attach, void* node) RETAIL(FUN_00197918);
    u32 UnregisterNode(InstanceContext* instance, u32 detach, void* node) RETAIL(FUN_00197990);
    u32 MoveToChunk(struct ChunkData* chunk, ReferencedObject* object) RETAIL(FUN_001ed918);
    AgentNode* AgentNodeOf(InstanceContext* instance) RETAIL(FUN_001721a8);
    AgentNode* AgentNodeOf2(InstanceContext* instance) RETAIL(FUN_00172280);
    u32 RunAgentEvent(Agent* agent, u32 event, u32 originator, u32 force, u32 runner) RETAIL(ExecuteEvent);
    void StartAgentBehaviour(Agent* agent, const u16* starter, InstanceContext* originator, u32 force, u32 runner)
        RETAIL(FUN_00261488);
    void SetAgentModel(Agent* agent, struct GameResources* resources) RETAIL(FUN_00261610);
    void RestartAgent(Agent* agent) RETAIL(FUN_002634c8);
    void AgentTakeResources(Agent* agent, struct GameResources* resources) RETAIL(FUN_00263390);
    void AgentStep(Agent* agent, struct GameResources* resources, TimeClock* clock, u32 way) RETAIL(FUN_00263428);
    void LinkToAgent(Agent* agent, InstanceContext* linked, u32 kept) RETAIL(FUN_00263550);
    u32 AttachToAgent(Agent* agent, InstanceContext* instance, u32 flags, u32 exitPoint, const Matrix4x4* offset)
        RETAIL(FUN_00263598);
    void SetComebackPlacement(void* node, const InstancePlacement* placement) RETAIL(FUN_0023d510);
    void ClearComebackPlacement(void* node) RETAIL(FUN_0023d4c0);
}

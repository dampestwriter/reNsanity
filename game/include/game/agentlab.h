#pragma once

#include "abi.h"
#include "common.h"
#include "game/string.h"
#include "gcc2.h"

class Stream;
struct ResourceTable;

enum AgentLabClassId : u32
{
    GraphStateClassId = 0x1800,
    GraphDataClassId = 0x1801,
    ScriptClassId = 0x1802,
    StarterClassId = 0x1803,
    GraphClassId = 0x1804,
    StateBodyClassId = 0x1805,
    CommandClassId = 0x1806,
    ConditionClassId = 0x1807,
    ControlPacketClassId = 0x1808,
    CallConventionClassId = 0x1809,
    UnusedNonesClassId = 0x180C,
    UnusedZerosClassId = 0x180E,
    AiPositionClassId = 0x180F,
    AiPathClassId = 0x1810,
    UnusedBlockClassId = 0x1811,
};

constexpr u16 NoScriptId = 0xFFFF;

union ScriptResourceBits
{
    u32 value;
    struct
    {
        u32 id : 16;
        u32 priority : 8;
        u32 resolved : 1;
        u32 unused25 : 7;
    };
};
CHECK_SIZE(ScriptResourceBits, 4);

struct ScriptResource
{
    enum Slot : u32
    {
        DestroySlot = 1,
        IdSlot = 2,
        ResolveSlot = 3,
    };

    u32 header;
    s32 resourceId;
    ScriptResourceBits bits;
    String name;
    const GccVTableEntry* vtable;

    static ScriptResource* Construct(ScriptResource* script) RETAIL(InitGenericScriptInfo);
    void Destroy(u32 destroyFlags) RETAIL(DestroyGenericScriptInfo_);
    u16 Id() RETAIL(GetScriptId);
    void Resolve() RETAIL(SetFlagField);
    void Read(Stream* stream) RETAIL(FUN_00208d70);
    void Write(Stream* stream) RETAIL(FUN_00208dc0);
    u32 ItemType() RETAIL(FUN_00208878);
};
CHECK_OFFSET(ScriptResource, vtable, 0x18);
CHECK_SIZE(ScriptResource, 0x1C);

enum Assignee : u32
{
    AssignMe = 0,
    AssignLinkedObject = 2,
    AssignGlobalAgent = 3,
    AssignHumanPlayer = 4,
    AssignOriginator = 8,
    AssignNone = 0xF,
};

union CallConventionBits
{
    u32 value;
    struct
    {
        u32 assignee : 4;
        u32 unused4 : 4;
        u32 unused8 : 4;
        u32 unused12 : 4;
        u32 argument : 16;
    };
};
CHECK_SIZE(CallConventionBits, 4);

struct CallConvention
{
    static constexpr u16 NoArgument = 0xFFFF;

    CallConventionBits bits;

    void SetDefaults() RETAIL(FUN_00220760);
    void Read(Stream* stream) RETAIL(ReadAssignerConvention);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002207a0);
};

struct Assigner
{
    CallConvention* convention;
    union
    {
        s32 graphIndex;
        struct GraphData* graph;
    };

    void Read(Stream* stream) RETAIL(ReadStarterAssigner);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002097d8);
};
CHECK_SIZE(Assigner, 8);

struct ScriptStarter : ScriptResource
{
    union
    {
        u32 assignerCountWord;
        struct
        {
            u8 assignerCount;
            u8 unused1D[3];
        };
    };
    Assigner* assigners[7];

    static ScriptStarter* Construct(ScriptStarter* starter) RETAIL(FUN_002095e8);
    void Destroy(u32 destroyFlags) RETAIL(DestroyHeaderScript);
    void Resolve(ResourceTable* scripts) RETAIL(LoadMajorScriptData);
    void Read(Stream* stream) RETAIL(ReadHeaderScript);
    u32 ItemType() RETAIL(FUN_00208890);
    u32 IsStarter() RETAIL(IsHeader);
};
CHECK_OFFSET(ScriptStarter, assignerCount, 0x1C);
CHECK_SIZE(ScriptStarter, 0x3C);

union ControlPacketSettings
{
    u32 value;
    struct
    {
        u32 space : 3;
        u32 motion : 4;
        u32 landsWhereItIs : 1;
        u32 skipsTurn : 1;
        u32 unused9 : 2;
        u32 acceleration : 2;
        u32 translates : 1;
        u32 rotates : 1;
        u32 unused15 : 1;
        u32 tracksDestination : 1;
        u32 interpolatesAngles : 1;
        u32 yawFaces : 1;
        u32 unused19 : 1;
        u32 orientsPredicts : 1;
        u32 unused21 : 6;
        u32 axes : 3;
        u32 unused30 : 1;
        u32 stalls : 1;
    };
};
CHECK_SIZE(ControlPacketSettings, 4);

struct ControlPacket
{
    enum Space : u32
    {
        WorldSpace = 0,
        InitialSpace = 1,
        CurrentSpace = 2,
        TargetSpace = 3,
        ParentSpace = 4,
        InitialPosition = 5,
        CurrentPosition = 6,
        StoredSpace = 7,
    };

    static constexpr u32 SmoothCurve = 2;

    enum Axes : u32
    {
        NoNatural = 0,
        XNatural = 1,
        YNatural = 2,
        ZNatural = 3,
        AllNatural = 4,
    };

    enum Value : u32
    {
        Selector = 0,
        KeyIndex = 1,
        MoveSpeed = 2,
        TurnSpeed = 3,
        RawPosX = 4,
        Pitch = 7,
        Delay = 10,
        Duration = 11,
        TumbleData = 12,
        RandRange = 15,
        Power = 16,
        Damping = 17,
        AcDist = 18,
        DecDist = 19,
        Bounce = 20,
        SyncUnit = 21,
        JointIndex = 22,
    };

    enum Motion : u32
    {
        NoMotion = 0,
        ConstantVelocity = 1,
        Accelerated = 2,
        Spring = 3,
        Projectile = 4,
        LinearInterpolation = 5,
        SmoothPath = 6,
        FaceDestinationOnly = 7,
        Drive = 8,
        GroundChase = 9,
        AirChase = 10,
        ClimbingChase = 13,
    };

    union ValueSlot
    {
        u8 value;
        struct
        {
            u8 index : 7;
            u8 isProperty : 1;
        };
    };

    static constexpr u32 NoSlot = 0xFF;

    union
    {
        u32 countsWord;
        struct
        {
            u8 slotCount;
            u8 floatCount;
            u16 unused02;
        };
    };
    ControlPacketSettings settings;
    u8* data;

    static ControlPacket* Construct(ControlPacket* packet) RETAIL(FUN_00209150);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00209168);
    void Read(Stream* stream) RETAIL(ReadScriptControlPacket);
    u32 HasByte(u32 index) RETAIL(FUN_002095a8);
    u32 Float(u32 index, f32* value) RETAIL(FUN_00209280);
    u32 Word(u32 index, u32* value) RETAIL(FUN_002092e8);
    u32 Word2(u32 index, u32* value) RETAIL(FUN_00209350);
    u32 GetFloat(u32 index, class PropertyHolder* properties, f32* value) RETAIL(GetFloatFromByteIndexInScriptControlPacket);
    u32 GetInt(u32 index, class PropertyHolder* properties, s32* value) RETAIL(GetIntFromByteIndexInScriptSupport1);
    u32 GetAngle(u32 index, class PropertyHolder* properties, s32* value) RETAIL(GetFlagFromByteIndexInScriptSupport1);
    u32 GetRawAngles(u32 index, s32* angles) RETAIL(FUN_002071f0);
    u32 GetVector(u32 index, class PropertyHolder* properties, struct Vector4* vector) RETAIL(GetVector4FromByteIndexInScriptSupport1);
    u32 GetAngles(u32 index, class PropertyHolder* properties, s32* angles) RETAIL(FUN_00207530);

    ValueSlot SlotOf(u32 index) const
    {
        if (index >= slotCount)
        {
            return {NoSlot};
        }

        u32 slots = data != nullptr ? reinterpret_cast<u32>(data) + floatCount * sizeof(f32) : 0;
        return {*reinterpret_cast<const u8*>(slots + index)};
    }

    const f32* Floats() const
    {
        return reinterpret_cast<const f32*>(data);
    }
};
CHECK_OFFSET(ControlPacket, settings, 0x4);
CHECK_SIZE(ControlPacket, 0xC);

union ScriptCommandBits
{
    u32 value;
    struct
    {
        u32 id : 24;
        u32 hasNext : 1;
        u32 unused25 : 7;
    };
};
CHECK_SIZE(ScriptCommandBits, 4);

struct ScriptCommand
{
    enum Slot : u32
    {
        DestroySlot = 1,
        ExecuteSlot = 3,
        ExecuteOnSlot = 4,
        SizeSlot = 5,
    };

    static constexpr u32 ClassId = CommandClassId;
    static constexpr u32 NoId = 0xFFFFFF;

    ScriptCommandBits bits;
    ScriptCommand* next;
    const GccVTableEntry* vtable;

    void Destroy(u32 destroyFlags) RETAIL(FUN_002083a0);
    void ParseTokens() RETAIL(ScriptCommand_NoOp);
    void ExecuteOn() RETAIL(ScriptCommand_NoOp2);
    u32 GetClassId() RETAIL(ScriptCommand_GetClassId_0x1806);
};
CHECK_SIZE(ScriptCommand, 0xC);

union ScriptConditionBits
{
    u32 value;
    struct
    {
        u32 id : 16;
        u32 inverted : 1;
        u32 parameter : 15;
    };
};
CHECK_SIZE(ScriptConditionBits, 4);

struct ScriptCondition
{
    enum Slot : u32
    {
        DestroySlot = 1,
        CheckSlot = 2,
    };

    static constexpr u32 ClassId = ConditionClassId;

    ScriptConditionBits bits;
    union
    {
        f32 values[3];
        struct
        {
            f32 window;
            f32 threshold;
            f32 weight;
        };
    };
    const GccVTableEntry* vtable;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00122f70);
    u32 GetClassId() RETAIL(FUN_0011e1d8);

    u32 Parameter() const
    {
        return bits.parameter;
    }
};
CHECK_OFFSET(ScriptCondition, threshold, 0x8);
CHECK_SIZE(ScriptCondition, 0x14);

struct GraphState;

union StateBodyBits
{
    u32 value;
    struct
    {
        u32 commandCount : 8;
        u32 restarts : 1;
        u32 hasCondition : 1;
        u32 hasJump : 1;
        u32 hasNext : 1;
        u32 unused12 : 20;
    };
};
CHECK_SIZE(StateBodyBits, 4);

struct StateBody
{
    StateBodyBits bits;
    ScriptCondition* condition;
    union
    {
        s32 jumpIndex;
        GraphState* jump;
    };
    ScriptCommand* commands;
    StateBody* next;

    static StateBody* Construct(StateBody* body) RETAIL(FUN_002088e0);
    void Read(Stream* stream) RETAIL(ReadStateBody);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00208900);
};
CHECK_SIZE(StateBody, 0x14);

union GraphStateBits
{
    u32 value;
    struct
    {
        u32 bodyCount : 5;
        u32 unused5 : 5;
        u32 hasCompletion : 1;
        u32 interrupting : 1;
        u32 childIsSlot : 1;
        u32 unused13 : 1;
        u32 hasPacket : 1;
        u32 hasNext : 1;
        u32 child : 16;
    };
};
CHECK_SIZE(GraphStateBits, 4);

struct GraphState
{
    GraphStateBits bits;
    ControlPacket* packet;
    StateBody* bodies;
    GraphState* next;

    static GraphState* Construct(GraphState* state) RETAIL(FUN_00208df0);
    void Read(Stream* stream, u32 readBodies) RETAIL(LoadScriptState);
    void ReadBodies(Stream* stream) RETAIL(LoadStateBodies);
    void ResolveJumps() RETAIL(LoadStateBodyAddresses);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00208e10);
};
CHECK_SIZE(GraphState, 0x10);

union GraphDataBits
{
    u32 value;
    struct
    {
        u32 id : 16;
        u32 unused16 : 16;
    };
};
CHECK_SIZE(GraphDataBits, 4);

struct GraphData
{
    GraphDataBits bits;
    GraphState* start;
    String name;
    GraphState* states;

    static GraphData* Construct(GraphData* graph) RETAIL(FUN_00208b58);
    void ClearHead() RETAIL(FUN_00208b98);
    void Read(Stream* stream) RETAIL(ReadScriptData);
};
CHECK_SIZE(GraphData, 0x18);

struct ScriptGraph : ScriptResource
{
    GraphData* data;

    void Destroy(u32 destroyFlags) RETAIL(DestroyMajorScript);
    u16 Id() RETAIL(GetScriptId_002088C0);
    void Resolve() RETAIL(SetFlagField_00209C38);
    void Read(Stream* stream) RETAIL(ReadMainScript);
    u32 ItemType() RETAIL(FUN_002088d8);
    u32 IsStarter() RETAIL(IsHeader_002088D0);
};
CHECK_SIZE(ScriptGraph, 0x20);

struct ObjectBuilder
{
    enum Kind : s32
    {
        CommandKind = -10,
        ConditionKind = -11,
    };

    struct Node
    {
        Node* previous;
        Node* next;
        void* factory;
    };

    Node* first;
    Node* last;
    u32 count;
    u32 added;

    static ObjectBuilder* Construct(ObjectBuilder* builder) RETAIL(FUN_00101408);
    void* Build(u32 id, s32 kind) RETAIL(BuildObject);
    void Add(void* factory) RETAIL(FUN_002b5a08);
};
CHECK_SIZE(ObjectBuilder, 0x10);

template <typename T>
T* MakeCommand(T* command, const GccVTableEntry* vtable)
{
    ScriptCommandBits made = {};
    made.id = ScriptCommand::NoId;
    command->bits = made;
    command->next = nullptr;
    command->vtable = vtable;
    return command;
}

template <typename T>
T* MakeCondition(T* condition, u16 id, const GccVTableEntry* vtable)
{
    ScriptConditionBits made = {};
    made.id = id;
    condition->bits = made;
    condition->vtable = vtable;
    return condition;
}

extern "C"
{
    extern const GccVTableEntry g_ScriptCommandVTable[] RETAIL(ScriptCommandInterface_Methods);
    extern const GccVTableEntry g_ScriptConditionVTable[] RETAIL(D_002F0358);
    void* BuildScriptCommand(void* factory, u32 id, s32 kind) RETAIL(BuildScriptCommand);
    void* BuildScriptCondition(void* factory, s32 id, s32 kind) RETAIL(BuildScriptCondition);
    extern const GccVTableEntry g_ScriptVTable[] RETAIL(D_002FCEC8);
    extern const GccVTableEntry g_StarterVTable[] RETAIL(HeaderScript_methods);
    extern const GccVTableEntry g_GraphVTable[] RETAIL(MajorScript_methods);
    extern GraphState* g_StateJumpTable[512] RETAIL(G_ScriptStateJumpTable);
    extern u32 g_StateCount RETAIL(G_StateDepth);
    extern ObjectBuilder* g_ObjectBuilder RETAIL(G_ObjectBuilder_);

    ScriptCommand* ReadCommand(Stream* stream) RETAIL(ReadScriptCommand);
    ScriptCondition* ReadCondition(Stream* stream) RETAIL(ReadScriptCondition);
    void* MakeAgentLabItem(void* builder, u32 classId) RETAIL(FUN_00209ef8);
    void InitUnusedAgentLabSettings() RETAIL(InitSomeUnkownGlobals);
}

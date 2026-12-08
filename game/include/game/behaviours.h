#pragma once

#include "abi.h"
#include "common.h"
#include "game/agentlab.h"
#include "gcc2.h"

class GameNode;
struct Reference;
struct TimeClock;

union BehaviourLevelBits
{
    u32 value;
    struct
    {
        u32 index : 8;
        u32 finished : 1;
        u32 restart : 1;
        u32 unused10 : 6;
        u32 message : 16;
    };
};
CHECK_SIZE(BehaviourLevelBits, 4);

struct BehaviourLevel
{
    GraphData* graph;
    GraphState* state;
    GraphState* entered;
    GraphData* child;
    StateBody* elseBody;
    u32 time;
    BehaviourLevelBits bits;
    const GccVTableEntry* vtable;

    static BehaviourLevel* Construct(BehaviourLevel* level) RETAIL(ConstructExecutionState);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002206e0);
    void Start(GraphData* graph, TimeClock* clock) RETAIL(InitExecutionState);
};
CHECK_SIZE(BehaviourLevel, 0x20);

union StarterReceiversBits
{
    u32 value;
    struct
    {
        u32 priority : 7;
        u32 restartable : 1;
        u32 assignerCount : 4;
        u32 users : 4;
        u32 running : 8;
        u32 unused24 : 8;
    };
};
CHECK_SIZE(StarterReceiversBits, 4);

struct StarterReceivers
{
    ScriptStarter* starter;
    struct InstanceContext* instances[8];
    void* originator;
    StarterReceiversBits bits;

    static StarterReceivers* Construct(StarterReceivers* receivers, ScriptStarter* starter) RETAIL(FUN_00254ad8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00254b28);
    void Reset(ScriptStarter* starter) RETAIL(FUN_00254c40);
    void ReleaseAll(struct BehaviourRunner* runner) RETAIL(FUN_00254b50);
    void Resolve(struct BehaviourRunner* runner) RETAIL(ResolveAssignerReceivers);
};
CHECK_SIZE(StarterReceivers, 0x2C);
CHECK_OFFSET(StarterReceivers, instances, 0x4);
CHECK_OFFSET(StarterReceivers, originator, 0x24);
CHECK_OFFSET(StarterReceivers, bits, 0x28);

union BehaviourRunnerFlags
{
    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 runLevels : 1;
        u32 unused2 : 1;
        u32 packetEnded : 1;
        u32 packetWaiting : 1;
        u32 packetRuns : 1;
        u32 slot : 3;
        u32 interruptFromLevel : 1;
        u32 unused10 : 22;
    };
};
CHECK_SIZE(BehaviourRunnerFlags, 4);

struct BehaviourRunner
{
    static constexpr u32 Levels = 8;
    static constexpr u8 NoLevel = 0xFF;
    static constexpr u32 OriginatorDesignator = 0xFF;

    BehaviourRunnerFlags flags;
    GameNode* agentNode;
    ControlPacket* packet;
    ControlPacket* lastPacket;
    f32 tolerance;
    StarterReceivers* receivers;
    ScriptStarter* nextStarter;
    void* nextOriginator;
    void* originator;
    u16 previousStarter;
    u8 unused26;
    u8 joint;
    u8 depth;
    u8 interruptLevel;
    u8 unused2A[2];
    BehaviourLevel* levels[Levels];
    u32 unused4C;
    u32 syncUnit;
    s32 packetEnd;
    s32 packetStart;
    u32 markedTime;

    static BehaviourRunner* Construct(BehaviourRunner* runner, GameNode* agentNode, u32 slot) RETAIL(ConstructScriptCall);
    u32 Update(TimeClock* clock) RETAIL(UpdateAgentLab);
    u32 RunLevels(TimeClock* clock, ControlPacket* ended) RETAIL(FUN_0020fa40);
    void EndPacket() RETAIL(FUN_0020c9f8);
    void Unwind(BehaviourLevel* level) RETAIL(UnwindBehaviourStack);
    void EnterChild(u32 level, GraphState* state) RETAIL(EnterChildBehaviour);
    u32 CheckInterrupts(TimeClock* clock) RETAIL(CheckInterruptingStates);
    void Stop(u32 release) RETAIL(FUN_0020cc38);
    u32 StepPacket(TimeClock* clock) RETAIL(FUN_0020fc90);
    void Start(StarterReceivers* receivers, GraphData* graph) RETAIL(FUN_0020cae0);
    void TakeStarter() RETAIL(FUN_0020fbe8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0020faa0);
    void DestroyLevels() RETAIL(FUN_0020faf8);
    u32 QueueStarter(ScriptStarter* starter, void* originator, u32 force) RETAIL(FUN_0020fb58);
    struct InstanceContext* InstanceOf(u32 designator) RETAIL(FUN_0020fef0);
};
CHECK_OFFSET(BehaviourRunner, tolerance, 0x10);
CHECK_OFFSET(BehaviourRunner, receivers, 0x14);
CHECK_OFFSET(BehaviourRunner, nextStarter, 0x18);
CHECK_OFFSET(BehaviourRunner, nextOriginator, 0x1C);
CHECK_OFFSET(BehaviourRunner, originator, 0x20);
CHECK_OFFSET(BehaviourRunner, previousStarter, 0x24);
CHECK_OFFSET(BehaviourRunner, joint, 0x27);
CHECK_OFFSET(BehaviourRunner, interruptLevel, 0x29);
CHECK_OFFSET(BehaviourRunner, syncUnit, 0x50);
CHECK_OFFSET(BehaviourRunner, packetEnd, 0x54);
CHECK_OFFSET(BehaviourRunner, depth, 0x28);
CHECK_OFFSET(BehaviourRunner, packetStart, 0x58);
CHECK_OFFSET(BehaviourRunner, levels, 0x2C);
CHECK_SIZE(BehaviourRunner, 0x60);

constexpr u32 GlobalAgentSlots = 0x100;

extern "C"
{
    extern const GccVTableEntry g_BehaviourLevelVTable[] RETAIL(D_002FF950);
    extern StateBody* g_CheckedBody RETAIL(G_ScriptStateBody_Ptr);
    extern ScriptCondition* g_CheckedCondition RETAIL(G_ScriptCondition_Ptr);

    GraphState* ExecuteState(GraphState* state, BehaviourRunner* runner, BehaviourLevel* level, TimeClock* clock, ControlPacket* ended)
        RETAIL(ExecuteScripts_);
    u32 ExecuteInterrupt(GraphState* state, BehaviourRunner* runner, BehaviourLevel* level, TimeClock* clock) RETAIL(ExecuteScripts2_);
    void ExecuteLevel(BehaviourLevel* level, BehaviourRunner* runner, TimeClock* clock, u32 index, ControlPacket* ended)
        RETAIL(ExecuteBehaviourLevel);
    GraphState* RunBody(StateBody* body, TimeClock* clock, BehaviourRunner* runner, BehaviourLevel* level) RETAIL(RunBodyCommandsAndJump);
    u32 StartStatePacket(GraphState* state, BehaviourRunner* runner) RETAIL(ApplyStateControlPacket);
    GraphData* ChildGraphOf(GraphState* state, void* object) RETAIL(GetChildScriptDataToCall);
    struct InstanceContext* InstanceOfConvention(const CallConvention* convention, BehaviourRunner* runner) RETAIL(GetContextByCallConvention);
    extern Reference* g_GlobalAgents[GlobalAgentSlots] RETAIL(G_InstanceContextRefsCounterArray);
    void SetGlobalAgent(u32 index, struct InstanceContext* instance) RETAIL(FUN_00252af8);
}

#pragma once

#include "abi.h"
#include "common.h"
#include "game/objectnode.h"

struct ChunkEntry;
struct CodeModel;
struct ScriptCommand;
struct SphereBody;

constexpr u32 CustomPickupSlots = 5;
constexpr u32 CustomProjectileSlots = 9;

union CustomPickupFlags
{
    static constexpr u32 CommandBits = 0x7FF;

    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 unused1 : 1;
        u32 unused2 : 1;
        u32 unused3 : 1;
        u32 unused4 : 1;
        u32 unused5 : 1;
        u32 spins : 1;
        u32 unused7 : 1;
        u32 unused8 : 2;
        u32 unused10 : 1;
        u32 unused11 : 21;
    };
};
CHECK_SIZE(CustomPickupFlags, 4);

struct CustomPickup
{
    f32 radius;
    f32 radiusSquared;
    f32 pull;
    f32 fleeSpeed;
    CustomPickupFlags flags;
    u32 unused14;
};
CHECK_SIZE(CustomPickup, 0x18);

union CustomProjectileFlags
{
    static constexpr u32 ClearedBits = 0x3FF;

    u32 value;
    struct
    {
        u32 unused0 : 6;
        u32 falls : 1;
        u32 homesForATime : 1;
        u32 homes : 1;
        u32 playersShot : 1;
        u32 unused10 : 22;
    };
};
CHECK_SIZE(CustomProjectileFlags, 4);

struct CustomProjectile
{
    f32 hitScale;
    f32 speed;
    u32 unused08;
    f32 homingTime;
    f32 turn;
    f32 sideTurnScale;
    f32 gravity;
    CustomProjectileFlags flags;
    u32 unused20;
};
CHECK_SIZE(CustomProjectile, 0x24);

struct CustomCommandSlots
{
    ScriptCommand* pickupCommands[CustomPickupSlots + 1];
    CustomProjectile* projectiles[CustomProjectileSlots + 1];
};
CHECK_SIZE(CustomCommandSlots, 0x40);

union PickupNodeBits
{
    u32 value;
    struct
    {
        u32 state : 5;
        u32 previous : 5;
        u32 customSlot : 5;
        u32 unused15 : 4;
        u32 keepsState : 1;
        u32 unused20 : 12;
    };
};
CHECK_SIZE(PickupNodeBits, 4);

struct PickupObjectNode : GameNode
{
    enum State : u32
    {
        StateAsleep = 0,
        StateAppearing = 2,
        StateIdle = 4,
        StateAttracted = 6,
        StateCollected = 7,
        StateFleeing = 8,
        StateGone = 9,
    };

    enum Flags : u32
    {
        FlagLaunched = 0x4,
        FlagHandsOn = 0x100,
    };

    u8 prototype[0xA0 - sizeof(GameNode)];
    PickupNodeBits bits;
    ParticleTrails* trails;
    SphereBody* body;
    s32 spinPhase;
    Vector4 velocity;
    u32 waitStart;
    u8 unusedC4[0xD0 - 0xC4];

    static PickupObjectNode* Construct(PickupObjectNode* node, ChunkEntry* chunk) RETAIL(InitInstanceNodeType1);
    static PickupObjectNode* ConstructPrototype(PickupObjectNode* node) RETAIL(FUN_0023d150);
    static PickupObjectNode* ConstructPrototype(PickupObjectNode* node, ChunkEntry* chunk) RETAIL(FUN_0023d1b8);
    void Initialise();

    void HandleEvent(Reference** handle) RETAIL(FUN_0010a298);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0011e570);
    void SetOwner(InstanceContext* instance) RETAIL(FUN_0011e708);
    void Restart(TimeClock* clock) RETAIL(FUN_0011e750);
    u32 Update(TimeClock* clock) RETAIL(FUN_00109520);
    void Sleep() RETAIL(FUN_0011e5b8);
    void SetAgent(Agent* agent) RETAIL(FUN_0011e600);
    void Reset() RETAIL(FUN_0011e7a8);
    u32 UnusedTakesPackets() RETAIL(FUN_0011e3d0);
    u32 TakesPackets() RETAIL(FUN_0011e3d8);
    u32 UnpinCollision() RETAIL(FUN_0011e658);
    u32 PinCollision() RETAIL(FUN_0011e698);
    u32 AddParticleTrail(const void* arguments) RETAIL(FUN_0011ea18);
    void DestroyParticleTrails() RETAIL(FUN_0011ea70);
    u32 CustomSlot() RETAIL(FUN_0011e3f0);
    void Launch(f32 gravity, const Vector4* launchVelocity) RETAIL_N32(FUN_00109290);
    u32 CodeModelKind() RETAIL(FUN_0011e408);
    u32 PacketEnded() RETAIL(FUN_0011e3c8);
    void PacketStarted() RETAIL(FUN_0011e3e0);

    void SetState(TimeClock* clock, u32 state) RETAIL(FUN_00108e68);
    void FlyToFocus(CustomPickup* pickup, TimeClock* clock) RETAIL(FUN_00109828);
    void FlyAway(CustomPickup* pickup, TimeClock* clock) RETAIL(FUN_0010a048);
    void KickSideways() RETAIL(FUN_00109f10);
    void ReleaseBody() RETAIL(FUN_0011e848);

    u32 State() const
    {
        return bits.state;
    }

    void SetCustomSlot(u32 slot)
    {
        bits.customSlot = slot;
    }

    void Enter(u32 state)
    {
        bits.previous = bits.state;
        bits.state = state;
    }

    void MakeIdle()
    {
        bits.state = StateIdle;
        bits.previous = 0;
    }

    ObjectNodeBase* Prototype()
    {
        return reinterpret_cast<ObjectNodeBase*>(this);
    }
};
CHECK_OFFSET(PickupObjectNode, bits, 0xA0);
CHECK_OFFSET(PickupObjectNode, velocity, 0xB0);
CHECK_OFFSET(PickupObjectNode, waitStart, 0xC0);
CHECK_SIZE(PickupObjectNode, 0xD0);

extern "C"
{
    extern CustomPickup* g_CustomPickups[CustomPickupSlots + 1] RETAIL(D_003D1E20);
    extern CustomCommandSlots g_CustomCommandSlots RETAIL(G_CodeModelCommand);

    void ResetCustomPickups() RETAIL(FUN_0011eaa8);
    void ClearCustomPickups() RETAIL(FUN_0010a4b0);
    void ResetCustomProjectiles() RETAIL(FUN_0011ef50);
    void ClearCustomProjectiles() RETAIL(FUN_0010c240);
    void SetUpCustomPickup(CodeModel* model) RETAIL(FUN_0010a380);
    void SetUpCustomProjectile(CodeModel* model) RETAIL(FUN_0010c3b8);
    void InitPickupSpin() RETAIL(FUN_00108d70);
}

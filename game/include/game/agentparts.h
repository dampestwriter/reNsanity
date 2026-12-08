#pragma once

#include "common.h"
#include "game/math.h"
#include "gcc2.h"

class AgentPart
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        ResetSlot = 2,
    };

    u8 lastAttack;
    u32 lastAttackTime;
    f32 presence;
    const GccVTableEntry* vtable;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00263108);
    void Reset(u32 resetEntry) RETAIL(FUN_002631d8);
    void RecordAttack(u32 kind, const u32* time) RETAIL(FUN_00263138);
    u32 AttackedWithin(const u32* time, f32 seconds) RETAIL_N32(EventWithinSeconds);
    u32 AttackedWithin(u32 kind, const u32* time, f32 seconds) RETAIL_N32(FUN_00263148);
    u32 HitWithin(const u32* time, f32 seconds) RETAIL_N32(FUN_001416b8);
};
CHECK_OFFSET(AgentPart, presence, 0x8);
CHECK_SIZE(AgentPart, 0x10);

union AgentPartBits
{
    u32 value;
    struct
    {
        u32 attackKind : 8;
        u32 canDamageCharacter : 1;
        u32 targettable : 1;
        u32 invulnerable : 1;
        u32 unused11 : 1;
        u32 bulletsBounceBack : 1;
        u32 hitByWalkInto : 1;
        u32 unused14 : 1;
        u32 hitFromBelow : 1;
        u32 hitBySpin : 1;
        u32 hitBySlide : 1;
        u32 hitBySlamOrTied : 1;
        u32 hitByLandOn : 1;
        u32 frozen : 1;
        u32 unused21 : 11;
    };
};
CHECK_SIZE(AgentPartBits, 4);

class BasicAgentPart : public AgentPart
{
public:
    AgentPartBits bits;

    static BasicAgentPart* Construct(BasicAgentPart* part) RETAIL(FUN_00141648);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00141688);
    void Reset(u32 resetEntry) RETAIL(FUN_001417a8);
    u32 HitBy(u32 kind) RETAIL(FUN_00141710);
};
CHECK_SIZE(BasicAgentPart, 0x14);

union CratePartState
{
    u32 value;
    struct
    {
        u32 inAir : 1;
        u32 resting : 1;
        u32 wumpaFruit : 8;
        u32 unused10 : 22;
    };
};
CHECK_SIZE(CratePartState, 4);

union PayGatePartNumber
{
    u32 value;
    struct
    {
        u32 number : 12;
        u32 unused12 : 20;
    };
};
CHECK_SIZE(PayGatePartNumber, 4);

union GrabbablePartFlags
{
    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 unused1 : 31;
    };
};
CHECK_SIZE(GrabbablePartFlags, 4);

class AgentPartWithValue : public BasicAgentPart
{
public:
    union
    {
        u32 value;
        CratePartState crate;
        PayGatePartNumber payGate;
        GrabbablePartFlags grabbable;
    };
};
CHECK_SIZE(AgentPartWithValue, 0x18);

class PickupPart : public AgentPartWithValue
{
public:
    static PickupPart* Construct(PickupPart* part) RETAIL(FUN_00141ab0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00141b08);
    void Reset(u32 resetEntry) RETAIL(FUN_00141b38);
};

class CratePart : public AgentPartWithValue
{
public:
    static CratePart* Construct(CratePart* part) RETAIL(FUN_001407a0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001407e0);
    void Reset(u32 resetEntry) RETAIL(FUN_00140808);
};

union CreaturePartFlags
{
    u32 value;
    struct
    {
        u32 snapsToGround : 1;
        u32 resting : 1;
        u32 onGround : 1;
        u32 unused3 : 1;
        u32 moving : 1;
        u32 falling : 1;
        u32 hitPoints : 8;
        u32 unused14 : 18;
    };
};
CHECK_SIZE(CreaturePartFlags, 4);

class CreaturePart : public BasicAgentPart
{
public:
    CreaturePartFlags flags;
    f32 gravity;

    static CreaturePart* Construct(CreaturePart* part) RETAIL(FUN_00140d88);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00140dc8);
    void Reset(u32 resetEntry) RETAIL(FUN_00140df0);
};
CHECK_OFFSET(CreaturePart, gravity, 0x18);
CHECK_SIZE(CreaturePart, 0x1C);

union CharacterMoveBits
{
    u32 value;
    struct
    {
        u32 crouching : 1;
        u32 jumping : 1;
        u32 doubleJump : 1;
        u32 slideJump : 1;
        u32 clawing : 1;
        u32 shooting : 1;
        u32 spinning : 1;
        u32 unusedJump : 1;
        u32 flyingKick : 1;
        u32 crawling : 1;
        u32 walking : 1;
        u32 running : 1;
        u32 strafing : 1;
        u32 falling : 1;
        u32 fellFar : 1;
        u32 hurt : 1;
        u32 turnRequested : 1;
        u32 forwardRequested : 1;
        u32 sidewaysRequested : 1;
        u32 verticalRequested : 1;
        u32 scaleRequested : 1;
        u32 linkedFirst : 1;
        u32 linkedSecond : 1;
        u32 noGroundAhead : 1;
        u32 noFallEvents : 1;
        u32 scriptFlag : 1;
        u32 unused26 : 6;
    };
};
CHECK_SIZE(CharacterMoveBits, 4);

class CharacterPart : public CreaturePart
{
public:
    CharacterMoveBits moveBits;
    s32 wantedTurn;
    f32 wantedForward;
    f32 wantedSideways;
    f32 wantedVertical;
    f32 speedScale;
    f32 moveShare;
    u8 unused38[8];
    Vector4 push;
    Vector4 smoothedPush;

    static CharacterPart* Construct(CharacterPart* part) RETAIL(FUN_00140070);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001400b8);
    void Reset(u32 resetEntry) RETAIL(FUN_001401a0);

    u32 RequestTurn(const s32* angle) RETAIL(FUN_00140238);
    u32 RequestForward(f32 speed) RETAIL_N32(FUN_00140278);
    u32 RequestSideways(f32 speed) RETAIL_N32(FUN_001402a8);
    u32 RequestVertical(f32 speed) RETAIL_N32(FUN_001402d8);
    u32 RequestScale(f32 scale) RETAIL_N32(FUN_00140308);
    void ClearSpeedRequests() RETAIL(FUN_001400e0);
    void ClearTurnRequest() RETAIL(FUN_00140170);
    Vector4* SmoothPush() RETAIL(FUN_0013c9d0);
};
CHECK_OFFSET(CharacterPart, moveBits, 0x1C);
CHECK_OFFSET(CharacterPart, wantedTurn, 0x20);
CHECK_OFFSET(CharacterPart, speedScale, 0x30);
CHECK_OFFSET(CharacterPart, moveShare, 0x34);
CHECK_OFFSET(CharacterPart, push, 0x40);
CHECK_OFFSET(CharacterPart, smoothedPush, 0x50);
CHECK_SIZE(CharacterPart, 0x60);

class GenericObjectPart : public AgentPartWithValue
{
public:
    static GenericObjectPart* Construct(GenericObjectPart* part) RETAIL(FUN_00141180);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001411c0);
    void Reset(u32 resetEntry) RETAIL(FUN_001411e8);
};

class GrabbablePart : public AgentPartWithValue
{
public:
    static GrabbablePart* Construct(GrabbablePart* part) RETAIL(FUN_00140418);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00140458);
    void Reset(u32 resetEntry) RETAIL(FUN_00140480);
};

class PayGatePart : public AgentPartWithValue
{
public:
    static PayGatePart* Construct(PayGatePart* part) RETAIL(FUN_001418b0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00141908);
    void Reset(u32 resetEntry) RETAIL(FUN_00141938);
};

class GraplePart : public AgentPartWithValue
{
public:
    static GraplePart* Construct(GraplePart* part) RETAIL(FUN_00140fd8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00141018);
    void Reset(u32 resetEntry) RETAIL(FUN_00141040);
};

class ProjectilePart : public BasicAgentPart
{
public:
    void Destroy(u32 destroyFlags) RETAIL(FUN_0013f060);
    void Reset(u32 resetEntry) RETAIL(FUN_0013f088);
};

extern "C"
{
    extern const GccVTableEntry g_AgentPartVTable[] RETAIL(InstanceCreationHelperBase_Methods);
    extern const GccVTableEntry g_BasicAgentPartVTable[] RETAIL(InstanceCreationHelperType8_Methods);
    extern const GccVTableEntry g_PickupPartVTable[] RETAIL(InstanceCreationHelperType1_Methods);
    extern const GccVTableEntry g_CratePartVTable[] RETAIL(InstanceCreationHelperType2_Methods);
    extern const GccVTableEntry g_CreaturePartVTable[] RETAIL(InstanceCreationHelperType3_Methods);
    extern const GccVTableEntry g_GenericObjectPartVTable[] RETAIL(InstanceCreationHelperType4_Methods);
    extern const GccVTableEntry g_GrabbablePartVTable[] RETAIL(InstanceCreationHelperType5_Methods);
    extern const GccVTableEntry g_PayGatePartVTable[] RETAIL(InstanceCreationHelperType6_Methods);
    extern const GccVTableEntry g_GraplePartVTable[] RETAIL(InstanceCreationHelperType7_Methods);
    extern const GccVTableEntry g_CharacterPartVTable[] RETAIL(InstanceCreationHelperPlayableCharacter_Methods);
    extern const GccVTableEntry g_ProjectilePartVTable[] RETAIL(D_002F21F0);
}

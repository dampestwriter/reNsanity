#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/characters.h"
#include "game/math.h"

struct CollisionSurface;
struct InstanceContext;
struct ObjectNode;
struct ObjectPlace;
struct String;
struct TimeClock;

class NodeController
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        StartSlot = 2,
        FrameSlot = 3,
        RestartSlot = 4,
        StopSlot = 5,
    };

    enum Kind : u8
    {
        KindJointAim = 0,
        KindMask = 1,
        KindSpline = 2,
        KindSkate = 3,
    };

    u8 kind;
    u8 unused01[3];
    ObjectNode* node;
    const GccVTableEntry* vtable;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00122ef0);
    void Start() RETAIL(FUN_00122f20);
    void Frame(TimeClock* clock) RETAIL(FUN_00122f28);
    void Restart(u32 word) RETAIL(FUN_00122f30);
    void Stop() RETAIL(FUN_00122f38);
};
CHECK_SIZE(NodeController, 0xC);

union TrailBits
{
    static constexpr u64 KeptOnMaking = 0xF8000000E0000000;

    u64 value;
    struct
    {
        u64 kind : 4;
        u64 unused4 : 6;
        u64 space : 4;
        u64 unused14 : 4;
        u64 turned : 1;
        u64 axes : 4;
        u64 soundGroup : 3;
        u64 bySpacing : 1;
        u64 pitchByThreshold : 1;
        u64 unused28 : 4;
        u64 shakesCamera : 1;
        u64 unused33 : 1;
        u64 volumeGiven : 1;
        u64 pitchGiven : 1;
        u64 randomPitch : 1;
        u64 offsetGiven : 1;
        u64 contact : 8;
        u64 soundCount : 4;
        u64 removalKind : 3;
        u64 gravityFrame : 1;
        u64 decalCount : 4;
        u64 noSurfaceSound : 1;
        u64 unused59 : 5;
    };
};
CHECK_SIZE(TrailBits, 8);

struct TrailArguments
{
    enum Kind : u32
    {
        KindAlways = 0,
        KindTimed = 1,
        KindFaster = 3,
        KindChanging = 4,
        KindUnsetVector = 5,
        KindAnimation = 7,
        KindStronger = 8,
    };

    TrailBits bits;
    s32 surface;
    u16 system;
    u16 sounds[8];
    u16 extraSound;
    u16 message;
    u8 exitPoint;
    u8 unused23;
    f32 threshold;
    f32 interval;
    f32 randomInterval;
    u32 unused30;
    f32 shakeX;
    f32 shakeY;
    f32 shakeStrength;
    u32 unused40;
    f32 shakeFalloff;
    f32 volume;
    f32 randomPitch;
    f32 pitch;
    f32 progress;
    f32 strength;
    f32 spacing;
    f32 offset[4];
};
CHECK_OFFSET(TrailArguments, system, 0xC);
CHECK_OFFSET(TrailArguments, extraSound, 0x1E);
CHECK_OFFSET(TrailArguments, message, 0x20);
CHECK_OFFSET(TrailArguments, exitPoint, 0x22);
CHECK_OFFSET(TrailArguments, threshold, 0x24);
CHECK_OFFSET(TrailArguments, volume, 0x48);
CHECK_OFFSET(TrailArguments, offset, 0x60);
CHECK_SIZE(TrailArguments, 0x70);

extern "C"
{
    TrailArguments* ConstructTrailArguments(TrailArguments* trail) RETAIL(FUN_00235060);
}

struct AimedJoint
{
    ObjectNode* node;
    u8 returning;
    u8 resting;
    u8 retakesMatrix;
    u8 retakesInverse;
    f32 scale;
    f32 rate;
    u8 id;
    u8 unused11[0xF];
    Matrix4x4 matrix;
    Matrix4x4 inverse;
};
CHECK_OFFSET(AimedJoint, matrix, 0x20);
CHECK_OFFSET(AimedJoint, inverse, 0x60);
CHECK_SIZE(AimedJoint, 0xA0);

class JointAimer : public JointHook
{
public:
    enum Target : u32
    {
        TargetNone = 0,
        TargetPosition = 1,
        TargetInstance = 2,
    };

    ObjectNode* node;
    InstanceContext* targetInstance;
    u8 unused0C[4];
    Vector4 targetPosition;
    u32 target;
    u8 unused24[0xC];
    AimedJoint joints[3];

    void Destroy(u32 destroyFlags) RETAIL(FUN_0011de20);
    void Attach(OgiAnimator* animator) RETAIL(FUN_00121848);
    void Detach(OgiAnimator* animator) RETAIL(FUN_001218d0);
    u32 PoseJoint(JointAnimator* animator, Matrix4x4* matrix) RETAIL(FUN_001160e0);
    void DetachFromModel() RETAIL(FUN_001217f0);
};
CHECK_OFFSET(JointAimer, targetPosition, 0x10);
CHECK_OFFSET(JointAimer, joints, 0x30);
CHECK_SIZE(JointAimer, 0x210);

class JointAimController : public NodeController
{
public:
    u8 unused0C[4];
    JointAimer aimer;

    static JointAimController* Construct(JointAimController* controller, ObjectNode* node, u32 kind);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0011de78);
    void Start() RETAIL(FUN_0011deb8);
    void Frame(TimeClock* clock) RETAIL(FUN_0011dec0);
    void Restart(u32 word) RETAIL(FUN_0011dec8);
    void Stop() RETAIL(FUN_0011dee8);
};
CHECK_OFFSET(JointAimController, aimer, 0x10);
CHECK_SIZE(JointAimController, 0x220);

union MaskControllerFlags
{
    u8 value;
    struct
    {
        u8 unused0 : 1;
        u8 onCharacter : 1;
        u8 idCount : 4;
        u8 hidden : 1;
        u8 unused7 : 1;
    };
};
CHECK_SIZE(MaskControllerFlags, 1);

class MaskController : public NodeController
{
public:
    enum State : u8
    {
        StateInactive = 0,
        StateArriving = 1,
        StateLeaving = 2,
        StateGotMask = 3,
        StateGotBoostedMask = 4,
        StateInvincible = 5,
    };

    static constexpr u32 TrailCount = 12;
    static constexpr u32 InvincibilityTrails = 3;

    u8 state;
    MaskControllerFlags flags;
    u8 unused0E[2];
    u16 ids[3];
    u8 unused16[0xA];
    TrailArguments boostTrail;
    TrailArguments unusedTrail;
    TrailArguments trails[TrailCount];
    s32 trailSlots[4];
    u8 unused650[0x20];
    InstanceContext* character;
    f32 progress;
    f32 distance;
    u8 unused67C[4];
    Vector4 offset;
    Vector4 leavePoint;
    Matrix4x4 exitPoint;

    static MaskController* Construct(MaskController* mask, ObjectNode* node, u32 kind) RETAIL(FUN_00116cb8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0011df88);
    void Start() RETAIL(FUN_00121938);
    void Frame(TimeClock* clock) RETAIL(FUN_00116fe0);
    void Restart(u32 word) RETAIL(FUN_001219c0);
    void Stop() RETAIL(FUN_001219c8);
    void Describe(String* text) RETAIL(FUN_00116ea8);

    void FindCharacter() RETAIL(FUN_00116de0);
    void Hide() RETAIL(FUN_00121968);
    void StepInactive() RETAIL(FUN_00121a58);
    void StepArriving() RETAIL(FUN_001173f8);
    void StepLeaving() RETAIL(FUN_001188c8);
    void StepGotMask() RETAIL(FUN_00118280);
    void StepGotBoostedMask() RETAIL(FUN_00118ce8);
    void StepInvincible() RETAIL(FUN_00117a48);
    void Arrive() RETAIL(FUN_001171d8);
    void Arrived() RETAIL(FUN_00121af0);
    void Leave() RETAIL(FUN_00118798);
    void Boost() RETAIL(FUN_00121b40);
    void Unboost() RETAIL(FUN_00121bc0);
    void BecomeInvincible() RETAIL(FUN_00117858);
    void EndInvincibility() RETAIL(FUN_00118148);
    void Follow() RETAIL(FUN_00118348);
};
CHECK_OFFSET(MaskController, boostTrail, 0x20);
CHECK_OFFSET(MaskController, trails, 0x100);
CHECK_OFFSET(MaskController, trailSlots, 0x640);
CHECK_OFFSET(MaskController, character, 0x670);
CHECK_OFFSET(MaskController, offset, 0x680);
CHECK_OFFSET(MaskController, exitPoint, 0x6A0);
CHECK_SIZE(MaskController, 0x6E0);

class SplineController : public NodeController
{
public:
    u8 unused0C[4];
    Vector4 offset;
    f32 pull;
    f32 turnRate;
    f32 unused28;
    f32 drop;

    static SplineController* Construct(SplineController* spline, ObjectNode* node, u32 kind) RETAIL(FUN_00121eb8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0011e038);
    void Start() RETAIL(FUN_00121f28);
    void Frame(TimeClock* clock) RETAIL(FUN_00118db8);
    void Restart(u32 word) RETAIL(FUN_00121f30);
    void Stop() RETAIL(FUN_00121f38);
};
CHECK_OFFSET(SplineController, offset, 0x10);
CHECK_OFFSET(SplineController, drop, 0x2C);
CHECK_SIZE(SplineController, 0x30);

union SkateControllerCounts
{
    u8 value;
    struct
    {
        u8 idCount : 4;
        u8 soundCount : 4;
    };
};
CHECK_SIZE(SkateControllerCounts, 1);

union SkateControllerFlags
{
    u8 value;
    struct
    {
        u8 paused : 1;
        u8 grinding : 1;
        u8 wasGrinding : 1;
        u8 unused3 : 5;
    };
};
CHECK_SIZE(SkateControllerFlags, 1);

class SkateController : public NodeController
{
public:
    static constexpr u32 TrailCount = 8;

    u8 unused0C;
    SkateControllerCounts counts;
    SkateControllerFlags flags;
    u8 unused0F;
    u16 ids[TrailCount];
    u16 sounds[13];
    u8 unused3A[6];
    TrailArguments trails[TrailCount];
    s32 trailSlots[TrailCount];
    CollisionSurface* surface;
    u32 unused3E4;
    u8 unused3E8[8];

    static SkateController* Construct(SkateController* skate, ObjectNode* node, u32 kind) RETAIL(FUN_00121f40);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0011e108);
    void Start() RETAIL(FUN_00122068);
    void Frame(TimeClock* clock) RETAIL(FUN_00119748);
    void Restart(u32 word) RETAIL(FUN_001222b0);
    void Stop() RETAIL(FUN_001222b8);
};
CHECK_OFFSET(SkateController, sounds, 0x20);
CHECK_OFFSET(SkateController, trails, 0x40);
CHECK_OFFSET(SkateController, trailSlots, 0x3C0);
CHECK_OFFSET(SkateController, surface, 0x3E0);
CHECK_SIZE(SkateController, 0x3F0);

extern "C"
{
    extern const GccVTableEntry g_NodeControllerVTable[] RETAIL(D_002F03B0);
    extern const GccVTableEntry g_JointAimerVTable[] RETAIL(D_002EE698);
    extern const GccVTableEntry g_JointAimControllerVTable[] RETAIL(D_002EE660);
    extern const GccVTableEntry g_MaskControllerVTable[] RETAIL(D_002EE568);
    extern const GccVTableEntry g_SplineControllerVTable[] RETAIL(D_002EE530);
    extern const GccVTableEntry g_SkateControllerVTable[] RETAIL(D_002EE4B8);

    void SetNodeController(ObjectNode* node, NodeController* controller) RETAIL(FUN_0023e420);
    void PoseAimedJoint(AimedJoint* aimed, Matrix4x4* matrix, const Matrix4x4* facing, const Matrix4x4* local, ObjectPlace* place)
        RETAIL(FUN_001163b8);
}

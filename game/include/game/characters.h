#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/animation.h"
#include "game/hull.h"
#include "game/math.h"
#include "game/reference.h"
#include "game/springbody.h"

class CharacterAgent;
class PropertyHolder;
struct ChunkData;
struct ChunkLinkData;
struct InstanceContext;
struct TimeClock;

enum CharacterEvent : u32
{
    EventLongDrop = 11,
    EventIdle = 12,
    EventShuffleFeet = 13,
    EventWalk = 14,
    EventRun = 15,
    EventStrafeLeft = 16,
    EventStrafeRight = 17,
    EventSpin = 18,
    EventSpinRecovery = 19,
    EventKneeSlideJump = 22,
    EventStandingJump = 23,
    EventRunningJump = 24,
    EventDoubleJump = 25,
    EventMaxedDoubleJump = 26,
    EventKneeDropHang = 27,
    EventKneeDrop = 28,
    EventFlyingKick = 29,
    EventRadialBlastHang = 31,
    EventRadialBlast = 32,
    EventShortFall = 33,
    EventFellFar = 34,
    EventFlyingKickFall = 37,
    EventLand = 39,
    EventLandMoving = 40,
    EventLandFromFar = 41,
    EventKneeDropLand = 42,
    EventStandToCrouch = 46,
    EventCrouchToCrawl = 47,
    EventCrawlToCrouch = 48,
    EventCrouchToStand = 49,
    EventCrawlToStand = 50,
    EventRunToKneeSlide = 51,
    EventKneeSlideToCrouch = 53,
    EventKneeSlideToStand = 54,
    EventLinked = 65,
    EventUnlinked = 66,
    EventDied = 67,
    EventBodySlam = 68,
    EventThrownFromSpin = 69,
    EventThrownFromJump = 70,
    EventGunDrawn = 71,
    EventGunPutAway = 72,
    EventGunShot = 73,
    EventVehicleTaken = 74,
    EventVehicleLeft = 75,
    EventKnockedForward = 80,
    EventKnockedBack = 81,
    EventKnockedNegative = 82,
    EventKnockedPositive = 83,
    EventLinkedStandingJump = 100,
    EventLinkedRunningJump = 101,
    EventGunCharged = 106,
    EventGunNoAmmo = 107,
    EventFailedRadialBlast = 108,
    EventNone = 0x6F,
};

constexpr u32 CharacterKindProperty = 0;
enum PlayableCharacter : s32
{
    CharacterCrash = 0,
    CharacterCortex = 1,
    CharacterTallCrash = 2,
    CharacterNina = 3,
    CharacterNone = 4,
    CharacterMecha = 5,
};

constexpr s32 NoNextState = -1;

enum CharacterAttack : u32
{
    AttackWalkInto = 3,
    AttackLandOn = 4,
    AttackFromBelow = 5,
    AttackSpin = 6,
    AttackSlam = 7,
    AttackSlide = 8,
    AttackTied = 9,
    AttackSpinVariant = 10,
    AttackSlamVariant = 11,
    AttackSlideVariant = 12,
    AttackThrownFromSpin = 13,
    AttackThrownFromJump = 14,
    AttackLandOnSpinning = 15,
    AttackFromBelowSpinning = 16,
};

enum CharacterMoveBit : u32
{
    MoveDoubleJump = 0x4,
    MoveSlideJump = 0x8,
    MoveUnusedJump = 0x80,
    MoveFlyingKick = 0x100,
    MoveCrawling = 0x200,
    MoveStrafing = 0x1000,
};

enum CharacterFit : u32
{
    FitStanding = 0,
    FitCrouching = 3,
    FitCrawling = 4,
    FitSlideJump = 6,
    FitKneeDrop = 7,
};

enum CharacterModelExitPoint : u32
{
    ExitPointHand = 0,
    ExitPointHead = 1,
    ExitPointRightFoot = 6,
    ExitPointLeftFoot = 7,
};

constexpr f32 CharacterSplashRadius = Rounded(0.9);
constexpr f32 CharacterSplashRaise = 1.0f;

constexpr f32 CharacterLiftHeight = 2.0f;
constexpr f32 CharacterLiftReach = 20.0f;

enum CharacterHeightState : s32
{
    HeightOnGround = 0,
    HeightJumping = 1,
};

class JointHook
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        AttachSlot = 2,
        DetachSlot = 3,
        PoseJointSlot = 4,
    };

    const GccVTableEntry* vtable;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00122f40);

    void DestroyVirtual(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, destroyFlags);
    }

    void AttachVirtual(OgiAnimator* animator)
    {
        CallVirtual<void>(this, vtable, AttachSlot, animator);
    }

    void DetachVirtual(OgiAnimator* animator)
    {
        CallVirtual<void>(this, vtable, DetachSlot, animator);
    }

    u32 PoseJointVirtual(JointAnimator* animator, Matrix4x4* matrix)
    {
        return CallVirtual<u32>(this, vtable, PoseJointSlot, animator, matrix);
    }
};
CHECK_SIZE(JointHook, 4);

struct CrouchController
{
    enum State : u8
    {
        StateStanding = 0,
        StateGoingDown = 1,
        StateCrouched = 2,
        StateCrawling = 3,
        StateGettingUp = 4,
        StateSliding = 5,
        StateSlideEnd = 6,
    };

    union Bits
    {
        u32 value;
        struct
        {
            u32 state : 8;
            u32 unused8 : 1;
            u32 slideVariantKind : 1;
            u32 mayJump : 1;
            u32 canCrouch : 1;
            u32 unused12 : 20;
        };
    };

    enum Property : u32
    {
        PropCrawlSpeed = 0x28,
        PropCrouchSeconds = 0x29,
        PropCrouchToStandSeconds = 0x2A,
        PropCrawlToStandSeconds = 0x2B,
        PropSlideSpeed = 0x2C,
        PropSlideSteerSeconds = 0x2D,
        PropSlideRestSeconds = 0x2E,
        PropSlideEndSeconds = 0x2F,
        PropSlideToCrouchSeconds = 0x30,
        PropSlideToStandSeconds = 0x31,
        TaggedCrawlTurn = 4,
        TaggedSlideTurn = 5,
    };

    Bits bits;
    f32 cooldown;
    s32 stateStart;
    s32 stateTicks;
    f32 slideSpeed;
    u8 unused14[0xC];
    Vector4 slideDirection;
    f32 slideFade;
    CharacterAgent* agent;
    u8 unused38[8];

    static CrouchController* Construct(CrouchController* crouch, CharacterAgent* agent) RETAIL(FUN_0015ea38);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0015ea68);
    void Reset() RETAIL(FUN_0015ea90);
    void Stand(u32 circle, s32* next) RETAIL(FUN_00143828);
    void Slide(f32 turn, s32 time, u32 unused, s32* next) RETAIL_N32(FUN_00143a58);
    void SlideEnd(f32 turn, s32 time, u32 circle, s32* next) RETAIL_N32(FUN_00143d38);
    u32 Frame(f32 circle, f32 stick, f32 turn, TimeClock* clock) RETAIL_N32(FUN_00143fd0);
};
CHECK_OFFSET(CrouchController, stateTicks, 0xC);
CHECK_OFFSET(CrouchController, slideDirection, 0x20);
CHECK_OFFSET(CrouchController, slideFade, 0x30);
CHECK_OFFSET(CrouchController, agent, 0x34);
CHECK_SIZE(CrouchController::Bits, 4);
CHECK_SIZE(CrouchController, 0x40);

struct JumpController
{
    enum State : u32
    {
        StateGrounded = 0,
        StateRising = 1,
        StateRisingTied = 2,
        StateRisingDouble = 3,
        StateRisingSlide = 4,
        StateRisingLaunched = 5,
        StateKneeDropHang = 6,
        StateKneeDrop = 7,
        StateRisingUnused = 8,
        StateFallingUnused = 9,
        StateFlyingKick = 10,
        StateFallingKick = 11,
        StateBlastHang = 12,
        StateBlastRising = 13,
        StateBlastFalling = 14,
        StateFallingTied = 15,
        StateFalling = 16,
        StateFallingDouble = 17,
        StateFallingSlide = 18,
        StateFallingLaunched = 19,
        StateNone = 20,
    };

    enum Kind : u32
    {
        KindJump = 2,
        KindTied = 3,
        KindDouble = 4,
        KindSlide = 5,
        KindLaunch = 6,
        KindKneeDrop = 7,
        KindUnused = 8,
        KindFlyingKick = 9,
        KindRadialBlast = 10,
    };

    union Bits
    {
        u32 value;
        struct
        {
            u32 state : 5;
            u32 next : 5;
            u32 crossHeld : 1;
            u32 circleHeld : 1;
            u32 mayDoubleJump : 1;
            u32 mayAttack : 1;
            u32 launchQueued : 1;
            u32 launchEvent : 8;
            u32 jumped : 1;
            u32 slamVariantKind : 1;
            u32 kneeDropWaits : 1;
            u32 airPress : 1;
            u32 unused27 : 5;
        };
    };

    enum Property : u32
    {
        PropGravity = 1,
        PropFlightSeconds = 0xE,
        PropAirSpeed = 0xF,
        PropJumpSpeed = 0x10,
        PropJumpGravityUp = 0x11,
        PropJumpGravityDown = 0x12,
        PropDoubleAirSpeed = 0x13,
        PropDoubleSpeed = 0x14,
        PropDoubleGravityUp = 0x15,
        PropDoubleGravityDown = 0x16,
        PropSlideAirSpeed = 0x17,
        PropSlideSpeed = 0x18,
        PropSlideGravityUp = 0x19,
        PropSlideGravityDown = 0x1A,
        PropAttackWindowUp = 0x1D,
        PropAttackWindowDown = 0x1E,
        PropKneeDropHangSeconds = 0x1F,
        PropKneeDropSpeed = 0x20,
        PropKneeDropGravity = 0x21,
        PropFlyingKickSeconds = 0x22,
        PropFlyingKickSpeed = 0x23,
        PropFlyingKickGravity = 0x24,
        PropBlastHangSeconds = 0x25,
        PropBlastSpeed = 0x26,
        PropBlastGravity = 0x27,
        TaggedJumpTurn = 6,
        TaggedDoubleTurn = 7,
        TaggedSlideTurn = 8,
    };

    Bits bits;
    f32 gravity;
    f32 upSpeed;
    f32 airSpeed;
    s32 airTurn;
    s32 leftGroundTime;
    s32 crossTime;
    s32 circleTime;
    s32 stateStart;
    s32 stateTicks;
    s32 flightTicks;
    CharacterAgent* agent;

    static JumpController* Construct(JumpController* jump, CharacterAgent* agent) RETAIL(FUN_0015edf0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0015ee20);
    void Reset() RETAIL(FUN_00149780);
    void QueueLaunch(f32 upSpeed, f32 gravity, u32 event) RETAIL_N32(FUN_0015ee48);
    u32 PressPhase(const TimeClock* clock, s32 pressTime, s32 lastTicks) RETAIL(FUN_00148560);
    f32 KindGravity(PropertyHolder* properties, u32 kind, u32 falling) RETAIL(FUN_001485b8);
    u32 KindEvent(u32 kind, u32 maxed) RETAIL(FUN_001486e8);
    s32 Fall(u32 kind, u32 tellFall) RETAIL(FUN_00148818);
    s32 Start(TimeClock* clock, u32 kind, u32 maxed, u32 midFall) RETAIL(FUN_00148940);
    s32 AirAttack(u32 kind) RETAIL(FUN_00148e38);
    void Grounded(TimeClock* clock, u32 mayJump, u32 cross, s32* next) RETAIL(FUN_00148ff0);
    void Rise(TimeClock* clock, u32 kind, s32* next) RETAIL(FUN_001491e0);
    void Hang(TimeClock* clock, u32 kind, u32 unused, s32* next) RETAIL(FUN_001493d8);
    void FallFrame(TimeClock* clock, u32 kind, s32* next) RETAIL(FUN_001495b0);
    void Frame(f32 cross, f32 circle, TimeClock* clock, u32 mayJump) RETAIL_N32(FUN_00149818);
};
CHECK_OFFSET(JumpController, airTurn, 0x10);
CHECK_OFFSET(JumpController, stateStart, 0x20);
CHECK_OFFSET(JumpController, agent, 0x2C);
CHECK_SIZE(JumpController::Bits, 4);
CHECK_SIZE(JumpController, 0x30);

struct SpinController
{
    enum State : u32
    {
        StateNone = 0,
        StateSpinningTied = 1,
        StateSpinning = 2,
        StateRecovering = 3,
        StateNoNext = 4,
    };

    union Bits
    {
        u32 value;
        struct
        {
            u32 state : 4;
            u32 next : 4;
            u32 buttonHeld : 1;
            u32 unused9 : 23;
        };
    };

    enum Property : u32
    {
        PropSpinSpeed = 9,
        PropSpinSeconds = 10,
        PropRecoverySeconds = 11,
        TaggedSpinTurn = 3,
    };

    Bits bits;
    s32 stateStart;
    s32 stateTicks;
    s32 sweepAngle;
    CharacterAgent* agent;

    static SpinController* Construct(SpinController* spin, CharacterAgent* agent) RETAIL(FUN_0015fe60);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0015fe90);
    void Reset() RETAIL(FUN_0015feb8);
    void Sweep(f32 reach, f32 pushBack) RETAIL_N32(FUN_0014e500);
    u32 Start() RETAIL(FUN_0014e950);
    u32 End(u32 unused) RETAIL(FUN_0014ea60);
    void Frame(f32 button, f32 unused, f32 stick, TimeClock* clock) RETAIL_N32(FUN_0014ebe0);
};
CHECK_OFFSET(SpinController, sweepAngle, 0xC);
CHECK_SIZE(SpinController::Bits, 4);
CHECK_SIZE(SpinController, 0x14);

struct WalkController
{
    enum State : u32
    {
        StateNone = 1,
        StateIdle = 2,
        StateShuffling = 3,
        StateWalking = 4,
        StateRunning = 5,
        StateStrafing = 6,
        StateInAir = 7,
        StateSlamming = 8,
        StatePushed = 9,
    };

    union Bits
    {
        u32 value;
        struct
        {
            u32 state : 4;
            u32 next : 4;
            u32 strafeHeld : 1;
            u32 pushVelocity : 1;
            u32 pushEases : 1;
            u32 pushHolds : 1;
            u32 unused12 : 20;
        };
    };

    enum Property : u32
    {
        PropWalkSpeed = 6,
        PropRunSpeed = 7,
        PropStrafeSpeed = 8,
        TaggedIdleTurn = 0,
        TaggedWalkTurn = 1,
        TaggedRunTurn = 2,
    };

    Bits bits;
    f32 strafe;
    s32 pushTicks;
    s32 stateStart;
    s32 stoodTime;
    u8 unused14[0xC];
    Vector4 pushFrom;
    Vector4 pushTo;
    Vector4 pushVelocity;
    CharacterAgent* agent;
    f32 pushSpeedFrom;
    f32 pushSpeedTo;
    f32 airSpeed;
    s32 airTurn;
    u8 unused64[0xC];
    Vector4 moveDirection;
    Vector4 faceDirection;
    f32 speed;
    s32 turn;
    u8 unused98[8];

    static WalkController* Construct(WalkController* walk, CharacterAgent* agent) RETAIL(FUN_001602b8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001602e8);
    void Reset() RETAIL(FUN_00160310);
    void ResetCopy() RETAIL(FUN_00160570);
    f32 TopSpeed() RETAIL(FUN_00160250);
    u32 Strafes() RETAIL(FUN_00160640);
    void BeIdle() RETAIL(FUN_001603e0);
    void PushAtSpeed(f32 from, f32 to, s32 ticks) RETAIL_N32(FUN_00160420);
    void PushAtVelocity(const Vector4* from, const Vector4* to, s32 ticks) RETAIL(FUN_00160468);
    u32 BouncePush(f32 restitution, const Vector4* normal) RETAIL_N32(FUN_001604b8);
    u32 NextState(f32 stick, f32 strafe, TimeClock* clock) RETAIL_N32(FUN_0014efe0);
    void AskTurn(f32 turn, TimeClock* clock, const s32* rate) RETAIL_N32(FUN_0014f330);
    void AskMove(u32 straight) RETAIL(FUN_0014f628);
    void Strafe(f32 unused, f32 strafe, TimeClock* clock, s32* next) RETAIL_N32(FUN_0014f778);
    void Pushed(f32 stick, f32 strafe, TimeClock* clock, s32* next) RETAIL_N32(FUN_0014fb10);
    u32 Frame(f32 strafe, f32 turn, TimeClock* clock, const Vector4* stick) RETAIL_N32(FUN_0014fdf8);
};
CHECK_OFFSET(WalkController, stoodTime, 0x10);
CHECK_OFFSET(WalkController, pushFrom, 0x20);
CHECK_OFFSET(WalkController, agent, 0x50);
CHECK_OFFSET(WalkController, airTurn, 0x60);
CHECK_OFFSET(WalkController, moveDirection, 0x70);
CHECK_OFFSET(WalkController, turn, 0x94);
CHECK_SIZE(WalkController::Bits, 4);
CHECK_SIZE(WalkController, 0xA0);

class CharacterLink : public JointHook
{
public:
    enum State : u32
    {
        StateDetached = 0,
        StateTied = 1,
        StateSlamming = 2,
    };

    enum Gait : u32
    {
        GaitNone = 0,
        GaitIdle = 1,
        GaitWalking = 2,
        GaitRunning = 3,
        GaitShuffling = 4,
    };

    enum Hold : u32
    {
        HoldNone = 0,
        HoldSeen = 1,
        HoldHands = 2,
    };

    union Bits
    {
        u32 value;
        struct
        {
            u32 state : 4;
            u32 gait : 4;
            u32 hold : 4;
            u32 leader : 1;
            u32 secondWasProjectile : 1;
            u32 unused14 : 18;
        };
    };

    Bits bits;
    CharacterAgent* character;
    Reference* second;
    Reference* leader;
    u8 unused14[0xC];
    Vector4 upperArm;
    Vector4 forearm;
    f32 stretch;
    u8 unused44[0xC];
    Vector4 shoulder;
    Vector4 shoulderNow;
    Vector4 shoulderShift;
    Vector4 handPoint;
    Vector4 chain[5];
    f32 reach;
    u8 unusedE4[0xC];
    Vector4 elbow;
    Vector4 hand;
    void* ikChain;
    u8 unused114[0x8C];
    s32 slamStart;
    f32 slamSeconds;
    f32 slamCooldown;
    u8 unused1AC[4];
    Matrix4x4 secondMatrix;
    Vector4 swingPosition;
    Vector4 swingVelocity;
    f32 swingLength;
    f32 blendIn;
    u8 unused218[8];

    static CharacterLink* Construct(CharacterLink* link, CharacterAgent* character, CharacterAgent* other, u32 leader)
        RETAIL(FUN_0014d7f8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0014dc18);
    void Attach(OgiAnimator* animator) RETAIL(FUN_0015f9a8);
    void Detach(OgiAnimator* animator) RETAIL(FUN_0015fa90);
    u32 PoseJoint(JointAnimator* animator, Matrix4x4* matrix) RETAIL(FUN_0014c748);
    void SolveArms() RETAIL(FUN_0014d178);
    s32 SolveChain(const Vector4* start, const Vector4* end) RETAIL(FUN_0014d5f0);
    u32 StartSlam(const s32* time) RETAIL(FUN_0014dd18);
    void Frame(f32 circle, TimeClock* clock) RETAIL_N32(FUN_0014de38);
    void SecondGait(const Vector4* velocity, const Vector4* facing) RETAIL(FUN_0014e0a8);
    void SetStretch(f32 stretch) RETAIL_N32(FUN_0015f968);
    f32 SpineLean() RETAIL(FUN_0015f970);
    f32 ThreeQuartersStretch() RETAIL(FUN_0015f988);
    u32 MidSlam() RETAIL(FUN_0015fb70);
    f32 SlamLeanWeight() RETAIL(FUN_0015fc30);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0015fd10);
    CharacterAgent* Leader() RETAIL(FUN_0015fdc0);
    CharacterAgent* Second() RETAIL(FUN_0015fe08);
};
CHECK_OFFSET(CharacterLink, bits, 0x4);
CHECK_OFFSET(CharacterLink, upperArm, 0x20);
CHECK_OFFSET(CharacterLink, stretch, 0x40);
CHECK_OFFSET(CharacterLink, shoulder, 0x50);
CHECK_OFFSET(CharacterLink, handPoint, 0x80);
CHECK_OFFSET(CharacterLink, chain, 0x90);
CHECK_OFFSET(CharacterLink, reach, 0xE0);
CHECK_OFFSET(CharacterLink, elbow, 0xF0);
CHECK_OFFSET(CharacterLink, ikChain, 0x110);
CHECK_OFFSET(CharacterLink, slamStart, 0x1A0);
CHECK_OFFSET(CharacterLink, secondMatrix, 0x1B0);
CHECK_OFFSET(CharacterLink, swingPosition, 0x1F0);
CHECK_OFFSET(CharacterLink, swingLength, 0x210);
CHECK_OFFSET(CharacterLink, blendIn, 0x214);
CHECK_SIZE(CharacterLink::Bits, 4);
CHECK_SIZE(CharacterLink, 0x220);

struct CharacterBody
{
    CharacterAgent* agent;
    f32 height;
    f32 radius;
    f32 crouchHeight;
    f32 crouchRadius;
    CollisionHull standingHull;
    CollisionHull crouchHull;
    s32 probeExitPoints[7];
    u8 unused70[0x10];
    Vector4 probeOffsets[7];
    u8 unusedF0[0x10];
    f32 probeWeights[7];
    u8 unused11C[4];
    s32 probeCount;
    u8 unused124[0xC];

    static CharacterBody* Construct(CharacterBody* body, CharacterAgent* agent) RETAIL(FUN_0013fee0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0013ff48);
    void SetSizes() RETAIL(FUN_0013c6c8);
    void SetCrashSizes() RETAIL(FUN_0013c3c0);
    void SetMechaSizes() RETAIL(FUN_0013c540);
};
CHECK_OFFSET(CharacterBody, standingHull, 0x14);
CHECK_OFFSET(CharacterBody, crouchHull, 0x34);
CHECK_OFFSET(CharacterBody, probeExitPoints, 0x54);
CHECK_OFFSET(CharacterBody, probeOffsets, 0x80);
CHECK_OFFSET(CharacterBody, probeWeights, 0x100);
CHECK_OFFSET(CharacterBody, probeCount, 0x120);
CHECK_SIZE(CharacterBody, 0x130);

struct TargetLock
{
    union Bits
    {
        u32 value;
        struct
        {
            u32 unused0 : 8;
            u32 kindCount : 4;
            u32 takesUntargettable : 1;
            u32 unused13 : 19;
        };
    };

    Bits bits;
    u32 blockingKinds;
    u8 unused08[8];
    Vector4 offset;
    f32 length;
    f32 nearHalf;
    f32 farHalf;
    u8 kinds[0x30 / 2][2];
    s32 seenTime;
    Reference* target;
    Reference* marker;
    u8 unused68[8];
    Matrix4x4 targetMatrix;
    Matrix4x4 hullMatrix;
    CollisionHull hull;

    static TargetLock* Construct(TargetLock* lock) RETAIL(FUN_0015d098);
    void Reset() RETAIL(FUN_0015d0e8);
    void MakeHull(u32 flat) RETAIL(FUN_0015cd88);
    void SetShape(f32 length, f32 nearHalf, f32 farHalf) RETAIL_N32(FUN_00161c38);
    void SetFlatShape(f32 length, f32 nearHalf, f32 farHalf) RETAIL_N32(FUN_00161c68);
    void AddKind(u32 kind, u32 priority) RETAIL(FUN_00161d58);
    u32 CanTarget(InstanceContext* instance) RETAIL(FUN_0015c8e8);
    void Search(TimeClock* clock, InstanceContext* owner, InstanceContext* holder) RETAIL(FUN_0015d1c0);
    void Keep(TimeClock* clock, InstanceContext* owner, InstanceContext* holder) RETAIL(FUN_00161c98);
    void Drop() RETAIL(FUN_0015d8a8);
    void PlaceMarker(InstanceContext* owner, InstanceContext* holder) RETAIL(FUN_0015c9d0);
    u32 TargetPoint(Vector4* point) RETAIL(FUN_00161d28);
};
CHECK_OFFSET(TargetLock, offset, 0x10);
CHECK_OFFSET(TargetLock, kinds, 0x2C);
CHECK_OFFSET(TargetLock, seenTime, 0x5C);
CHECK_OFFSET(TargetLock, targetMatrix, 0x70);
CHECK_OFFSET(TargetLock, hull, 0xF0);
CHECK_SIZE(TargetLock::Bits, 4);
CHECK_SIZE(TargetLock, 0x110);

struct TargetEntry
{
    Reference* instance;
    s32 score;
};
CHECK_SIZE(TargetEntry, 8);

struct ClawController
{
    enum State : u32
    {
        StateReady = 0,
        StateReaching = 1,
        StateFlying = 2,
        StateReturning = 3,
        StatePulled = 4,
        StateHanging = 5,
        StateLettingGo = 6,
        StateDropped = 7,
        StateJumpedOff = 8,
        StateLeaping = 9,
        StateWindingUp = 10,
        StateSwipingOut = 11,
        StateSwipingBack = 12,
        StateAfterSwipe = 13,
        StateNoNext = 14,
    };

    enum Grab : u32
    {
        GrabNone = 0,
        GrabHook = 1,
        GrabPoint = 2,
        GrabSwipe = 3,
    };

    union Bits
    {
        u32 value;
        struct
        {
            u32 state : 4;
            u32 next : 4;
            u32 grab : 3;
            u32 unused11 : 1;
            u32 circleHeld : 1;
            u32 crossHeld : 1;
            u32 unused14 : 18;
        };
    };

    Bits bits;
    s32 stateStart;
    s32 duration;
    s32 circleTime;
    CharacterAgent* agent;
    Reference* graple;
    s32 grabYaw;
    s32 startYaw;
    Vector4 hand;
    Vector4 claw;
    Vector4 from;
    Vector4 to;
    TargetLock lock;

    static ClawController* Construct(ClawController* claw, CharacterAgent* agent) RETAIL(FUN_001466b8);
    void Reset() RETAIL(FUN_00146740);
    void Frame(f32 circle, f32 cross, TimeClock* clock) RETAIL_N32(FUN_001467d0);
    void AimPoints(Vector4* hand, s32* facingYaw, Vector4* point, s32* grabYaw, Vector4* grabPoint) RETAIL(FUN_001445f0);
    void PlaceGraple(TimeClock* clock, const Vector4* claw, const Vector4* hand) RETAIL(FUN_00144a90);
    void Ready(TimeClock* clock, u32 circle, s32* next) RETAIL(FUN_00144e28);
    void Reach(TimeClock* clock, u32 circle, s32* next) RETAIL(FUN_00145050);
    void Fly(TimeClock* clock, u32 circle, s32* next) RETAIL(FUN_001451e0);
    void Retract(TimeClock* clock, u32 circle, s32* next) RETAIL(FUN_00145518);
    void Pull(TimeClock* clock, u32 circle, s32* next) RETAIL(FUN_001456e0);
    void LetGo(TimeClock* clock, u32 cross, s32* next) RETAIL(FUN_00145b58);
    void Leap(TimeClock* clock, s32* next) RETAIL(FUN_00145c30);
    void WindUp(TimeClock* clock, u32 circle, s32* next) RETAIL(FUN_00145e18);
    void SwipeOut(TimeClock* clock, u32 circle, s32* next) RETAIL(FUN_00146298);
    void SwipeBack(TimeClock* clock, u32 circle, s32* next) RETAIL(FUN_001464a8);
};
CHECK_OFFSET(ClawController, agent, 0x10);
CHECK_OFFSET(ClawController, hand, 0x20);
CHECK_OFFSET(ClawController, to, 0x50);
CHECK_OFFSET(ClawController, lock, 0x60);
CHECK_SIZE(ClawController::Bits, 4);
CHECK_SIZE(ClawController, 0x170);

struct Gun
{
    enum State : u32
    {
        StatePutAway = 0,
        StateDrawing = 1,
        StateOut = 2,
        StatePuttingAway = 3,
        StateCharging = 4,
        StateCharged = 5,
        StateShot = 6,
        StateNoNext = 7,
    };

    union Bits
    {
        u32 value;
        struct
        {
            u32 state : 4;
            u32 next : 4;
            u32 squareHeld : 1;
            u32 secondCount : 4;
            u32 ammo : 7;
            u32 unused20 : 12;
        };
    };

    enum Lock : u32
    {
        LockOnFoot = 0,
        LockVehicle = 1,
        LockMecha = 2,
        LockArea24 = 3,
    };

    CharacterAgent* agent;
    Reference* gunInstance;
    Bits bits;
    s32 duration;
    s32 stateStart;
    s32 shotTime;
    f32 shotCharge;
    u8 unused1C[4];
    TargetLock locks[4];

    static Gun* Construct(Gun* gun, CharacterAgent* agent) RETAIL(FUN_00149f28);
    void Reset() RETAIL(FUN_0015ee90);
    void Frame(f32 square, f32 allowed, TimeClock* clock) RETAIL_N32(FUN_0014a100);
    u32 Shoot(f32 charge, TimeClock* clock) RETAIL_N32(FUN_00149d78);
    InstanceContext* Target() RETAIL(FUN_0014a730);
    u32 AimPoint(Vector4* point) RETAIL(FUN_0014a7d0);
    u32 TakeAmmo(u32 count) RETAIL(FUN_0015ef58);
    u32 AddAmmo(s32 amount) RETAIL(FUN_0015f010);
    u32 AddSecondCount(s32 amount) RETAIL(FUN_0015efb8);
    u32 ShotWithin(s32 ticks) RETAIL(FUN_0015f078);
};
CHECK_OFFSET(Gun, bits, 0x8);
CHECK_OFFSET(Gun, shotTime, 0x14);
CHECK_OFFSET(Gun, shotCharge, 0x18);
CHECK_OFFSET(Gun, locks, 0x20);
CHECK_SIZE(Gun::Bits, 4);
CHECK_SIZE(Gun, 0x460);

struct ProceduralJoint
{
    enum Kind : s32
    {
        KindNone = 0,
        KindDangling = 1,
        KindLeg = 2,
        KindSlopeTilt = 3,
        KindSquash = 4,
    };

    Vector4 anchor;
    Vector4 motion;
    Vector4 slowMotion;
    s32 angles[3];
    u32 unused3C;
    Vector4 normal;
    s32 kind;
    f32 normalSpeed;
    s32 anchorExitPoint;
    s32 joint;
    f32 halfLife;
    f32 slowHalfLife;
    f32 gain;
    f32 secondGain;
    f32 unused70;
    f32 limit;
    f32 secondLimit;
    s32 axis;
    s32 secondAxis;
    s32 slot;
    s32 secondSlot;
    u8 started;
    u8 unused8D[3];

    static ProceduralJoint* Construct(ProceduralJoint* joint) RETAIL(FUN_0015f528);
    void Reset() RETAIL(FUN_0015f550);
    void MakeDangling(f32 halfLife, f32 slowHalfLife, f32 gain, f32 secondGain, f32 unused, f32 limit, f32 secondLimit,
                      s32 anchorExitPoint, s32 joint, s32 slot, s32 secondSlot, s32 axis, s32 secondAxis) RETAIL_N32(FUN_0015f610);
    void MakeLeg(s32 joint) RETAIL(FUN_0015f798);
    void MakeSlopeTilt(f32 normalSpeed, s32 joint) RETAIL_N32(FUN_0015f7a8);
    void MakeSquash(s32 joint) RETAIL(FUN_0015f7c0);
    void Step(f32 seconds, CharacterAgent* agent) RETAIL_N32(FUN_0014bdc0);
    void Still(CharacterAgent* unused) RETAIL(FUN_0015f860);
    void Settle(CharacterAgent* agent) RETAIL(FUN_0015f7d0);
    u32 ChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0015f8d0);
};
CHECK_OFFSET(ProceduralJoint, normal, 0x40);
CHECK_OFFSET(ProceduralJoint, halfLife, 0x60);
CHECK_OFFSET(ProceduralJoint, started, 0x8C);
CHECK_SIZE(ProceduralJoint, 0x90);

class ProceduralJoints : public JointHook
{
public:
    CharacterAgent* agent;
    s32 count;
    ProceduralJoint* elements;
    u8 attached;
    u8 unused11[3];
    f32 legStretchA;
    f32 legStretchB;
    f32 footTiltA;
    f32 footTiltB;
    u8 placesFeet;
    u8 squashes;
    u8 unused26[2];
    f32 squash;
    f32 squashSpeed;

    static ProceduralJoints* Construct(ProceduralJoints* joints, CharacterAgent* agent) RETAIL(FUN_0015f1a8);
    void SetUp() RETAIL(FUN_0014a940);
    void MakeElements(s32 count) RETAIL(FUN_0015f0c8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0015f1f8);
    void Attach(OgiAnimator* animator) RETAIL(FUN_0015f370);
    void Detach(OgiAnimator* animator) RETAIL(FUN_0015f3f0);
    u32 PoseJoint(JointAnimator* animator, Matrix4x4* matrix) RETAIL(FUN_0014b7d0);
    void Frame(TimeClock* clock) RETAIL(FUN_0014b640);
    void PlaceFeet(f32 seconds) RETAIL_N32(FUN_0014add0);
    void Squash(f32 squash) RETAIL_N32(FUN_0015f2c0);
    void SetSquash(f32 squash) RETAIL_N32(FUN_0015f2f8);
    void Still() RETAIL(FUN_0015f308);
    u32 ChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0015f470);
};
CHECK_OFFSET(ProceduralJoints, elements, 0xC);
CHECK_OFFSET(ProceduralJoints, legStretchA, 0x14);
CHECK_OFFSET(ProceduralJoints, placesFeet, 0x24);
CHECK_OFFSET(ProceduralJoints, squash, 0x28);
CHECK_SIZE(ProceduralJoints, 0x30);

class LookController : public JointHook
{
public:
    CharacterAgent* agent;
    u8 attached;
    u8 unused09[3];
    f32 carrySide;
    f32 carryForward;
    f32 carrySize;
    u8 carrying;
    u8 unused19[7];
    Vector4 lookPoint;
    u8 looksAtPoint;
    u8 unused31[3];
    f32 freeLookX;
    f32 freeLookY;
    f32 pitchMin;
    f32 pitchMax;
    f32 carryPitchMax;
    f32 yawMin;
    f32 yawMax;
    f32 pitch;
    f32 yaw;
    f32 pitchSpeed;
    f32 yawSpeed;
    f32 restSeconds;
    u8 unused64[0xC];
    Vector4 aim;
    Vector4 aimPoint;
    u8 hasAimPoint;
    u8 unused91[3];
    s32 angles[5][3];

    static LookController* Construct(LookController* look, CharacterAgent* agent) RETAIL(FUN_00147310);
    void Reset() RETAIL(FUN_00147380);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0015eb68);
    void Attach(OgiAnimator* animator) RETAIL(FUN_0015ebd8);
    void Detach(OgiAnimator* animator) RETAIL(FUN_0015ecc0);
    u32 PoseJoint(JointAnimator* animator, Matrix4x4* matrix) RETAIL(FUN_001480b8);
    void Frame(TimeClock* clock) RETAIL(FUN_00147618);
    void StepLook(TimeClock* clock) RETAIL(FUN_00146d98);
    void Relax(TimeClock* clock) RETAIL(FUN_00147a88);
    void AimRotation(const Matrix4x4* joint, u32 axis, u32 negate, const Vector4* point, Vector4* rotation) RETAIL(FUN_00147dc0);
    void SetCarried(f32 side, f32 forward, f32 size, u32 carrying) RETAIL_N32(FUN_0015eda8);
    void SetLookPoint(const Vector4* point, u32 has) RETAIL(FUN_0015edc0);
    void SetAimPoint(const Vector4* point, u32 has) RETAIL(FUN_0015edd0);
};
CHECK_OFFSET(LookController, lookPoint, 0x20);
CHECK_OFFSET(LookController, pitch, 0x50);
CHECK_OFFSET(LookController, restSeconds, 0x60);
CHECK_OFFSET(LookController, aim, 0x70);
CHECK_OFFSET(LookController, angles, 0x94);
CHECK_SIZE(LookController, 0xD0);

class SpringSkeleton : public JointHook
{
public:
    enum Blend : u32
    {
        BlendedOut = 0,
        BlendingIn = 1,
        BlendedIn = 2,
        BlendingOut = 3,
        BlendNone = 4,
    };

    union Flags
    {
        u32 value;
        struct
        {
            u32 attached : 1;
            u32 turnsAxis : 1;
            u32 axisTurned : 1;
            u32 blend : 4;
            u32 requestedBlend : 4;
            u32 unused11 : 21;
        };
    };

    Flags flags;
    f32 blend;
    s32 blendStart;
    s32 blendTicks;
    u8 unused14[0xC];
    SpringBody body;
    Reference* instance;
    u8 unused64[0xC];
    Matrix4x4 instanceMatrix;
    Matrix4x4 toInstance;
    Vector4 axis;
    Vector4 instanceAxis;

    static SpringSkeleton* Construct(SpringSkeleton* skeleton, u32 passes, InstanceContext* instance) RETAIL(FUN_00190a18);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_001919d0);
    u32 AttachToInstance() RETAIL(FUN_00190280);
    u32 DetachFromInstance() RETAIL(FUN_00190328);
    void PoseJointFromPoints(u32 joint, u32 toward, JointAnimator* animator) RETAIL(FUN_00191900);
    void TurnJointToward(u32 joint, u32 toward, JointAnimator* animator) RETAIL(FUN_001903e0);
    void StepBlend(TimeClock* clock) RETAIL(FUN_00190738);
    void BlendIn(s32 ticks) RETAIL(FUN_00191a38);
};
CHECK_OFFSET(SpringSkeleton, body, 0x20);
CHECK_OFFSET(SpringSkeleton, instance, 0x60);
CHECK_OFFSET(SpringSkeleton, instanceMatrix, 0x70);
CHECK_OFFSET(SpringSkeleton, axis, 0xF0);
CHECK_SIZE(SpringSkeleton::Flags, 4);
CHECK_SIZE(SpringSkeleton, 0x110);

class GrapleRope : public SpringSkeleton
{
public:
    SpringChain* chain;
    u8 unused114[0xC];

    void Destroy(u32 destroyFlags) RETAIL(FUN_00162148);
    void Attach(OgiAnimator* animator) RETAIL(FUN_00162210);
    void Detach(OgiAnimator* animator) RETAIL(FUN_00162270);
    u32 PoseJoint(JointAnimator* animator, Matrix4x4* matrix) RETAIL(FUN_001622d0);
    void Step(TimeClock* clock, const Vector4* gravity, const Vector4* hook, const Vector4* anchor) RETAIL(FUN_00162190);
};
CHECK_OFFSET(GrapleRope, chain, 0x110);
CHECK_SIZE(GrapleRope, 0x120);

class Ragdoll : public SpringSkeleton
{
public:
    void Destroy(u32 destroyFlags) RETAIL(FUN_00161dc8);
    void Attach(OgiAnimator* animator) RETAIL(FUN_00161e10);
    void Detach(OgiAnimator* animator) RETAIL(FUN_00161f50);
    u32 PoseJoint(JointAnimator* animator, Matrix4x4* matrix) RETAIL(FUN_0015d930);
};

extern "C"
{
    extern struct Reference* g_OperatedInstance RETAIL(D_0030A930);
    void RowsAlong(Vector4* rows, const Vector4* direction, u32 along, u32 second, u32 across, u32 axis) RETAIL(FUN_0014c538);
    extern const GccVTableEntry g_JointHookVTable[] RETAIL(D_002F0380);
    extern const GccVTableEntry g_ProceduralJointsVTable[] RETAIL(D_002F3550);
    extern const GccVTableEntry g_LookControllerVTable[] RETAIL(PlayableCharacterRelated_Methods);
    extern const GccVTableEntry g_GrapleRopeVTable[] RETAIL(D_002F35B0);
    extern const GccVTableEntry g_RagdollVTable[] RETAIL(D_002F35E0);
    extern const GccVTableEntry g_SpringSkeletonVTable[] RETAIL(D_002F5D48);

    GrapleRope* ConstructGrapleRope(f32 mass, void* memory, InstanceContext* instance) RETAIL_N32(FUN_00162098);

    void TurnAnglesToward(f32 seconds, s32* angles, const s32* targets) RETAIL_N32(FUN_00147448);
    s32 CompareTargets(const TargetEntry* first, const TargetEntry* second) RETAIL(func_00161C28);
    u32 TimeReached(const TimeClock* clock, s32 time, s32 end, s32 divisor) RETAIL(FUN_0015de38);
    void InvertRotation(Vector4* rotation) RETAIL(FUN_0015de60);

    void InitCharacterControllerGlobals(u32 initialize, u32 priority) RETAIL(FUN_0015da18);
    void CharacterControllerGlobalsConstructor() RETAIL(FUN_00162338);

    extern TargetEntry g_Targets[64] RETAIL(D_0030BBE0);
    extern u32 g_TargetCount RETAIL(D_0030992C);
    extern Vector4 g_ClawLockOffset RETAIL(D_0030BB80);
    extern Vector4 g_ClawGrabOffset RETAIL(D_0030BB90);
    extern Vector4 g_GunOnFootLockOffset RETAIL(D_0030BBA0);
    extern Vector4 g_GunVehicleLockOffset RETAIL(D_0030BBB0);
    extern Vector4 g_GunMechaLockOffset RETAIL(D_0030BBC0);
    extern Vector4 g_GunArea24LockOffset RETAIL(D_0030BBD0);
}

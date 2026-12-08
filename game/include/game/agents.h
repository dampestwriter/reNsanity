#pragma once

#include "common.h"
#include "game/agentparts.h"
#include "game/collision.h"
#include "game/events.h"
#include "game/instances.h"

struct ChunkData;
struct ChunkLinkData;
struct TimeClock;

struct AttackEvent : GameEvent
{
    static constexpr u16 EventId = 0x1801;

    u32 kind;

    static AttackEvent* Construct(AttackEvent* event, u32 kind, Reference** attacker, u32 kinds) RETAIL(InitObjectEventCaller);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00141c88);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_00141c28);
};
CHECK_OFFSET(AttackEvent, kind, 0x14);
CHECK_SIZE(AttackEvent, 0x18);

inline void QueueAttack(InstanceContext* target, u32 kind, InstanceContext* attacker, u32 kinds);

extern "C"
{
    extern const GccVTableEntry g_AttackEventVTable[] RETAIL(ObjectEventCaller_Methods);
    extern const GccVTableEntry g_AttackEventBaseVTable[] RETAIL(D_002F2E98);
}

enum AgentBehaviourSlot : u32
{
    OnSpawn = 0,
    OnTrigger = 1,
    OnDamage = 2,
    OnTouch = 3,
    OnHeadbutt = 4,
    OnLand = 5,
    OnSpinAttacked = 6,
    OnBodyslamAttacked = 7,
    OnSlideAttacked = 8,
    OnThrownAttacked = 0xA,
    OnCrateFalling = 0xB,
    OnCrateLanded = 0xC,
};

class BasicAgent : public Agent
{
public:
    static BasicAgent* Construct(BasicAgent* agent, InstanceCreator* creator, PropertyHolder* holder, AgentPart* part)
        RETAIL(FUN_00141318);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00141350);
    void ApplyState(u32 resetEntry) RETAIL(FUN_0013de20);
    u32 IsCrate() RETAIL(FUN_0013e8b0);
    void StartFall() RETAIL(FUN_0013e8b8);
    void Unsupported() RETAIL(FUN_0013e8c0);
    void Contact(const ContactMessage* message, InstanceContext* sender, u32 physical) RETAIL(FUN_00141480);
    void Touched(InstanceContext* other, const Vector4* normal) RETAIL(FUN_001413d8);
    void Attacked(const AttackEvent* event, InstanceContext* sender) RETAIL(FUN_0013e010);
    void HitBack(InstanceContext* target) RETAIL(FUN_0013e1c8);
    void Push(InstanceContext* other) RETAIL(FUN_00141538);
    void Launch(const Vector4* velocity) RETAIL(FUN_00141588);
    u32 LineOfSight(const Vector4* from, Vector4* way, u32 mask, InstanceQuery* hit, u32 instanceMask) RETAIL(FUN_00141290);
};
CHECK_SIZE(BasicAgent, 0x60);

class PickupAgent : public BasicAgent
{
public:
    static PickupAgent* Construct(PickupAgent* agent, InstanceCreator* creator, PropertyHolder* holder, AgentPart* part)
        RETAIL(FUN_001419b8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0013ef10);
    void ApplyState(u32 resetEntry) RETAIL(FUN_00141998);
    void Bumped(InstanceContext* other, const Vector4* motion, const Vector4* normal) RETAIL(FUN_0013ef98);
    void Contact(const ContactMessage* message, InstanceContext* sender, u32 physical) RETAIL(FUN_001419f0);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_0013efa8);
    void Frame(TimeClock* clock) RETAIL(FUN_0013efa0);
};

union CrateAgentState
{
    u32 value;
    struct
    {
        u32 broken : 1;
        u32 current : 4;
        u32 asked : 4;
        u32 wait : 8;
        u32 unused17 : 15;
    };
};
CHECK_SIZE(CrateAgentState, 4);

class CrateAgent : public BasicAgent
{
public:
    enum States : u32
    {
        StateResting = 0,
        StateSettled = 1,
        StateLaunched = 2,
        StateNone = 3,
    };

    CrateAgentState state;
    f32 launchSpeed;
    u8 unused68[0x70 - 0x68];

    static CrateAgent* Construct(CrateAgent* agent, InstanceCreator* creator, PropertyHolder* holder, AgentPart* part)
        RETAIL(FUN_001405a0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0013eb88);
    u32 IsCrate() RETAIL(FUN_0013ec10);
    void StartFall() RETAIL(FUN_00140648);
    void Unsupported() RETAIL(FUN_001406b8);
    void Bumped(InstanceContext* other, const Vector4* motion, const Vector4* normal) RETAIL(FUN_0013ec18);
    void Contact(const ContactMessage* message, InstanceContext* sender, u32 physical) RETAIL(FUN_001406e0);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_0013ec20);
    void Launch(const Vector4* velocity) RETAIL(func_00140700);

    void ApplyState(u32 resetEntry) RETAIL(FUN_00140490);
    u32 Collided(void* other, const Vector4* point, const Vector4* impulse) RETAIL(FUN_0013d190);
    void Frame(TimeClock* clock) RETAIL(FUN_0013d058);
    u32 Fall(TimeClock* clock) RETAIL(FUN_0013caf8);
    void CheckGround(TimeClock* clock, u32* asked) RETAIL(FUN_0013ce58);
    void StartFalling() RETAIL(FUN_001405d8);
};
CHECK_OFFSET(CrateAgent, state, 0x60);
CHECK_OFFSET(CrateAgent, launchSpeed, 0x64);
CHECK_SIZE(CrateAgent, 0x70);

class CreatureAgent : public BasicAgent
{
public:
    enum Slot : u32
    {
        FallFrameSlot = 23,
        StartFallingSlot = 24,
        LandSlot = 25,
    };

    Vector4 velocity;

    static CreatureAgent* Construct(CreatureAgent* agent, InstanceCreator* creator, PropertyHolder* holder, AgentPart* part)
        RETAIL(FUN_00140950);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0013e8d8);
    void Bumped(InstanceContext* other, const Vector4* motion, const Vector4* normal) RETAIL(FUN_0013e8f8);
    void Contact(const ContactMessage* message, InstanceContext* sender, u32 physical) RETAIL(FUN_00140ae0);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_00140ca0);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_0013e908);
    void Attacked(const AttackEvent* event, InstanceContext* sender) RETAIL(FUN_00140ac0);
    void FallFrame() RETAIL(FUN_00140908);
    void StartFalling(u32 tell) RETAIL(FUN_001409b0);
    void Land(u32 tell) RETAIL(FUN_001409c8);

    void ApplyState(u32 resetEntry) RETAIL(FUN_0013d5f8);
    u32 Collided(void* other, const Vector4* point, const Vector4* impulse) RETAIL(FUN_00140b90);
    void Frame(TimeClock* clock) RETAIL(FUN_001409e0);
    u32 SnapToGround() RETAIL(SnapInstanceToGround);
};
CHECK_OFFSET(CreatureAgent, velocity, 0x60);
CHECK_SIZE(CreatureAgent, 0x70);

union CharacterLocks
{
    u32 value;
    struct
    {
        u32 turn : 1;
        u32 moveZ : 1;
        u32 moveX : 1;
        u32 cross : 1;
        u32 square : 1;
        u32 circle : 1;
        u32 shoulders : 1;
        u32 unused7 : 25;
    };
};
CHECK_SIZE(CharacterLocks, 4);

struct CharacterButtons
{
    static constexpr u32 LockAll = 0xFFFFFFFF;

    CharacterLocks locked;
    f32 turn;
    f32 moveZ;
    f32 moveX;
    f32 cross;
    f32 square;
    f32 circle;
    f32 shoulders;

    void Clear() RETAIL(FUN_0013e910);
};
CHECK_SIZE(CharacterButtons, 0x20);

union CharacterState
{
    u32 value;
    struct
    {
        u32 previousMode : 4;
        u32 mode : 4;
        u32 standing : 4;
        u32 groundFound : 1;
        u32 noFallEvents : 1;
        u32 dead : 1;
        u32 boxOnly : 1;
        u32 unused16 : 16;
    };
};
CHECK_SIZE(CharacterState, 4);

class CharacterLink;
class GrapleRope;
class LookController;
class ProceduralJoints;
class Vehicle;
struct CharacterBody;
struct ClawController;
struct CrouchController;
struct Gun;
struct JumpController;
struct SpinController;
struct WalkController;

class CharacterAgent : public CreatureAgent
{
public:
    enum Mode : u32
    {
        ModeNone = 0,
        ModeInvincible = 1,
        ModeApplied = 2,
        ModeHurt = 3,
    };

    enum Standing : u32
    {
        StandingNothing = 0,
        StandingGround = 1,
        StandingHull = 2,
        StandingRidden = 3,
    };

    enum MoveMode : u32
    {
        MoveNone = 0,
        MoveSlam = 10,
        MoveSlide = 11,
        MoveSpin = 12,
        MoveLinked = 13,
        MoveThrown = 14,
    };

    CharacterState state;
    u32 modeStart;
    s32 modeTicks;
    u32 linkTime;
    Vector4 fallStart;
    struct ChunkData* homeChunk;
    f32 verticalBoost;
    CrouchController* crouch;
    ClawController* claw;
    JumpController* jump;
    Gun* gun;
    SpinController* spin;
    WalkController* walk;
    CharacterLink* link;
    ProceduralJoints* proceduralJoints;
    Vehicle* vehicle;
    LookController* look;
    CharacterBody* body;
    struct CollisionHull* attackHull;
    struct CollisionHull* linkedAttackHull;
    s32 crushCount;
    Vector4 groundPoint;
    Vector4 moveInput;
    CharacterButtons buttons;
    ReferenceSet triggers;
    f32 slideHitCooldown;
    f32 kickCooldown;
    u8 unused19C[4];
    Vector4 linkedPoint;
    CollisionSurface* floorSurface;
    u8 unused1B4[0xC];
    CollisionHit groundHit;
    Reference* standingOn;
    s32 standingHull;
    u32 standingStamp;
    u8 unused20C[4];
    Vector4 ridePoint;
    Matrix4x4 rideMatrix;
    Vector4 groundNormal;
    s32 heightState;
    f32 heightStateTime;
    f32 heightOffset;
    f32 keptHeightOffset;
    Vector4 lastPosition;
    Reference* pushedBody;
    f32 pushedDistance;
    Reference* probedInstance;
    u8 unused29C[4];
    Vector4 probePush;
    CollisionCache cache;
    f32 rideTurn;
    u8 unused304[0xC];

    static CharacterAgent* Construct(CharacterAgent* agent, InstanceCreator* creator, PropertyHolder* holder, AgentPart* part)
        RETAIL(FUN_00136f70);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0013f920);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_0013e998);
    u32 IsCharacter() RETAIL(FUN_0013e938);
    AgentPart* Part() RETAIL(FUN_0013e960);
    void StartInvincibility(u32 kind) RETAIL(FUN_0013f9a0);
    void CollisionCenter(Vector4* center) RETAIL(FUN_0013fd98);

    void ApplyState(u32 resetEntry) RETAIL(FUN_00131ac8);
    void Bumped(InstanceContext* other, const Vector4* motion, const Vector4* normal) RETAIL(FUN_001377c8);
    void Contact(const ContactMessage* message, InstanceContext* sender, u32 physical) RETAIL(FUN_00137510);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0013be10);
    void Recover() RETAIL(FUN_0013fa50);
    void Freeze() RETAIL(FUN_0013c088);
    void Unfreeze() RETAIL(FUN_0013c1a8);
    void PlayRideSound(f32 strength) RETAIL_N32(FUN_0013fad8);
    void LeaveFootprints(u32 kind) RETAIL(FUN_001378f8);
    void Touched(InstanceContext* other, const Vector4* normal) RETAIL(FUN_00132018);
    void Launch(f32 strength, const Vector4* velocity, InstanceContext* space) RETAIL_N32(FUN_0013fb60);
    void Frame(TimeClock* clock) RETAIL(FUN_00137ab0);
    void FallFrame() RETAIL(FUN_001329c0);
    void StartFalling(u32 tell) RETAIL(FUN_0013f650);
    void Land(u32 tell) RETAIL(FUN_00132b50);

    void CrouchFrame(TimeClock* clock, CharacterPart* part) RETAIL(FUN_0012e478);
    void JumpFrame(TimeClock* clock, CharacterPart* part) RETAIL(FUN_0012e638);
    void SpinFrame(TimeClock* clock, CharacterPart* part) RETAIL(FUN_0012e8e0);
    void LinkFrame(TimeClock* clock, CharacterPart* part) RETAIL(FUN_0012e9e8);
    void WalkFrame(TimeClock* clock, CharacterPart* part) RETAIL(FUN_0012f8c0);
    void Move(f32 seconds, CharacterPart* part, u32 controlled) RETAIL_N32(FUN_00130268);
    void MoveBy(f32 seconds, f32 turn, CharacterPart* part, const Vector4* move, f32* turnOut, u32 mode) RETAIL_N32(FUN_0012fd08);
    void MeasureVelocity(f32 vertical, u32 measured) RETAIL_N32(FUN_0012e328);
    void EaseVelocity(f32 seconds, const Vector4* wanted) RETAIL_N32(FUN_00136168);
    void ApplyGravity(f32 seconds) RETAIL_N32(FUN_00140830);
    void LookFrame(TimeClock* clock) RETAIL(FUN_001308c8);
    void LinkedHits() RETAIL(FUN_00130af0);
    void AttackHits() RETAIL(FUN_00130cb0);
    void TouchHits(TimeClock* clock) RETAIL(FUN_00130e58);
    void Splash() RETAIL(FUN_00131040);
    void HurtFrame(TimeClock* clock) RETAIL(FUN_001315e0);
    void CheckTriggers() RETAIL(FUN_00131290);
    void TellTrigger(struct FollowCamera* camera, InstanceContext* trigger, u32 entered) RETAIL(FUN_00131188);
    void FindGroundPoint() RETAIL(FUN_00134d28);
    void RefreshCache() RETAIL(FUN_001369e8);
    void HullHits() RETAIL(FUN_00136ae0);
    void LiftOntoGround(f32 height, f32 reach) RETAIL_N32(FUN_00136800);
    void MakeBoxOfExitPoints() RETAIL(FUN_00139510);
    f32 ExitPointsHeight() RETAIL(FUN_0012fa90);

    void Solve(f32 lift, f32 seconds, const Vector4* move, const f32* turn, f32* turnOut, u32 mode) RETAIL_N32(FUN_00139678);
    void SolveLinked(f32 seconds, const Vector4* move, const f32* turn, f32* turnOut, u32 mode, u32 steps)
        RETAIL_N32(FUN_0013a470);
    void Probe(f32 seconds, const Vector4* move, Vector4* out) RETAIL_N32(FUN_00138b00);
    u32 RideMove(Vector4* move, f32* turn) RETAIL(FUN_00135730);
    void KeepStanding(s32 contact, const Vector4* point, const Vector4* move, const Vector4* normal, struct ContactSet* contacts)
        RETAIL(FUN_00138700);
    void TellTouched(struct ContactSet* contacts) RETAIL(FUN_001358d0);
    void SendSurfaceMessages(struct ContactSet* contacts) RETAIL(FUN_00135a68);
    void TouchOthers(struct ContactSet* contacts) RETAIL(FUN_00135bc8);
    void ClingToWall(struct ContactSet* contacts) RETAIL(FUN_00135d90);
    u32 CrushedAgents(struct ContactSet* contacts) RETAIL(FUN_001363e8);
    void CheckLinkedCrush(f32 moved, struct ContactSet* contacts, const Vector4* from) RETAIL_N32(FUN_001365e8);
    void MarkUnpushable(struct ContactSet* contacts, u32 mode) RETAIL(FUN_00135568);
    void Crushed() RETAIL(FUN_00136740);
    u32 PlaceAt(const Vector4* position) RETAIL(FUN_00135328);
    u32 ChangeHeight(f32 change) RETAIL_N32(FUN_00135438);
    void SetHeightState(s32 state) RETAIL(FUN_0013f3a8);

    void PushBodies(f32 seconds, struct ContactSet* contacts) RETAIL_N32(FUN_00134780);
    void SlideIntoBody(struct DynamicBody* body) RETAIL(FUN_001330b0);
    void WalkIntoBody(struct DynamicBody* body, const Vector4* point) RETAIL(FUN_001332d0);
    void StandOnBody(struct DynamicBody* body) RETAIL(FUN_00133900);
    void KickPushedBody() RETAIL(FUN_00133a88);
    void KeepPushedBody() RETAIL(FUN_00133c58);
    void PickPushedBody(InstanceContext** touched, s32 count) RETAIL(FUN_00133f60);
    void HoldPushedBody() RETAIL(FUN_00134288);

    void SendAttack(InstanceContext* other, const Vector4* normal) RETAIL(FUN_00132748);
    u32 KindOf(InstanceContext* other) RETAIL(FUN_00131e40);
    u32 ContactAttack(const Vector4* normal) RETAIL(FUN_00131f20);
    u32 MoveModeOf() RETAIL(FUN_00132fe8);
    void TouchQuery(const InstanceQuery* query) RETAIL(FUN_001413e0);
    void TouchedNothing(InstanceContext* other) RETAIL(FUN_0013fd50);
    void AttractPickups(TimeClock* clock, const InstanceQuery* query) RETAIL(FUN_0013f4b0);

    void KnockBack(InstanceContext* from) RETAIL(FUN_001371f0);
    void PushBack(f32 gravity, const Vector4* push, u32 event, InstanceContext* space) RETAIL_N32(FUN_00137010);

    void SetUp(u32 made) RETAIL(FUN_00134e88);
    void TearDown(u32 destroyed) RETAIL(FUN_00135110);
    void Remake() RETAIL(FUN_0013f800);
    void SetVehicle(u32 kind, Agent* other, u32 value) RETAIL(SetPlayerVehicle);
    u32 TakeVehicle(Vehicle* vehicle) RETAIL(FUN_0013b668);
    void LeaveVehicle(u32 replaced) RETAIL(FUN_0013bc60);
    u32 Link(CharacterAgent* other) RETAIL(FUN_00132ca8);
    void Unlink() RETAIL(FUN_00132dc0);
    void Reset() RETAIL(FUN_001317f8);

    void Position(Vector4* position) RETAIL(GetPlayerPosition);
    void PlacePosition(Vector4* position) RETAIL(FUN_0013f8b0);
    f32 HeightOffset() RETAIL(FUN_0013f910);
    u32 Invincible() RETAIL(FUN_0013fa38);
    u32 Linked() RETAIL(FUN_0013fb80);
    u32 HandPoints(Vector4* own, Vector4* other) RETAIL(FUN_0013fbc0);
    u32 Controlled() RETAIL(FUN_0013fc88);
    u32 IsPlayer() RETAIL(FUN_0013f488);
    void SplashPoint(Vector4* point, f32* radius) RETAIL(FUN_0013f430);
    u32 MovingVelocity(Vector4* velocity) RETAIL(FUN_0013fdc0);
    void SetFloorSurface(CollisionSurface* surface) RETAIL(FUN_0013f5c8);
    CollisionSurface* StandingSurface() RETAIL(FUN_00135650);
    void LetGoOfStanding() RETAIL(FUN_00132f20);
    u32 StandsOn(InstanceContext* instance) RETAIL(FUN_0013f748);
    void ResetFall() RETAIL(FUN_0013f790);
    void SendSurfaceMessage(CollisionSurface* surface) RETAIL(SendSurfaceContactMessage);
    u32 FitsAt(u32 kind, u32 push, const Vector4* normal, const Vector4* position) RETAIL(FUN_001380f0);
    u32 FootNormal(Vector4* normal) RETAIL(FUN_00138348);
    f32 WalkTopSpeed() RETAIL(FUN_0013fd18);
    void DrawOverlay() RETAIL(FUN_0013fe28);
};
CHECK_OFFSET(CharacterAgent, state, 0x70);
CHECK_OFFSET(CharacterAgent, modeTicks, 0x78);
CHECK_OFFSET(CharacterAgent, linkTime, 0x7C);
CHECK_OFFSET(CharacterAgent, fallStart, 0x80);
CHECK_OFFSET(CharacterAgent, homeChunk, 0x90);
CHECK_OFFSET(CharacterAgent, verticalBoost, 0x94);
CHECK_OFFSET(CharacterAgent, crouch, 0x98);
CHECK_OFFSET(CharacterAgent, claw, 0x9C);
CHECK_OFFSET(CharacterAgent, jump, 0xA0);
CHECK_OFFSET(CharacterAgent, gun, 0xA4);
CHECK_OFFSET(CharacterAgent, spin, 0xA8);
CHECK_OFFSET(CharacterAgent, walk, 0xAC);
CHECK_OFFSET(CharacterAgent, link, 0xB0);
CHECK_OFFSET(CharacterAgent, proceduralJoints, 0xB4);
CHECK_OFFSET(CharacterAgent, vehicle, 0xB8);
CHECK_OFFSET(CharacterAgent, look, 0xBC);
CHECK_OFFSET(CharacterAgent, body, 0xC0);
CHECK_OFFSET(CharacterAgent, attackHull, 0xC4);
CHECK_OFFSET(CharacterAgent, linkedAttackHull, 0xC8);
CHECK_OFFSET(CharacterAgent, crushCount, 0xCC);
CHECK_OFFSET(CharacterAgent, groundPoint, 0xD0);
CHECK_OFFSET(CharacterAgent, moveInput, 0xE0);
CHECK_OFFSET(CharacterAgent, buttons, 0xF0);
CHECK_OFFSET(CharacterAgent, triggers, 0x110);
CHECK_OFFSET(CharacterAgent, slideHitCooldown, 0x194);
CHECK_OFFSET(CharacterAgent, kickCooldown, 0x198);
CHECK_OFFSET(CharacterAgent, linkedPoint, 0x1A0);
CHECK_OFFSET(CharacterAgent, floorSurface, 0x1B0);
CHECK_OFFSET(CharacterAgent, groundHit, 0x1C0);
CHECK_OFFSET(CharacterAgent, standingOn, 0x200);
CHECK_OFFSET(CharacterAgent, standingHull, 0x204);
CHECK_OFFSET(CharacterAgent, standingStamp, 0x208);
CHECK_OFFSET(CharacterAgent, ridePoint, 0x210);
CHECK_OFFSET(CharacterAgent, rideMatrix, 0x220);
CHECK_OFFSET(CharacterAgent, groundNormal, 0x260);
CHECK_OFFSET(CharacterAgent, heightState, 0x270);
CHECK_OFFSET(CharacterAgent, heightStateTime, 0x274);
CHECK_OFFSET(CharacterAgent, heightOffset, 0x278);
CHECK_OFFSET(CharacterAgent, keptHeightOffset, 0x27C);
CHECK_OFFSET(CharacterAgent, lastPosition, 0x280);
CHECK_OFFSET(CharacterAgent, pushedBody, 0x290);
CHECK_OFFSET(CharacterAgent, pushedDistance, 0x294);
CHECK_OFFSET(CharacterAgent, probedInstance, 0x298);
CHECK_OFFSET(CharacterAgent, probePush, 0x2A0);
CHECK_OFFSET(CharacterAgent, cache, 0x2B0);
CHECK_OFFSET(CharacterAgent, rideTurn, 0x300);
CHECK_SIZE(CharacterAgent, 0x310);

class GenericObjectAgent : public BasicAgent
{
public:
    static GenericObjectAgent* Construct(GenericObjectAgent* agent, InstanceCreator* creator, PropertyHolder* holder,
                                         AgentPart* part) RETAIL(FUN_00141060);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0013ed40);
    void ApplyState(u32 resetEntry) RETAIL(FUN_0013dc68);
    u32 Collided(void* other, const Vector4* point, const Vector4* impulse) RETAIL(FUN_001410c0);
    void Bumped(InstanceContext* other, const Vector4* motion, const Vector4* normal) RETAIL(FUN_0013edc8);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_0013edd0);
    void Attacked(const AttackEvent* event, InstanceContext* sender) RETAIL(FUN_001410a0);
    void Frame(TimeClock* clock) RETAIL(FUN_00141098);
};

class GrabbableAgent : public BasicAgent
{
public:
    static GrabbableAgent* Construct(GrabbableAgent* agent, InstanceCreator* creator, PropertyHolder* holder, AgentPart* part)
        RETAIL(FUN_00140338);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0013ea50);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_0013ead8);
    void Frame(TimeClock* clock) RETAIL(FUN_00140370);
};

class PayGateAgent : public BasicAgent
{
public:
    static PayGateAgent* Construct(PayGateAgent* agent, InstanceCreator* creator, PropertyHolder* holder, AgentPart* part)
        RETAIL(FUN_00141800);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00141bf8);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_00141c20);
    void Frame(TimeClock* clock) RETAIL(FUN_00141c18);
};

class GrapleAgent : public BasicAgent
{
public:
    GrapleRope* rope;
    u8 unused64[0xC];
    Vector4 target;
    Vector4 anchor;

    static GrapleAgent* Construct(GrapleAgent* agent, InstanceCreator* creator, PropertyHolder* holder, AgentPart* part)
        RETAIL(FUN_00140e78);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00140eb0);
    void ApplyState(u32 resetEntry) RETAIL(FUN_00140e20);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_0013ecb0);
    void Frame(TimeClock* clock) RETAIL(FUN_00140f30);
    void Swing(TimeClock* clock) RETAIL(FUN_0013d818);
    void SetEnds(const Vector4* anchor, const Vector4* target) RETAIL(FUN_00140f18);
};
CHECK_OFFSET(GrapleAgent, target, 0x70);
CHECK_OFFSET(GrapleAgent, anchor, 0x80);
CHECK_SIZE(GrapleAgent, 0x90);

class ProjectileAgent : public BasicAgent
{
public:
    void Destroy(u32 destroyFlags) RETAIL(FUN_0013f090);
    void ApplyState(u32 resetEntry) RETAIL(FUN_00141b98);
    void Bumped(InstanceContext* other, const Vector4* motion, const Vector4* normal) RETAIL(FUN_0013f120);
    void Contact(const ContactMessage* message, InstanceContext* sender, u32 physical) RETAIL(FUN_0013f128);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_0013f138);
    void Frame(TimeClock* clock) RETAIL(FUN_0013f130);
};

extern "C"
{
    extern const GccVTableEntry g_AgentVTable[] RETAIL(ObjectInstanceContextBase_Methods);
    extern const GccVTableEntry g_BasicAgentVTable[] RETAIL(D_002F2BA8);
    extern const GccVTableEntry g_PickupAgentVTable[] RETAIL(D_002F2280);
    extern const GccVTableEntry g_CrateAgentVTable[] RETAIL(D_002F2700);
    extern const GccVTableEntry g_CreatureAgentVTable[] RETAIL(D_002F2AD0);
    extern const GccVTableEntry g_CharacterAgentVTable[] RETAIL(PlayableCharacterObjectInstanceContext_Methods);
    extern const GccVTableEntry g_GenericObjectAgentVTable[] RETAIL(D_002F2460);
    extern const GccVTableEntry g_GrabbableAgentVTable[] RETAIL(D_002F2850);
    extern const GccVTableEntry g_PayGateAgentVTable[] RETAIL(D_002F2EB0);
    extern const GccVTableEntry g_GrapleAgentVTable[] RETAIL(ObjectInstanceContextType7_Methods);
    extern const GccVTableEntry g_ProjectileAgentVTable[] RETAIL(ObjectInstanceContextType8_Methods);

    CharacterAgent* CharacterAgentOf(InstanceContext* instance) RETAIL(FUN_0013fce8);

    void InitAgentsModule(u32 initialize, u32 priority) RETAIL(FUN_0013e290);
    void ConstructAgentsModule() RETAIL(FUN_00141ce8);
    extern s32 g_AgentAngleMinus135 RETAIL(D_0030A500);
    extern s32 g_AgentAngle135 RETAIL(D_0030A508);
    extern s32 g_AgentAngleMinus45 RETAIL(D_0030A510);
    extern s32 g_AgentAngle45 RETAIL(D_0030A518);
    extern u32 g_TriggerNodeKinds RETAIL(D_0030A520);
    extern Vector4 g_AgentDown RETAIL(D_0030BAE0);
    extern Vector4 g_GrapleGravity RETAIL(D_0030BAF0);
}

inline void QueueAttack(InstanceContext* target, u32 kind, InstanceContext* attacker, u32 kinds)
{
    Reference* reference = attacker != nullptr ? AddReference(attacker) : nullptr;
    auto* event = AttackEvent::Construct(static_cast<AttackEvent*>(MemoryAllocate(sizeof(AttackEvent))), kind, &reference, kinds);
    Reference* handle = event != nullptr ? AddEventReference(event) : nullptr;
    QueueEvent(target, &handle);
}

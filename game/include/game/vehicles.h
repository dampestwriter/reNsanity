#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/agents.h"
#include "game/collision.h"
#include "game/hull.h"
#include "game/math.h"
#include "game/place.h"
#include "game/reference.h"

class Agent;
class CharacterAgent;
struct ChunkData;
struct ChunkLinkData;
struct CollisionSurface;
struct InstanceContext;
struct ScreenModel;

struct alignas(16) SkidMarks
{
    static constexpr s32 MarkCount = 100;

    u8 active;
    u8 unused01[0xF];
    Vector4 lastPoint;
    Vector4 unused20;
    u32 edgeColour;
    u32 lowColour;
    ScreenModel* marks[MarkCount];
    s32 next;
    s32 idleFrames;
    f32 length;
    u8 unused1D4[0xC];
};
CHECK_OFFSET(SkidMarks, marks, 0x38);
CHECK_OFFSET(SkidMarks, length, 0x1D0);
CHECK_SIZE(SkidMarks, 0x1E0);

extern "C"
{
    SkidMarks* ConstructSkidMarks(SkidMarks* marks) RETAIL(FUN_00161ac0);
    void DestroySkidMarks(SkidMarks* marks, u32 destroyFlags) RETAIL(FUN_00161b08);
    void FreeSkidMark(ScreenModel* mark) RETAIL(FUN_00161b78);
    void ClearSkidMarks(SkidMarks* marks) RETAIL(FUN_00161bd8);
    void IdleSkidMarks(SkidMarks* marks) RETAIL(FUN_00161bb0);
    void LaySkidMark(f32 offset, f32 depth, SkidMarks* marks, const Vector4* point, const Vector4* side, CollisionCache* cache)
        RETAIL_N32(FUN_0015bd20);
    void DrawSkidMarks(SkidMarks* marks) RETAIL(FUN_0015c478);
    void DropOntoTriangle(const Vector4* point, const CollisionHit* triangle, Vector4* out) RETAIL(FUN_0015c550);
    u32 ClipToTriangle(const CollisionHit* triangle, const Vector4* from, const Vector4* to, Vector4* clippedFrom,
                       Vector4* clippedTo) RETAIL(FUN_0015c5d0);
}

union VehicleBits
{
    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 drives : 1;
        u32 held : 1;
        u32 unused3 : 29;
    };
};
CHECK_SIZE(VehicleBits, 4);

class Vehicle
{
public:
    enum Kind : u32
    {
        KindRollerbrawl = 1,
        KindUnused2 = 2,
        KindHumiliskate = 3,
        KindUnused4 = 4,
        KindHoverboard = 5,
        KindWrestle = 6,
        KindWallCling = 7,
        KindPassenger = 8,
    };

    enum Slots : u32
    {
        SlotStart = 1,
        SlotPlace = 2,
        SlotDestroy = 3,
        SlotPush = 4,
        SlotKnock = 5,
        SlotCanChangeChunk = 6,
        SlotFrame = 7,
        SlotKind = 8,
        SlotVelocity = 9,
        SlotKeepsGun = 10,
        SlotCollisionBox = 11,
        SlotSetVelocity = 12,
        SlotDraw = 13,
        SlotHeadFollowsCamera = 14,
        SlotHasBody = 15,
        SlotSplashSphere = 16,
        SlotForgetOther = 17,
    };

    VehicleBits bits;
    CharacterAgent* agent;
    Agent* other;
    u8 unused0C[4];
    Matrix4x4 exitMatrix;
    Matrix4x4 agentMatrix;
    Matrix4x4 otherMatrix;
    f32 height;
    const GccVTableEntry* vtable;
    u8 unusedD8[8];

    u32 Place()
    {
        return CallVirtual<u32>(this, vtable, SlotPlace);
    }

    u32 Kind()
    {
        return CallVirtual<u32>(this, vtable, SlotKind);
    }

    void CollisionBox(Vector4* min, Vector4* max)
    {
        CallVirtual<void>(this, vtable, SlotCollisionBox, min, max);
    }

    void StartVirtual()
    {
        CallVirtual<void>(this, vtable, SlotStart);
    }

    void DestroyVirtual(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, SlotDestroy, destroyFlags);
    }

    void PushVirtual(const Vector4* velocity, InstanceContext* instance)
    {
        CallVirtual<void>(this, vtable, SlotPush, velocity, instance);
    }

    void KnockVirtual(const Vector4* push, u32 unused, InstanceContext* source)
    {
        CallVirtual<void>(this, vtable, SlotKnock, push, unused, source);
    }

    u32 CanChangeChunkVirtual(ChunkData* from, ChunkLinkData* link)
    {
        return CallVirtual<u32>(this, vtable, SlotCanChangeChunk, from, link);
    }

    void FrameVirtual(f32 seconds)
    {
        CallVirtual<void>(this, vtable, SlotFrame, seconds);
    }

    u32 VelocityVirtual(Vector4* velocity)
    {
        return CallVirtual<u32>(this, vtable, SlotVelocity, velocity);
    }

    u32 KeepsGunVirtual()
    {
        return CallVirtual<u32>(this, vtable, SlotKeepsGun);
    }

    void SetVelocityVirtual(const Vector4* velocity)
    {
        CallVirtual<void>(this, vtable, SlotSetVelocity, velocity);
    }

    void DrawVirtual()
    {
        CallVirtual<void>(this, vtable, SlotDraw);
    }

    u32 HeadFollowsCameraVirtual()
    {
        return CallVirtual<u32>(this, vtable, SlotHeadFollowsCamera);
    }

    u32 HasBodyVirtual()
    {
        return CallVirtual<u32>(this, vtable, SlotHasBody);
    }

    void SplashSphereVirtual(Vector4* centre, f32* radius)
    {
        CallVirtual<void>(this, vtable, SlotSplashSphere, centre, radius);
    }

    void ForgetOtherVirtual()
    {
        CallVirtual<void>(this, vtable, SlotForgetOther);
    }

    void Start() RETAIL(FUN_0014ef00);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0015ff08);
    void Push(const Vector4* velocity, InstanceContext* instance) RETAIL(FUN_001600d8);
    void Knock(const Vector4* push, u32 unused, InstanceContext* source) RETAIL(FUN_0015dee0);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0015ff78);
    void Frame(f32 seconds) RETAIL_N32(FUN_0015ffe8);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_00160198);
    u32 KeepsGun() RETAIL(FUN_0015dee8);
    void SetVelocity(const Vector4* velocity) RETAIL(FUN_0015def0);
    void Draw() RETAIL(FUN_0015def8);
    u32 HeadFollowsCamera() RETAIL(FUN_0015df00);
    u32 HasBody() RETAIL(FUN_0015df08);
    void SplashSphere(Vector4* centre, f32* radius) RETAIL(FUN_001601e8);
    void ForgetOther() RETAIL(FUN_00160210);

    void RemoveBody() RETAIL(FUN_0015fec8);
    void SetBodyPosition(const Vector4* position) RETAIL(FUN_00160090);
};
CHECK_OFFSET(Vehicle, other, 0x8);
CHECK_OFFSET(Vehicle, exitMatrix, 0x10);
CHECK_OFFSET(Vehicle, agentMatrix, 0x50);
CHECK_OFFSET(Vehicle, otherMatrix, 0x90);
CHECK_OFFSET(Vehicle, height, 0xD0);
CHECK_OFFSET(Vehicle, vtable, 0xD4);
CHECK_SIZE(Vehicle, 0xE0);

inline void PlaceRiders(Vehicle* vehicle)
{
    if (vehicle->Place() == 0)
    {
        return;
    }

    Vector4 rotation;
    GetRotationVec(&rotation, &vehicle->agentMatrix);
    InstanceContext* instance = vehicle->agent->instance;
    if (SetPlaceMatrix(instance->place, &vehicle->agentMatrix) != 0)
    {
        QueueObject(instance);
    }

    if (vehicle->other != nullptr)
    {
        InstanceContext* otherInstance = vehicle->other->instance;
        if (SetPlaceMatrix(otherInstance->place, &vehicle->otherMatrix) != 0)
        {
            QueueObject(otherInstance);
        }
    }
}

class RollerbrawlVehicle : public Vehicle
{
public:
    enum State : s32
    {
        StateRolling = 0,
        StateStopped = 1,
        StateSquashed = 2,
    };

    s32 state;
    CharacterAgent* partner;
    f32 radius;
    f32 snowScale;
    f32 snow;
    u8 onSticky;
    u8 unusedF5[0xB];
    Vector4 heading;
    u32 unused110;
    u8 unused114[0xC];
    Vector4 lastVelocity;
    Vector4 wobbleAxis;
    f32 wobble;
    u8 unused144[0xC];
    Matrix4x4 squash;
    Vector4 squashOffset;
    f32 wobblePhase;
    f32 stateTime;
    f32 meltTime;
    u8 unused1AC[4];
    Vector4 stopPosition;
    Vector4 stopRotation;
    Vector4 uprightRotation;
    SkidMarks leftMarks;
    SkidMarks rightMarks;

    static RollerbrawlVehicle* Construct(RollerbrawlVehicle* vehicle, CharacterAgent* agent, CharacterAgent* partner)
        RETAIL(FUN_00152a60);
    void Start() RETAIL(FUN_00152ad8);
    u32 Place() RETAIL(FUN_00152f68);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00160e00);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_00160ef0);
    void Frame(f32 seconds) RETAIL_N32(FUN_00152d58);
    u32 Kind() RETAIL(FUN_0015e020);
    void CollisionBox(Vector4* min, Vector4* max) RETAIL(FUN_0015e028);
    void SetVelocity(const Vector4* velocity) RETAIL(FUN_00160eb0);
    void Draw() RETAIL(FUN_001610a0);
    u32 HeadFollowsCamera() RETAIL(FUN_0015e060);
    void SplashSphere(Vector4* centre, f32* radius) RETAIL(FUN_001610d0);

    void RollFrame(f32 seconds) RETAIL_N32(FUN_001516c8);
    void StoppedFrame(f32 seconds) RETAIL_N32(FUN_00151990);
    void SquashedFrame(f32 seconds) RETAIL_N32(FUN_00151c98);
    void Stop() RETAIL(FUN_00151f70);
    void Roll() RETAIL(FUN_00160b80);
    u32 OnGround() RETAIL(FUN_00152298);
    void StickPush(u32 touching) RETAIL(FUN_00150d18);
    void Drag() RETAIL(FUN_001511e0);
    void SpinDrag() RETAIL(FUN_001512f8);
    void Wobble(f32 seconds) RETAIL_N32(FUN_001513e0);
    void LaySkidMarks(u32 touching) RETAIL(FUN_001523d8);
    void HitInstances() RETAIL(FUN_00152660);
    void GrowSnow(f32 amount) RETAIL_N32(FUN_00160be8);
    void WearSnow(f32 amount) RETAIL_N32(FUN_00160ce8);
    void PlaceSnowShell(f32 seconds) RETAIL_N32(FUN_00150a40);
    void ApplyStickySurface(const CollisionHit* triangle) RETAIL(ApplyStickySurface);
    void TouchedInstance(InstanceContext* other, u32 hull) RETAIL(FUN_00161098);
    static void ContactCallback(const CollisionHit* triangle, void* vehicle) RETAIL(func_00160F38);
    static void TouchCallback(InstanceContext* other, u32 hull, void* vehicle) RETAIL(func_00161068);
};
CHECK_OFFSET(RollerbrawlVehicle, state, 0xE0);
CHECK_OFFSET(RollerbrawlVehicle, heading, 0x100);
CHECK_OFFSET(RollerbrawlVehicle, squash, 0x150);
CHECK_OFFSET(RollerbrawlVehicle, stopPosition, 0x1B0);
CHECK_OFFSET(RollerbrawlVehicle, leftMarks, 0x1E0);
CHECK_OFFSET(RollerbrawlVehicle, rightMarks, 0x3C0);
CHECK_SIZE(RollerbrawlVehicle, 0x5A0);

class HumiliskateVehicle : public Vehicle
{
public:
    enum Trick : s32
    {
        TrickRiding = 0,
        TrickSpin = 1,
        TrickFlip = 2,
        TrickLanding = 3,
        TrickLanded = 4,
        TrickGrinding = 5,
        TrickOffRail = 6,
    };

    f32 radiusX;
    f32 radiusY;
    f32 radiusZ;
    f32 reach;
    f32 gravity;
    f32 riderHeight;
    u8 unusedF8[8];
    Matrix4x4 board;
    u32 unused140;
    u8 unused144[0xC];
    Vector4 velocity;
    Vector4 lastVelocity;
    Vector4 groundNormal;
    Vector4 up;
    u8 onGround;
    u8 wasOnGround;
    u8 unused192[2];
    s32 trick;
    f32 trickTime;
    u8 crouched;
    u8 leanLeft;
    u8 leanRight;
    u8 backwards;
    f32 suspension;
    f32 suspensionSpeed;
    u8 unused1A8[8];
    CollisionCache cache;
    CollisionSurface* surface;
    f32 airTime;
    f32 spin;
    f32 flip;
    f32 spinTarget;
    f32 flipTarget;
    u8 jumped;
    u8 unused219[3];
    u32 unused21C;
    u32 unused220;
    f32 unused224;
    u8 grinding;
    u8 unused229[7];
    Vector4 railStart;
    Vector4 railEnd;
    u32 unused250;
    u32 unused254;
    f32 railCooldown;
    u32 unused25C;
    u8 touched;
    u8 unused261[3];
    f32 crouchedSpeed;
    f32 topSpeed;
    f32 jumpCooldown;
    f32 jumpReleased;
    u8 jumpedOffRail;
    u8 unused275[0xB];
    SkidMarks leftMarks;
    SkidMarks rightMarks;
    u32 unused640;
    u8 unused644[0xC];

    static HumiliskateVehicle* Construct(HumiliskateVehicle* vehicle, CharacterAgent* agent, CharacterAgent* other)
        RETAIL(FUN_00158ad8);
    void Start() RETAIL(FUN_00158b88);
    u32 Place() RETAIL(FUN_00159a28);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00161648);
    void Push(const Vector4* velocity, InstanceContext* instance) RETAIL(FUN_00161518);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_001616f8);
    void Frame(f32 seconds) RETAIL_N32(FUN_00159730);
    u32 Kind() RETAIL(FUN_0015dfb0);
    u32 Velocity(Vector4* velocity) RETAIL(FUN_0015dff0);
    void CollisionBox(Vector4* min, Vector4* max) RETAIL(FUN_0015dfb8);
    void SetVelocity(const Vector4* velocity) RETAIL(FUN_0015e000);
    void Draw() RETAIL(FUN_001617e8);
    u32 HasBody() RETAIL(FUN_0015e018);

    void Jump(f32 seconds) RETAIL_N32(FUN_00155490);
    u32 JumpTells() RETAIL(FUN_00161508);
    void Steer(f32 seconds) RETAIL_N32(FUN_00155600);
    void Collide(f32 seconds) RETAIL_N32(FUN_00155978);
    s32 FindRails(CollisionHit** triangles, s32 count, u8* used, u32 usedSize, Vector4* starts, Vector4* ends) RETAIL(FUN_00158160);
    s32 CachedTriangles(CollisionHit** triangles) RETAIL(FUN_001615d8);
    void GroundResponse(f32 friction, f32 seconds, const Vector4* normal) RETAIL_N32(FUN_00157210);
    void AlignUp(const Vector4* up) RETAIL(FUN_00156d20);
    void LimitSpeed(f32 seconds) RETAIL_N32(FUN_00156fd8);
    void CollideInstances(f32 seconds) RETAIL_N32(FUN_00157f30);
    void CollideHulls(f32 seconds, InstanceContext* instance) RETAIL_N32(FUN_00157c98);
    u32 TouchesHull(const Matrix4x4* place, const Vector4* radii, const Matrix4x4* hullMatrix, const CollisionHull* hull,
                    Vector4* push, Vector4* point, Vector4* normal) RETAIL(FUN_001578c0);
    void TouchedHull(f32 seconds, const Vector4* point, const Vector4* push, const Vector4* normal, InstanceContext* instance,
                     u32 hull, u32 solid) RETAIL_N32(FUN_00157a88);
    void Suspension(f32 seconds) RETAIL_N32(FUN_00158db8);
    void FallTime(f32* time, f32* height) RETAIL(FUN_001591e8);
    void Tricks(f32 seconds) RETAIL_N32(FUN_001593c0);
    void SendEvents(f32 seconds) RETAIL_N32(FUN_00158ef8);
    void LaySkidMarks() RETAIL(FUN_001587c0);
};
CHECK_OFFSET(HumiliskateVehicle, board, 0x100);
CHECK_OFFSET(HumiliskateVehicle, velocity, 0x150);
CHECK_OFFSET(HumiliskateVehicle, onGround, 0x190);
CHECK_OFFSET(HumiliskateVehicle, crouched, 0x19C);
CHECK_OFFSET(HumiliskateVehicle, cache, 0x1B0);
CHECK_OFFSET(HumiliskateVehicle, surface, 0x200);
CHECK_OFFSET(HumiliskateVehicle, grinding, 0x228);
CHECK_OFFSET(HumiliskateVehicle, railStart, 0x230);
CHECK_OFFSET(HumiliskateVehicle, crouchedSpeed, 0x264);
CHECK_OFFSET(HumiliskateVehicle, jumpedOffRail, 0x274);
CHECK_OFFSET(HumiliskateVehicle, leftMarks, 0x280);
CHECK_OFFSET(HumiliskateVehicle, unused640, 0x640);
CHECK_SIZE(HumiliskateVehicle, 0x650);

class HoverboardVehicle : public Vehicle
{
public:
    f32 knocked;
    Reference* towed;
    u8 towReady;
    u8 armed;
    u8 unusedEA[2];
    f32 hoverHeight;
    f32 cameraRate;
    u8 keepsHeading;
    u8 tows;
    u8 canRise;
    u8 unusedF7;
    f32 radiusX;
    f32 radiusY;
    f32 radiusZ;
    u8 unused104[0xC];

    static HoverboardVehicle* Construct(HoverboardVehicle* vehicle, CharacterAgent* agent, Agent* board, u32 armed)
        RETAIL(FUN_0015b2b0);
    void Start() RETAIL(FUN_0015b330);
    u32 Place() RETAIL(FUN_0015b7a0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001619c0);
    void Knock(const Vector4* push, u32 unused, InstanceContext* source) RETAIL(FUN_0015ac20);
    void Frame(f32 seconds) RETAIL_N32(FUN_0015b4c8);
    u32 Kind() RETAIL(FUN_00161970);
    u32 KeepsGun() RETAIL(FUN_00161968);
    void CollisionBox(Vector4* min, Vector4* max) RETAIL(FUN_00161978);

    void SetArmedHandling() RETAIL(FUN_00161a48);
    void SetUnarmedHandling() RETAIL(FUN_00161a88);
    void Drive() RETAIL(FUN_00159d28);
    void Hover(f32* heightError) RETAIL(FUN_0015a2a8);
    void Tilt(f32 heightError, const Vector4* drive, const Matrix4x4* bodyMatrix) RETAIL_N32(FUN_0015a688);
    void Turn(const Vector4* drive, const Matrix4x4* bodyMatrix) RETAIL(FUN_0015a9f0);
    void Drag() RETAIL(FUN_0015a030);
    void SpinDrag() RETAIL(FUN_0015a178);
    void Tow() RETAIL(FUN_0015adf8);
};
CHECK_OFFSET(HoverboardVehicle, knocked, 0xE0);
CHECK_OFFSET(HoverboardVehicle, armed, 0xE9);
CHECK_OFFSET(HoverboardVehicle, keepsHeading, 0xF4);
CHECK_OFFSET(HoverboardVehicle, radiusX, 0xF8);
CHECK_SIZE(HoverboardVehicle, 0x110);

class WrestleVehicle : public Vehicle
{
public:
    enum State : s32
    {
        StateRolling = 0,
        StateCharacterOnTop = 1,
        StateCreatureOnTop = 2,
        StateCharacterPins = 3,
        StateCreaturePins = 4,
    };

    enum Tactic : s32
    {
        TacticNone = 0,
        TacticHeadHome = 1,
        TacticHeadHomeByVelocity = 2,
        TacticStruggle = 3,
        TacticPress = 4,
    };

    static constexpr s32 Rounds = 6;
    static constexpr s32 LastRound = Rounds - 1;

    s32 state;
    s32 tactic;
    f32 radius;
    u8 unusedEC[4];
    f32 stateTime;
    f32 tacticTime;
    u8 unusedF8[8];
    Vector4 heading;
    u32 unused110;
    u8 unused114[0xC];
    Vector4 lastVelocity;
    Vector4 wobbleAxis;
    f32 wobble;
    u8 unused144[0xC];
    Vector4 home;
    Vector4 characterSide;
    Vector4 creatureSide;
    Matrix4x4 squash;
    Vector4 squashOffset;
    f32 wobblePhase;
    u8 unused1D4[0xC];
    Vector4 pinPosition;
    Vector4 pinFrom;
    Vector4 pinTo;
    Vector4 characterPush;
    Vector4 creaturePush;
    f32 struggleX;
    f32 struggleZ;
    u8 resting;
    u8 unused239[3];
    s32 round;
    f32 restTime;
    u8 unused244[0xC];

    static WrestleVehicle* Construct(WrestleVehicle* vehicle, CharacterAgent* agent, Agent* creature) RETAIL(FUN_001549c8);
    void Start() RETAIL(FUN_00154a28);
    u32 Place() RETAIL(FUN_00155220);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001612d8);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_00161420);
    void Frame(f32 seconds) RETAIL_N32(FUN_00154f60);
    u32 Kind() RETAIL(FUN_00161130);
    void CollisionBox(Vector4* min, Vector4* max) RETAIL(func_00161138);
    void SetVelocity(const Vector4* velocity) RETAIL(FUN_00161368);
    u32 HeadFollowsCamera() RETAIL(FUN_00161170);
    u32 HasBody() RETAIL(FUN_00161178);

    void RollFrame(f32 seconds) RETAIL_N32(FUN_00153ac8);
    void PinnedFrame() RETAIL(FUN_00153c00);
    void StepState() RETAIL(FUN_00153cd0);
    void StartPin(const Vector4* up) RETAIL(FUN_00154d50);
    void StepTactic() RETAIL(FUN_00154800);
    void HeadHome() RETAIL(FUN_00153ed0);
    void Struggle() RETAIL(FUN_00154148);
    void PressDown() RETAIL(FUN_00154458);
    void StickPush(u32 touching) RETAIL(FUN_001531d8);
    void CreaturePush(const Vector4* push) RETAIL(FUN_00153468);
    void Drag() RETAIL(FUN_00153570);
    void SpinDrag() RETAIL(FUN_00153688);
    void Wobble(f32 seconds) RETAIL_N32(FUN_00153770);
    void TouchedSurface(const CollisionHit* triangle) RETAIL(FUN_00161490);
    void TouchedInstance(InstanceContext* other, u32 hull) RETAIL(FUN_001614f8);
    static void ContactCallback(const CollisionHit* triangle, void* vehicle) RETAIL(func_00161468);
    static void TouchCallback(InstanceContext* other, u32 hull, void* vehicle) RETAIL(func_001614C8);
};
CHECK_OFFSET(WrestleVehicle, state, 0xE0);
CHECK_OFFSET(WrestleVehicle, stateTime, 0xF0);
CHECK_OFFSET(WrestleVehicle, home, 0x150);
CHECK_OFFSET(WrestleVehicle, squash, 0x180);
CHECK_OFFSET(WrestleVehicle, pinPosition, 0x1E0);
CHECK_OFFSET(WrestleVehicle, characterPush, 0x210);
CHECK_OFFSET(WrestleVehicle, round, 0x23C);
CHECK_SIZE(WrestleVehicle, 0x250);

class WallClingVehicle : public Vehicle
{
public:
    Matrix4x4 matrix;
    Vector4 velocity;
    CollisionHull hull;
    Vector4 wallNormal;

    static WallClingVehicle* Construct(WallClingVehicle* vehicle, CharacterAgent* agent) RETAIL(FUN_001606f8);
    void Start() RETAIL(FUN_001607f0);
    u32 Place() RETAIL(func_001609E0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00160768);
    void Push(const Vector4* velocity, InstanceContext* instance) RETAIL(FUN_00160af8);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_00160a58);
    void Frame(f32 seconds) RETAIL_N32(FUN_001608d8);
    u32 Kind() RETAIL(FUN_00160690);
    u32 Velocity(Vector4* velocity) RETAIL(func_001606D0);
    void CollisionBox(Vector4* min, Vector4* max) RETAIL(func_00160698);
    void SetVelocity(const Vector4* velocity) RETAIL(FUN_001606e0);
    void Draw() RETAIL(FUN_00160b78);
    u32 HasBody() RETAIL(FUN_001606e8);

    void Move(f32 seconds) RETAIL_N32(FUN_001502c8);
    u32 Collide(f32 seconds) RETAIL_N32(FUN_001504b0);
    void FaceWall() RETAIL(FUN_00150880);
};
CHECK_OFFSET(WallClingVehicle, matrix, 0xE0);
CHECK_OFFSET(WallClingVehicle, velocity, 0x120);
CHECK_OFFSET(WallClingVehicle, hull, 0x130);
CHECK_OFFSET(WallClingVehicle, wallNormal, 0x150);
CHECK_SIZE(WallClingVehicle, 0x160);

class PassengerVehicle : public Vehicle
{
public:
    u32 kind;
    u8 unusedE4[0xC];

    static PassengerVehicle* Construct(PassengerVehicle* vehicle, u32 kind, CharacterAgent* agent, CharacterAgent* driver)
        RETAIL(FUN_00161870);
    u32 Place() RETAIL(FUN_00161868);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001618b0);
    void Push(const Vector4* velocity, InstanceContext* instance) RETAIL(FUN_00161818);
    u32 Kind() RETAIL(FUN_00161820);
    void CollisionBox(Vector4* min, Vector4* max) RETAIL(func_00161828);
    u32 HasBody() RETAIL(FUN_00161860);
    void SplashSphere(Vector4* centre, f32* radius) RETAIL(FUN_00161920);
};
CHECK_OFFSET(PassengerVehicle, kind, 0xE0);
CHECK_SIZE(PassengerVehicle, 0xF0);

extern "C"
{
    extern const GccVTableEntry g_VehicleVTable[] RETAIL(VehicleBase_Methods);
    extern const GccVTableEntry g_RollerbrawlVehicleVTable[] RETAIL(RollerbrawlVehicle_Methods);
    extern const GccVTableEntry g_HumiliskateVehicleVTable[] RETAIL(HumiliskateVehicle_Methods);
    extern const GccVTableEntry g_HoverboardVehicleVTable[] RETAIL(HoverboardVehicle_Methods);
    extern const GccVTableEntry g_WrestleVehicleVTable[] RETAIL(D_002F3420);
    extern const GccVTableEntry g_WallClingVehicleVTable[] RETAIL(D_002F34B8);
    extern const GccVTableEntry g_PassengerVehicleVTable[] RETAIL(D_002F3388);
    extern const f32 g_WrestleStruggleTimes[WrestleVehicle::Rounds] RETAIL(D_002F3908);
    extern const f32 g_WrestleRestTimes[WrestleVehicle::Rounds] RETAIL(D_002F3920);
}

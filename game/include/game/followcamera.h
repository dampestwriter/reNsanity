#pragma once

#include "abi.h"
#include "common.h"
#include "game/bindings.h"
#include "game/camerablender.h"
#include "game/camerarig.h"
#include "game/cameras.h"

class CharacterAgent;
class Vehicle;
struct ChunkEntry;
struct CollisionCache;
struct GamePad;
struct ObjectPlace;
struct Reference;
class KeyedCamera;

enum FollowProbe : u32
{
    ProbeAbove = 0,
    ProbeBelow = 1,
    ProbeLeft = 2,
    ProbeRight = 3,
    ProbeCount = 4,
};

union ProbeHits
{
    u32 value;
    struct
    {
        u32 above : 1;
        u32 below : 1;
        u32 left : 1;
        u32 right : 1;
        u32 unused4 : 1;
        u32 pair : 1;
        u32 pullIn : 1;
        u32 unused7 : 25;
    };
};
CHECK_SIZE(ProbeHits, 4);

enum FollowBlendCurve : u32
{
    FollowCurveEven = 0,
    FollowCurveCubic = 2,
};

union FollowPositionerBits
{
    u64 value;
    struct
    {
        u64 atTriggerPlace : 1;
        u64 distanceFollowsPitch : 1;
        u64 probesFromTarget : 1;
        u64 stickTurning : 1;
        u64 unused4 : 1;
        u64 alwaysTakesValues : 1;
        u64 characterMoving : 1;
        u64 ignoresValues : 1;
        u64 tilts : 1;
        u64 unused9 : 1;
        u64 yawSpeedSet : 1;
        u64 ownCamera : 1;
        u64 holdsStill : 1;
        u64 keepsHeight : 1;
        u64 onlyLooksAtTarget : 1;
        u64 restarted : 1;
        u64 noFacingTilt : 1;
        u64 atTriggerRate : 1;
        u64 unused18 : 1;
        u64 stickTurned : 1;
        u64 skipsViewCheck : 1;
        u64 addsExtraYaw : 1;
        u64 unused22 : 10;
        u64 probesOff : 1;
        u64 pushedOffCollision : 1;
        u64 pushedOutOfHull : 1;
        u64 blockedAWhile : 1;
        u64 blocked : 1;
        u64 blockedLong : 1;
        u64 unpushed : 1;
        u64 leftHit : 1;
        u64 rightHit : 1;
        u64 aboveHit : 1;
        u64 belowHit : 1;
        u64 nextProbe : 2;
        u64 pushedBack : 1;
        u64 steers : 1;
        u64 triggerSteers : 1;
        u64 targetStill : 1;
        u64 unused49 : 15;
    };
};
CHECK_SIZE(FollowPositionerBits, 8);

union FollowPositionerState
{
    u32 value;
    struct
    {
        u32 blending : 1;
        u32 blendStarted : 1;
        u32 curve : 3;
        u32 unused5 : 1;
        u32 cut : 1;
        u32 placed : 1;
        u32 blendAsked : 1;
        u32 timed : 1;
        u32 timeEnded : 1;
        u32 alongLine : 1;
        u32 unused12 : 20;
    };
};
CHECK_SIZE(FollowPositionerState, 4);

class FollowCameraPositioner : public CameraPositioner
{
public:
    static constexpr u32 TiltSlot = 7;

    FollowPositionerBits bits;
    FollowPositionerState state;
    InstanceContext* instance;
    CameraTarget* target;
    AngleBlender pitch;
    AngleBlender fieldOfView;
    AngleBlender yaw;
    DistanceBlender distance;
    u8 unused194[0xC];
    Vector4 triggerPlace;
    Vector4 blendFrom;
    u32 blendStart;
    s32 blendTicks;
    f32 unused1C8;
    s32 pitchPushRate;
    s32 yawPushRate;
    u8 unused1D4;
    u8 unused1D5[3];
    f32 lowTargetSides[ProbeCount];
    f32 lowCameraSides[ProbeCount];
    f32 highTargetSides[ProbeCount];
    f32 highCameraSides[ProbeCount];
    u8 unused218[8];
    Vector4 lowTargetOffset;
    Vector4 highTargetOffset;
    Vector4 lowCameraOffset;
    Vector4 highCameraOffset;
    Vector4 probeTargetEnds[ProbeCount];
    Vector4 probeCameraEnds[ProbeCount];
    s32 tiltPitch;
    s32 tiltYaw;
    s32 lastYaw;
    CameraNode* trigger;
    MainCamera camera;
    CollisionCache* cache;
    u8 unused384;
    u8 unused385[3];
    f32 stepSeconds;
    f32 triggerRate;
    f32 ownRate;
    f32 turnShare;
    f32 unused398;
    u32 blockedSince;
    u8 unused3A0[0x10];
    f32 facing;
    f32 sideways;
    f32 backOff;
    f32 hullRadius;
    f32 collisionRadius;
    f32 probeFloor;
    s32 roll;
    u8 keyed;
    u8 unused3CD[3];
    s32 yawExtra;
    u8 unused3D4[0xC];
    Vector4 lastPosition;
    ReferencedObject* ignored;
    u8 unused3F4[0xC];

    static FollowCameraPositioner* Construct(FollowCameraPositioner* positioner, f32 distance, const s32* pitch)
        RETAIL_N32(FUN_00273738);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027c480);
    void Reset(InstanceContext* instance, CameraTarget* target) RETAIL(FUN_0027c4f0);
    void Restart() RETAIL(FUN_00273a70);
    void SetDistanceAndPitch(f32 distance, const s32* pitch) RETAIL_N32(FUN_0027c560);
    void Step(TimeClock* clock, CameraTarget* target) RETAIL(FUN_00274048);
    void Take(f32 value, CameraNode* trigger, CameraTarget* target) RETAIL_N32(FUN_00274b20);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_00274820);
    u32 KeepsRigRotation() RETAIL(FUN_0027c408);
    void Tilt(Vector4* position, Vector4* rotation) RETAIL(FUN_00275978);

    void TiltVirtual(Vector4* position, Vector4* rotation)
    {
        CallVirtual<void>(this, vtable, TiltSlot, position, rotation);
    }

    void TakeCamera(f32 value, MainCamera* camera, CameraTarget* target) RETAIL_N32(FUN_00274e08);
    void BlendBack(CameraNode* last, u32 time) RETAIL(FUN_00275cf0);
    void ClearTriggerValues() RETAIL(FUN_002749c8);
    void PlaceBehind() RETAIL(FUN_00273e98);
    void SetTilts(u32 tilts) RETAIL(FUN_0027c5b8);
    void ResetTurnShare() RETAIL(FUN_0027c800);
    void ResetOwnRate() RETAIL(FUN_0027c810);

    static s32* TargetYaw(s32* yaw, FollowCameraPositioner* positioner) RETAIL(FUN_00271a10);
    void PlaceFor(const Vector4* target, Vector4* out, u32 commit) RETAIL(FUN_00271b28);
    void MoveToward(const Vector4* target, const Vector4* place, u32 jumped) RETAIL(FUN_00271d00);
    u32 Probe(const Vector4* target, const Vector4* place, u32 keep) RETAIL(FUN_00272350);
    u32 ProbeRates(const Vector4* target, s32* pitchRate, s32* yawRate, f32* distanceRate, u32 keep) RETAIL(FUN_00272c48);
    u32 PushByProbes(TimeClock* clock, const Vector4* target) RETAIL(FUN_00272d98);
    u32 StepBlenders(TimeClock* clock) RETAIL(FUN_00273010);
    void MeasureFacing() RETAIL(FUN_002757b0);
    u32 PushOutOfHulls(const Vector4* place, const Vector4* from, Vector4* out) RETAIL(FUN_00275f80);
    u32 PushOffCollision(const Vector4* place, const Vector4* target, Vector4* out) RETAIL(FUN_00276358);
    u32 CastView(const Vector4* from, const Vector4* to, Vector4* hit, u32 instances, u32 lineOfSight) RETAIL(FUN_002767d8);
    u32 FindClearPlace(const Vector4* place, const Vector4* from, Vector4* out, u32 instances) RETAIL(FUN_00276910);
    u32 ViewBlocked(const Vector4* point, const Vector4* other) RETAIL(FUN_00276fd8);
    void FollowKeyed(KeyedCamera* camera) RETAIL(FUN_00277108);
    void CheckTargetStill() RETAIL(FUN_00277250);
    void EaseBackOff() RETAIL(FUN_0027c5d8);
    void EndBlend() RETAIL(FUN_0027c608);
    void ClearProbes() RETAIL(FUN_0027c658);
    void TimeBlocked(const Vector4* place, const Vector4* target, const Vector4* unused, TimeClock* clock) RETAIL(FUN_0027c6c8);
    void ClearBlocked() RETAIL(FUN_0027c7b8);
    u32 SegmentBlocked(const Vector4* from, const Vector4* to) RETAIL(FUN_0027c450);
};
CHECK_OFFSET(FollowCameraPositioner, bits, 0x40);
CHECK_OFFSET(FollowCameraPositioner, instance, 0x4C);
CHECK_OFFSET(FollowCameraPositioner, pitch, 0x54);
CHECK_OFFSET(FollowCameraPositioner, fieldOfView, 0xA4);
CHECK_OFFSET(FollowCameraPositioner, yaw, 0xF4);
CHECK_OFFSET(FollowCameraPositioner, distance, 0x144);
CHECK_OFFSET(FollowCameraPositioner, triggerPlace, 0x1A0);
CHECK_OFFSET(FollowCameraPositioner, blendTicks, 0x1C4);
CHECK_OFFSET(FollowCameraPositioner, unused1D4, 0x1D4);
CHECK_OFFSET(FollowCameraPositioner, lowTargetSides, 0x1D8);
CHECK_OFFSET(FollowCameraPositioner, lowTargetOffset, 0x220);
CHECK_OFFSET(FollowCameraPositioner, probeTargetEnds, 0x260);
CHECK_OFFSET(FollowCameraPositioner, tiltPitch, 0x2E0);
CHECK_OFFSET(FollowCameraPositioner, camera, 0x2F0);
CHECK_OFFSET(FollowCameraPositioner, cache, 0x380);
CHECK_OFFSET(FollowCameraPositioner, stepSeconds, 0x388);
CHECK_OFFSET(FollowCameraPositioner, blockedSince, 0x39C);
CHECK_OFFSET(FollowCameraPositioner, facing, 0x3B0);
CHECK_OFFSET(FollowCameraPositioner, roll, 0x3C8);
CHECK_OFFSET(FollowCameraPositioner, yawExtra, 0x3D0);
CHECK_OFFSET(FollowCameraPositioner, lastPosition, 0x3E0);
CHECK_OFFSET(FollowCameraPositioner, ignored, 0x3F0);
CHECK_SIZE(FollowCameraPositioner, 0x400);

union FollowTargetBits
{
    u32 value;
    struct
    {
        u32 atCameraPoint : 1;
        u32 blends : 1;
        u32 blending : 1;
        u32 givenBox : 1;
        u32 framesInstances : 1;
        u32 heightUneased : 1;
        u32 curve : 3;
        u32 pointFollows : 1;
        u32 unused10 : 1;
        u32 unused11 : 1;
        u32 boxBlending : 1;
        u32 cut : 1;
        u32 wasReset : 1;
        u32 stepped : 1;
        u32 settled : 1;
        u32 blendsWhenNear : 1;
        u32 boxUnturned : 1;
        u32 lastBoxUnturned : 1;
        u32 ownCamera : 1;
        u32 unused21 : 11;
    };
};
CHECK_SIZE(FollowTargetBits, 4);

class FollowCameraTarget : public CameraTarget
{
public:
    FollowTargetBits bits;
    Reference* followed;
    ObjectPlace* fixedPlace;
    CameraNode* trigger;
    f32 framingShare;
    f32 framingDistance;
    f32 groundHeight;
    f32 easedHeight;
    f32 boxShare;
    u8 unused94[0xC];
    Vector4 boxOffset;
    Vector4 easedPoint;
    Vector4 cameraPoint;
    u32 blendStart;
    s32 blendTicks;
    u8 unusedD8[8];
    Vector4 blendFrom;
    Vector4 boxMin;
    Vector4 boxMax;
    Vector4 givenMin;
    Vector4 givenMax;
    Vector4 startMin;
    Vector4 startMax;
    Vector4 currentMin;
    Vector4 currentMax;
    CameraNode* lastTrigger;
    u8 unused174[0xC];
    MainCamera camera;

    static FollowCameraTarget* Construct(FollowCameraTarget* target) RETAIL(FUN_00277700);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027c830);
    void Reset() RETAIL(FUN_00277828);
    void Step(TimeClock* clock) RETAIL(FUN_00277b10);
    f32 Value(CameraNode* node) RETAIL(FUN_002782e0);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0027c898);
    f32 TakeCamera(MainCamera* taken) RETAIL(FUN_002785c0);
    void ObjectPoint(ObjectPlace* place, Vector4* out) RETAIL(FUN_002774b8);
    void EaseHeight(f32 seconds, const Vector4* point, Vector4* out) RETAIL_N32(FUN_00277398);
    void ClearTriggerValues() RETAIL(FUN_0027c980);
    void SetBox(const Vector4* min, const Vector4* max) RETAIL(FUN_0027ca18);
    void ClearBox() RETAIL(FUN_0027ca00);
};
CHECK_OFFSET(FollowCameraTarget, bits, 0x70);
CHECK_OFFSET(FollowCameraTarget, followed, 0x74);
CHECK_OFFSET(FollowCameraTarget, groundHeight, 0x88);
CHECK_OFFSET(FollowCameraTarget, boxOffset, 0xA0);
CHECK_OFFSET(FollowCameraTarget, blendStart, 0xD0);
CHECK_OFFSET(FollowCameraTarget, blendFrom, 0xE0);
CHECK_OFFSET(FollowCameraTarget, currentMin, 0x150);
CHECK_OFFSET(FollowCameraTarget, lastTrigger, 0x170);
CHECK_OFFSET(FollowCameraTarget, camera, 0x180);
CHECK_SIZE(FollowCameraTarget, 0x210);

extern "C"
{
    extern const GccVTableEntry g_FollowCameraTargetVTable[] RETAIL(D_00304DF0);
    extern const GccVTableEntry g_FollowCameraPositionerVTable[] RETAIL(D_00304DA8);
    extern s32 g_FollowCameraPitch RETAIL(D_0030A9D8);
    extern s32 g_CameraTiltRate RETAIL(D_0030A9C0);
}

class PadCameraRig : public CameraRig
{
public:
    enum Slot : u32
    {
        ClearInputSlot = 8,
        ReadPadSlot = 9,
        FrameSlot = 10,
        LookStickSlot = 11,
    };

    ButtonBindings bindings;
    u32 unused4C;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0015df20);
    void LookStick(f32* x, f32* y) RETAIL(FUN_0015df70);

    void PrepareVirtual(void* controller, InstanceContext* camera, InstanceContext* character)
    {
        CallVirtual<void>(this, vtable, PrepareSlot, controller, camera, character);
    }

    void RestoreDefaultsVirtual(CharacterAgent* character)
    {
        CallVirtual<void>(this, vtable, RestoreDefaultsSlot, character);
    }

    void AssembleVirtual()
    {
        CallVirtual<void>(this, vtable, AssembleSlot);
    }

    void ClearInputVirtual()
    {
        CallVirtual<void>(this, vtable, ClearInputSlot);
    }

    void ReadPadVirtual(GamePad* pad)
    {
        CallVirtual<void>(this, vtable, ReadPadSlot, pad);
    }

    void FrameVirtual(TimeClock* clock, CharacterAgent* character)
    {
        CallVirtual<void>(this, vtable, FrameSlot, clock, character);
    }

    void LookStickVirtual(f32* x, f32* y)
    {
        CallVirtual<void>(this, vtable, LookStickSlot, x, y);
    }
};
CHECK_OFFSET(PadCameraRig, bindings, 0x40);
CHECK_SIZE(PadCameraRig, 0x50);

union FollowRigBits
{
    u32 value;
    struct
    {
        u32 yawHolds : 1;
        u32 pitchHolds : 1;
        u32 distanceHolds : 1;
        u32 tilts : 1;
        u32 vehicle : 3;
        u32 unused7 : 1;
        u32 stickTurning : 1;
        u32 stickTurned : 1;
        u32 moving : 1;
        u32 unused11 : 21;
    };
};
CHECK_SIZE(FollowRigBits, 4);

class FollowCameraRig : public PadCameraRig
{
public:
    enum Pressure : u32
    {
        PressureShoulders = 0,
        PressurePitch = 1,
        PressureDistance = 2,
    };

    enum Axis : u32
    {
        AxisLookX = 0,
        AxisLookY = 1,
        AxisZoom = 2,
        AxisMoveY = 3,
        AxisMoveX = 4,
    };

    FollowRigBits bits;
    f32 pressures[3];
    f32 axes[5];
    u8 unused74[0xC];
    CameraPointFollower ownTargetFollower;
    CameraPointFollower ownCameraFollower;
    FollowCameraTarget ownTarget;
    FollowCameraPositioner ownPositioner;
    s32 walkYawSpeed;
    u8 unused6F4[0xC];

    static FollowCameraRig* Construct(FollowCameraRig* rig) RETAIL(FUN_00141d08);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0015e090);
    void Prepare(void* controller, InstanceContext* camera, InstanceContext* character) RETAIL(FUN_00141ed8);
    void RestoreDefaults(CharacterAgent* character) RETAIL(FUN_00142260);
    void Assemble() RETAIL(FUN_0015e120);
    void ClearInput() RETAIL(FUN_0015e148);
    void ReadPad(GamePad* pad) RETAIL(FUN_0015e190);
    void Frame(TimeClock* clock, CharacterAgent* character) RETAIL(FUN_00142360);
    void LookStick(f32* x, f32* y) RETAIL(FUN_0015e268);

    void SetTilts(u32 tilts) RETAIL(FUN_001425d8);
    void FollowRide(CharacterAgent* character) RETAIL(FUN_00142820);
    void SetMechaView() RETAIL(FUN_00142a88);
    void RollerbrawlYaw(CharacterAgent* character, f32 speed) RETAIL_N32(FUN_00142af8);
    void SetRollerbrawlView() RETAIL(FUN_00142bb0);
    void SetHumiliskateView() RETAIL(FUN_00142c98);
    void StepWalkYaw(CharacterAgent* character) RETAIL(FUN_00142e38);
    void UpdateHolds() RETAIL(FUN_00143240);
    void SetTarget(InstanceContext* instance) RETAIL(FUN_00143368);
    void CheckMoving(CharacterAgent* character, u32 unused) RETAIL(FUN_0015e280);
    void RollerbrawlFrame(CharacterAgent* character, f32 speed) RETAIL_N32(FUN_0015e330);
    void SetHoverboardView() RETAIL(FUN_0015e428);
    void HoverboardFrame(CharacterAgent* character) RETAIL(FUN_0015e448);
    void HumiliskateFrame(Vehicle* vehicle) RETAIL(FUN_0015e450);
    void IgnoreLinked(CharacterAgent* character) RETAIL(FUN_0015e468);
    void Restart() RETAIL(FUN_0015e4a8);
};
CHECK_OFFSET(FollowCameraRig, bits, 0x50);
CHECK_OFFSET(FollowCameraRig, axes, 0x60);
CHECK_OFFSET(FollowCameraRig, ownTargetFollower, 0x80);
CHECK_OFFSET(FollowCameraRig, ownTarget, 0xE0);
CHECK_OFFSET(FollowCameraRig, ownPositioner, 0x2F0);
CHECK_OFFSET(FollowCameraRig, walkYawSpeed, 0x6F0);
CHECK_SIZE(FollowCameraRig, 0x700);

union FollowCameraBits
{
    u32 value;
    struct
    {
        u32 smoothed : 1;
        u32 steers : 1;
        u32 ignoresTriggers : 1;
        u32 switchBack : 1;
        u32 rigAway : 1;
        u32 stepsRig : 1;
        u32 characterDied : 1;
        u32 keepsTarget : 1;
        u32 unused8 : 24;
    };

    enum Mask : u32
    {
        Smoothed = 0x1,
        Steers = 0x2,
        IgnoresTriggers = 0x4,
        StepsRig = 0x20,
        KeptByRestart = Smoothed | Steers | IgnoresTriggers | StepsRig,
    };
};
CHECK_SIZE(FollowCameraBits, 4);

struct FollowCamera
{
    FollowCameraBits bits;
    CameraNode* current;
    CameraNode* pending;
    CameraNode* last;
    CameraNode* secondSlot;
    u32 priority;
    u8 unused18[8];
    FollowCameraRig rig;
    CameraRig* lensRig;
    u8 unused724[0xC];
};
CHECK_OFFSET(FollowCamera, rig, 0x20);
CHECK_OFFSET(FollowCamera, lensRig, 0x720);
CHECK_SIZE(FollowCamera, 0x730);

union FollowNodeBits
{
    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 unused1 : 31;
    };
};
CHECK_SIZE(FollowNodeBits, 4);

struct FollowNode : GameNode
{
    FollowNodeBits bits;
    ChunkEntry* chunk;
    Reference* cameraInstance;
    u8 unused24[0xC];
    FollowCamera camera;
    f32 unused760;
    u8 unused764[0xC];

    void Destroy(u32 destroyFlags) RETAIL(FUN_00172768);
    void SetOwner(InstanceContext* instance) RETAIL(FUN_0017b438);
    u32 CanChangeChunk(struct ChunkData* from, struct ChunkLinkData* link) RETAIL(FUN_0017b4b8);
    u32 Kind() RETAIL(GetNodeIndex_0017B218);
    void LeftChunk(u32 way) RETAIL(FUN_00172838);
    void Step(TimeClock* clock, u32 way) RETAIL(FUN_0017b520);
    u32 Update(TimeClock* clock) RETAIL(FUN_001728b8);
    u32 Type() RETAIL(FUN_0017b220);
    InstanceContext* MakeCamera(struct ChunkData* chunk) RETAIL(FUN_00172670);
    void StopFollowing() RETAIL(FUN_0017b588);
};
CHECK_OFFSET(FollowNode, cameraInstance, 0x20);
CHECK_OFFSET(FollowNode, camera, 0x30);
CHECK_OFFSET(FollowNode, unused760, 0x760);
CHECK_SIZE(FollowNode, 0x770);

extern "C"
{
    extern const GccVTableEntry g_PadCameraRigVTable[] RETAIL(D_002F3808);
    extern const GccVTableEntry g_FollowCameraRigVTable[] RETAIL(D_002F37A0);

    extern s32 g_RigPitchPushRate RETAIL(D_0030A548);
    extern s32 g_RigYawPushRate RETAIL(D_0030A550);
    extern s32 g_RigPitchInputSpeed RETAIL(D_0030A558);
    extern s32 g_RigYawInputSpeed RETAIL(D_0030A560);
    extern s32 g_RigPitchLowest RETAIL(D_0030A568);
    extern s32 g_RigPitchHighest RETAIL(D_0030A570);
    extern Vector4 g_RigTargetBoxLow RETAIL(D_0030BB30);
    extern Vector4 g_RigTargetBoxHigh RETAIL(D_0030BB40);
    extern s32 g_RigStartPitch RETAIL(D_0030A578);
    extern Vector4 g_UnreadRigBack RETAIL(D_0030BB50);
    extern s32 g_RigYawSpeed RETAIL(D_0030A580);
    extern s32 g_RigPitchSpeed RETAIL(D_0030A588);
    extern s32 g_RigTiltYawSpeed RETAIL(D_0030A590);
    extern s32 g_RigTiltPitchSpeed RETAIL(D_0030A598);
    extern s32 g_RollerbrawlYawSpeedLeast RETAIL(D_0030A5A0);
    extern s32 g_RollerbrawlYawSpeedMost RETAIL(D_0030A5A8);
    extern s32 g_RollerbrawlYawSpeedRange RETAIL(D_0030A5B0);
    extern s32 g_HumiliskateYawSpeed RETAIL(D_0030A5B8);
    extern s32 g_UnreadRigAngle75 RETAIL(D_0030A5C0);
    extern s32 g_MechaFieldOfView RETAIL(D_0030A5C8);
    extern s32 g_MechaPitch RETAIL(D_0030A5D0);
    extern Vector4 g_MechaTargetBox RETAIL(D_0030BB60);

    FollowCamera* ConstructFollowCamera(FollowCamera* follow) RETAIL(FUN_0015e510);
    void DestroyFollowCamera(FollowCamera* follow, u32 destroyFlags) RETAIL(FUN_0015e560);
    void RestartFollowCamera(FollowCamera* follow, void* controller, InstanceContext* camera, InstanceContext* character)
        RETAIL(FUN_0015e610);
    void RestoreFollowCameraDefaults(FollowCamera* follow, CharacterAgent* character) RETAIL(FUN_0015e738);
    void ShowFollowCamera(FollowCamera* follow, InstanceContext* camera, InstanceContext* character, u32 reset)
        RETAIL(FUN_0015e798);
    void PutFollowCameraOnLens(FollowCamera* follow, InstanceContext* camera) RETAIL(FUN_0015e840);
    void SetFollowCameraSmoothed(FollowCamera* follow, u32 smoothed) RETAIL(FUN_0015e890);
    void SetFollowCameraSteers(FollowCamera* follow, u32 steers) RETAIL(FUN_0015e8c0);
    void SetFollowCameraIgnoresTriggers(FollowCamera* follow, u32 ignores) RETAIL(FUN_0015e910);
    void TakeChosenCamera(FollowCamera* follow) RETAIL(FUN_0015e948);
    void OfferCamera(FollowCamera* follow, CameraNode* trigger, u32 priority, CharacterAgent* character) RETAIL(FUN_0015e960);
    void FollowCameraReadPad(FollowCamera* follow, GamePad* pad) RETAIL(FUN_0015e9e8);
    u32 FollowCameraTakes(FollowCamera* follow, CameraNode* trigger, CharacterAgent* character) RETAIL(FUN_001434a0);
    void StepFollowCamera(FollowCamera* follow, TimeClock* clock, CharacterAgent* character, InstanceContext* camera)
        RETAIL(FUN_00143618);
    FollowNode* ConstructFollowNode(FollowNode* node, ChunkEntry* chunk) RETAIL(FUN_0017b3e0);
    void RestoreCameraDefaults(FollowNode* node) RETAIL(FUN_0017b5f0);
}

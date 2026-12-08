#pragma once

#include "abi.h"
#include "common.h"
#include "game/layout.h"
#include "game/math.h"
#include "gcc2.h"

class CameraTarget;
class Stream;
struct TimeClock;

struct CameraSpline
{
    enum Slot : u32
    {
        DestroySlot = 1,
        ReadSlot = 2,
    };

    static constexpr s32 VectorsPerSample = 2;

    s32 count;
    Vector4* samples;
    f32 step;
    f32 inverseStep;
    const GccVTableEntry* vtable;
    f32* lengths;
    f32* steps;
    u8 unused1C[4];
    Vector4 searchPoint;
    Vector4 nearest;
    f32 nearestDistance;
    f32 nearestShare;
    s32 searchSegment;
    u32 unused4C;

    void DestroyVirtual(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, destroyFlags);
    }

    void Read(Stream* stream)
    {
        CallVirtual<void>(this, vtable, ReadSlot, stream);
    }
};
CHECK_OFFSET(CameraSpline, searchPoint, 0x20);
CHECK_OFFSET(CameraSpline, searchSegment, 0x48);
CHECK_SIZE(CameraSpline, 0x50);

union CameraSplineKey
{
    u32 value;
    struct
    {
        u32 towardTarget : 8;
        u32 offset : 16;
        u32 passedOver : 1;
        u32 unused25 : 7;
    };
};
CHECK_SIZE(CameraSplineKey, 4);

struct CurveSearch
{
    u8 unused00[0x10];
    Vector4 nearest;
    f32 distance;
    f32 share;
    s32 segment;
    u32 unused2C;
};
CHECK_SIZE(CurveSearch, 0x30);

union CameraSubtypeFlags
{
    u32 value;
    struct
    {
        u32 follow : 2;
        u32 unused2 : 30;
    };
};
CHECK_SIZE(CameraSubtypeFlags, 4);

class CameraSubtype
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        AtSlot = 2,
        AtParameterSlot = 3,
        TakeLastSlot = 4,
        TypeSlot = 5,
        ReadSlot = 6,
    };

    enum Follows : u32
    {
        FollowStraight = 0,
        FollowOwnWay = 1,
        FollowAtRate = 2,
    };

    enum Types : u32
    {
        TypeBoss = 0xA19,
        TypePoint = 0x1C02,
        TypeLine = 0x1C03,
        TypePath = 0x1C04,
        TypeMain = 0x1C05,
        TypeSpline = 0x1C06,
        TypeSplineArm = 0x1C09,
        TypePoint2 = 0x1C0B,
        TypeOrbit = 0x1C0C,
        TypeLine2 = 0x1C0D,
        TypeKeyed = 0x1C0E,
        TypeZone = 0x1C0F,
        TypeNone = 3,
    };

    CameraSubtypeFlags flags;
    f32 rate;
    f32 offset;
    const GccVTableEntry* vtable;

    static CameraSubtype* Construct(CameraSubtype* camera) RETAIL(FUN_0027cda8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027cdc8);
    void TakeLast() RETAIL(FUN_0027b9d0);
    void Read(Stream* stream) RETAIL(ReadBaseSubtypeCamera);

    f32 At(const Vector4* point, CameraTarget* target, Vector4* out)
    {
        return CallVirtual<f32>(this, vtable, AtSlot, point, target, out);
    }

    void AtParameter(f32 along, Vector4* out)
    {
        CallVirtual<void>(this, vtable, AtParameterSlot, along, out);
    }

    void DestroyVirtual(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, destroyFlags);
    }

    void TakeLastVirtual(const Vector4* position, const Vector4* point)
    {
        CallVirtual<void>(this, vtable, TakeLastSlot, position, point);
    }

    u32 TypeVirtual()
    {
        return CallVirtual<u32>(this, vtable, TypeSlot);
    }

    void ReadVirtual(Stream* stream)
    {
        CallVirtual<void>(this, vtable, ReadSlot, stream);
    }
};
CHECK_SIZE(CameraSubtype, 0x10);

class CameraPoint : public CameraSubtype
{
public:
    Vector4 point;

    static CameraPoint* Construct(CameraPoint* camera) RETAIL(FUN_0027d530);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027d550);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(CameraPointAt);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(CameraPointAtParameter);
    u32 Type() RETAIL(FUN_0027ba20);
    void Read(Stream* stream) RETAIL(ReadCameraPoint);
};
CHECK_SIZE(CameraPoint, 0x20);

class CameraLine : public CameraSubtype
{
public:
    Vector4 start;
    Vector4 end;

    static CameraLine* Construct(CameraLine* camera) RETAIL(FUN_0027d348);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027d368);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(CameraLineAt);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(CameraLineAtParameter);
    u32 Type() RETAIL(FUN_0027b9f8);
    void Read(Stream* stream) RETAIL(ReadCameraLine);
};
CHECK_SIZE(CameraLine, 0x30);

class CameraPath : public CameraSubtype
{
public:
    LayoutPath path;

    static CameraPath* Construct(CameraPath* camera) RETAIL(FUN_0027d640);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027d688);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(CameraPathAt);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(CameraPathAtParameter);
    u32 Type() RETAIL(FUN_0027ba08);
    void Read(Stream* stream) RETAIL(ReadCameraPath);
};
CHECK_SIZE(CameraPath, 0x60);

class BossCamera : public CameraSubtype
{
public:
    Matrix4x4 worldToArena;
    Matrix4x4 arenaToWorld;
    Vector4 orbit;
    u8 curves;
    u8 unusedA1[3];
    f32 radiusShare;
    f32 middleHeight;
    f32 edgeHeight;
    f32 turnLimit;
    u8 unusedB4[0xC0 - 0xB4];
    Vector4 last;
    u8 curveAllAxes;
    u8 unusedD1[0xF];

    void Destroy(u32 destroyFlags) RETAIL(FUN_0027ba30);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(BossCameraAt);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(FUN_0027cef0);
    void TakeLast(const Vector4* place) RETAIL(FUN_0027cfb8);
    u32 Type() RETAIL(FUN_0027ba58);
    void Read(Stream* stream) RETAIL(ReadBossCamera);
    f32 RadiusAt(const Vector4* place) RETAIL(BossCameraRadiusCurve);
    f32 HeightAt(const Vector4* place) RETAIL(BossCameraHeightCurve);
    void LimitTurn(f32 radius, Vector4* place) RETAIL_N32(BossCameraLimitTurn);
};
CHECK_OFFSET(BossCamera, orbit, 0x90);
CHECK_OFFSET(BossCamera, last, 0xC0);
CHECK_SIZE(BossCamera, 0xE0);

union CameraSplineFlags
{
    u32 value;
    struct
    {
        u32 takesOffset : 1;
        u32 unused1 : 31;
    };
};
CHECK_SIZE(CameraSplineFlags, 4);

class CameraSplineCamera : public CameraSubtype
{
public:
    CameraSpline* spline;
    CameraSplineFlags splineFlags;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0027ba60);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(CameraSplineAt);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(CameraSplineAtParameter);
    u32 Type() RETAIL(FUN_0027bac8);
    void Read(Stream* stream) RETAIL(ReadCameraSpline);
    f32 OffsetAt(f32 along) RETAIL_N32(FUN_00279f80);
    void PointBetween(f32 along, const Vector4* target, Vector4* out) RETAIL_N32(FUN_00279d78);
    void KeyShareAt(u32 index, f32* share, u32* found, u32 backwards) RETAIL(FUN_0027d1c0);
    void KeyOffsetAt(u32 index, f32* offset, u32* found, u32 backwards) RETAIL(FUN_0027d1f8);
    void KeyAt(u32 index, u32* key, u32* found, u32 backwards) RETAIL(FUN_0027d230);
};
CHECK_OFFSET(CameraSplineCamera, splineFlags, 0x14);
CHECK_SIZE(CameraSplineCamera, 0x18);

struct CameraRotationKey
{
    Vector4 rotation;
    f32 time;
    u8 unused14[0xC];
};
CHECK_SIZE(CameraRotationKey, 0x20);

struct CameraRotationKeys
{
    CameraRotationKey* keys;
    u16 count;
    u16 capacity;
    u16 growth;
    u8 unused0A[2];
    u8 eases;
    u8 unused0D[3];

    static constexpr u16 Growth = 0x40;
};
CHECK_SIZE(CameraRotationKeys, 0x10);

class SplineArmCamera : public CameraSubtype
{
public:
    CameraRotationKeys rotations;
    CameraSpline spline;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0027bad8);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(FUN_0027d298);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(FUN_0027a248);
    u32 Type() RETAIL(FUN_0027bb80);
};
CHECK_SIZE(SplineArmCamera, 0x70);

class CameraPoint2 : public CameraPoint
{
public:
    enum Modes : u32
    {
        ModeShareOfTheWay = 0,
        ModeFromTheTarget = 1,
        ModeNoFurtherThanThePoint = 2,
    };

    f32 distance;
    u32 mode;
    u8 unused28[8];

    void Destroy(u32 destroyFlags) RETAIL(FUN_0027bb98);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(CameraPoint2At);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(FUN_0027d880);
    u32 Type() RETAIL(FUN_0027bbc0);
    void Read(Stream* stream) RETAIL(ReadCameraPoint2);
};
CHECK_SIZE(CameraPoint2, 0x30);

class OrbitCamera : public CameraSubtype
{
public:
    f32 radius;
    f32 extra;
    f32 nearHeight;
    f32 farHeight;
    f32 farDistance;
    f32 nearDistance;
    u8 unused28[8];
    Vector4 centre;
    u8 unused40[0x10];

    void Destroy(u32 destroyFlags) RETAIL(FUN_0027bbd0);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(FUN_0027a770);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(FUN_0027da20);
    u32 Type() RETAIL(FUN_0027bc00);
    void Read(Stream* stream) RETAIL(FUN_0027da28);
};
CHECK_SIZE(OrbitCamera, 0x50);

class CameraLine2 : public CameraLine
{
public:
    f32 nearDistance;
    f32 farDistance;
    u8 unused38[8];

    void Destroy(u32 destroyFlags) RETAIL(FUN_0027bc18);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(CameraLine2At);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(CameraLine2AtParameter);
    u32 Type() RETAIL(FUN_0027bc40);
    void Read(Stream* stream) RETAIL(ReadCameraLine2);
};
CHECK_SIZE(CameraLine2, 0x40);

class KeyedCamera : public CameraSubtype
{
public:
    CameraSpline* spline;
    CameraRotationKeys keys;
    u8 playing;
    u8 finished;
    u8 unused26[2];
    f32 time;
    f32 rate;
    u8 unused30[0xC];

    void Destroy(u32 destroyFlags) RETAIL(FUN_0027bc48);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(FUN_0027dbe8);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(FUN_0027dbf8);
    u32 Type() RETAIL(FUN_0027bd08);
    void Read(Stream* stream) RETAIL(FUN_0027dd30);
    u32 Play(TimeClock* clock, Vector4* position, Vector4* rotation) RETAIL(FUN_0027dc00);
};
CHECK_OFFSET(KeyedCamera, playing, 0x24);
CHECK_SIZE(KeyedCamera, 0x3C);

class CameraZone : public CameraSubtype
{
public:
    Vector4 cameraBox[5];
    Vector4 targetBox[5];

    void Destroy(u32 destroyFlags) RETAIL(FUN_0027bd18);
    f32 At(const Vector4* point, CameraTarget* target, Vector4* out) RETAIL(CameraZoneAt);
    void AtParameter(f32 along, Vector4* out) RETAIL_N32(FUN_0027ddb0);
    u32 Type() RETAIL(FUN_0027bd40);
    void Read(Stream* stream) RETAIL(ReadCameraZone);
};
CHECK_SIZE(CameraZone, 0xB0);

union MainCameraFlags
{
    u32 value;
    struct
    {
        u32 secondAtParameter : 1;
        u32 allowsSwitchBack : 1;
        u32 setsPitch : 1;
        u32 setsDistance : 1;
        u32 steers : 1;
        u32 noBlendIn : 1;
        u32 setsYaw : 1;
        u32 setsFov : 1;
        u32 givesTargetBox : 1;
        u32 framesInstances : 1;
        u32 valuesAlongGeometry : 1;
        u32 alwaysTakesValues : 1;
        u32 setsPositionFollowRate : 1;
        u32 setsTargetFollowRate : 1;
        u32 unused14 : 1;
        u32 setsYawSpeed : 1;
        u32 blendsInFromYaw : 1;
        u32 blendsInFromPitch : 1;
        u32 blendsInFromDistance : 1;
        u32 onlyLooksAtTarget : 1;
        u32 keepsHeight : 1;
        u32 holdsStill : 1;
        u32 tilts : 1;
        u32 noProbes : 1;
        u32 cutsFromSameKind : 1;
        u32 blendsWhenNear : 1;
        u32 needsRunningCamera : 1;
        u32 ignoresPlayerState : 1;
        u32 targetBoxUnturned : 1;
        u32 blendsAlongLine : 1;
        u32 skipsViewCheck : 1;
        u32 addsExtraYaw : 1;
    };
};
CHECK_SIZE(MainCameraFlags, 4);

union MainCameraSwitches
{
    u16 value;
    struct
    {
        u16 secondSlot : 1;
        u16 keepsProbesWhileIgnoring : 1;
        u16 resetsController : 1;
        u16 unused3 : 13;
    };
};
CHECK_SIZE(MainCameraSwitches, 2);

struct MainCamera
{
    MainCameraFlags flags;
    MainCameraSwitches switches;
    u16 unused06;
    CameraSubtype* first;
    CameraSubtype* second;
    f32 blendTime;
    u8 unused14[0xC];
    Vector4 targetBoxMin;
    Vector4 targetBoxMax;
    f32 framingDistance;
    f32 framingShare;
    u32 fovStart;
    u32 fovEnd;
    u32 pitchStart;
    u32 pitchEnd;
    u32 yawStart;
    u32 yawEnd;
    f32 distanceStart;
    f32 distanceEnd;
    f32 positionFollowRate;
    f32 targetFollowRate;
    u32 yawSpeed;
    u32 blendInYaw;
    u32 blendInPitch;
    f32 blendInDistance;
    s8 group;
    u8 unused81[0xF];

    static MainCamera* Construct(MainCamera* camera) RETAIL(FUN_00279488);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027ce70);
    void Read(Stream* stream) RETAIL(ReadMainCamera);
    u32 NearerBlendIn(const s32* yaw) RETAIL(FUN_00279788);
};
CHECK_OFFSET(MainCamera, targetBoxMin, 0x20);
CHECK_OFFSET(MainCamera, fovStart, 0x48);
CHECK_OFFSET(MainCamera, positionFollowRate, 0x68);
CHECK_OFFSET(MainCamera, group, 0x80);
CHECK_SIZE(MainCamera, 0x90);

extern "C"
{
    extern const GccVTableEntry g_CameraSubtypeVTable[] RETAIL(CameraSubtypeBase_Methods);
    extern const GccVTableEntry g_CameraPointVTable[] RETAIL(CameraSubtype_0x1C02_Methods);
    extern const GccVTableEntry g_CameraLineVTable[] RETAIL(CameraSubtype_0x1C03_Methods);
    extern const GccVTableEntry g_CameraPathVTable[] RETAIL(CameraSubtype_0x1C04_Methods);
    extern const GccVTableEntry g_BossCameraVTable[] RETAIL(CameraSubtype_0xA19_Methods);
    extern const GccVTableEntry g_CameraSplineCameraVTable[] RETAIL(CameraSubtype_0x1C06_Methods);
    extern const GccVTableEntry g_SplineArmCameraVTable[] RETAIL(CameraSubtype_0x1C09_Methods);
    extern const GccVTableEntry g_CameraPoint2VTable[] RETAIL(CameraSubtype_0x1C0B_Methods);
    extern const GccVTableEntry g_OrbitCameraVTable[] RETAIL(CameraSubtype_0x1C0C_Methods);
    extern const GccVTableEntry g_CameraLine2VTable[] RETAIL(CameraSubtype_0x1C0D_Methods);
    extern const GccVTableEntry g_KeyedCameraVTable[] RETAIL(CameraSubtype_0x1C0E_Methods);
    extern const GccVTableEntry g_CameraZoneVTable[] RETAIL(CameraSubtype_0x1C0F_Methods);
    extern const GccVTableEntry g_CameraSplineVTable[] RETAIL(D_002F5C58);
    extern const GccVTableEntry g_SplineSamplesVTable[] RETAIL(D_002F5C78);

    CameraSubtype* MakeCameraSubtype(void* factory, u32 type) RETAIL(FUN_0026fa58);
    void DestroyCameraItemBuilder(void* factory, u32 destroyFlags) RETAIL(FUN_0027b9a0);
    f32 KeyShare(const u32* key) RETAIL(FUN_0027d960);
    f32 KeyOffset(const u32* key) RETAIL(FUN_0027d9b8);
    f32 EaseInOut(f32 share, const f32* sharpness) RETAIL_N32(FUN_0027e148);
    Vector4* RotationAt(Vector4* out, const CameraRotationKeys* keys, f32 along) RETAIL_N32(FUN_0027a390);

    f32 NearestLineParameter(const Vector4* line, const Vector4* point) RETAIL(FUN_001849f0);
    void ReadLine(Vector4* line, Stream* stream) RETAIL(FUN_0018d268);
    void PathNearestSearch(LayoutPath* path, const Vector4* point, CurveSearch* search) RETAIL(FUN_001892b8);
    f32 PathNearestParameter(const LayoutPath* path, const CurveSearch* search) RETAIL(FUN_0018e890);
    void PathPointAt(f32 along, const LayoutPath* path, Vector4* out) RETAIL_N32(FUN_00189440);
    void SplineNearestSearch(CameraSpline* spline, const Vector4* point, CurveSearch* search) RETAIL(FUN_0018af78);
    f32 SplineNearestParameter(const CameraSpline* spline, const CurveSearch* search) RETAIL(FUN_0018f300);
    s32 SplineSegmentAt(f32 distance, const CameraSpline* spline, f32* into) RETAIL_N32(FUN_0018f0e8);
    void SplinePointIn(f32 into, const CameraSpline* spline, Vector4* out, s32 segment) RETAIL_N32(FUN_0018a7a8);
    void SplineSamplePoint(const CameraSpline* spline, Vector4* out, s32 segment) RETAIL(FUN_0018f060);
    void DestroySpline(CameraSpline* spline, u32 destroyFlags) RETAIL(FUN_0018f1f0);
    void DestroySplineSamples(CameraSpline* spline, u32 destroyFlags) RETAIL(FUN_0018f088);
    void SplineDifferencesStep(const CameraSpline* spline, Vector4* differences) RETAIL(FUN_0018f330);
    s32 RefineSplineNearest(CameraSpline* spline, f32* into, f32* distanceSquared) RETAIL(FUN_0018f278);
    f32 SplineDistanceSquaredIn(f32 into, CameraSpline* spline) RETAIL_N32(FUN_0018f2d8);
    f32 SplineSegmentDistanceSquared(f32 into, CameraSpline* spline) RETAIL_N32(FUN_0018ae68);
    u32 BoxFractionsOf(const Vector4* box, const Vector4* point, Vector4* projected, f32* across, f32* along) RETAIL(BoxFractionsOf);
    void BoxPointAtFractions(f32 across, f32 along, const Vector4* box, Vector4* out) RETAIL_N32(BoxPointAtFractions);
}

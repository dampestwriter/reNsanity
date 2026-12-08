#pragma once

#include "abi.h"
#include "common.h"
#include "game/instances.h"
#include "game/math.h"
#include "gcc2.h"

class CameraSubtype;
struct ChunkData;
struct ChunkLinkData;
struct Reference;
struct TimeClock;

struct CameraShake
{
    Vector4 offset;
    Vector4 previous;
    Vector4 push;
    Reference* centre;
    Matrix4x4 toCentre;
    f32 limit;
    f32 unused84;
    f32 damping;
};
CHECK_OFFSET(CameraShake, centre, 0x30);
CHECK_OFFSET(CameraShake, limit, 0x80);
CHECK_SIZE(CameraShake, 0x90);

extern "C"
{
    extern CameraShake g_CameraShake RETAIL(D_003BDB30);

    CameraShake* ConstructCameraShake(CameraShake* shake) RETAIL(FUN_0026fd60);
    void PushCameraShake(CameraShake* shake, const Vector4* from, f32 strength, f32 falloff) RETAIL_N32(FUN_0026fe40);
    void PushCameraShakeAxes(CameraShake* shake, const Vector4* from, f32 xStrength, f32 yStrength, f32 zStrength, f32 falloff)
        RETAIL_N32(FUN_00270040);
    void StepCameraShake(CameraShake* shake) RETAIL(FUN_00270398);
    void CameraShakeOffset(const CameraShake* shake, Vector4* offset) RETAIL(FUN_0027be10);
    void VibrateForShake(f32 strength) RETAIL(FUN_0027bd48);
}

enum CameraCurve : u32
{
    CurveEven = 0,
    CurveSmooth = 2,
};

union CameraFollowerBits
{
    u32 value;
    struct
    {
        u32 way : 4;
        u32 ownWay : 4;
        u32 keepsRate : 1;
        u32 unused9 : 23;
    };
};
CHECK_SIZE(CameraFollowerBits, 4);

class CameraPointFollower
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        TakeSlot = 2,
        ResetSlot = 3,
        StepSlot = 4,
        FollowSubtypeSlot = 5,
        SetRateSlot = 6,
        SetKeepsRateSlot = 7,
        CanChangeChunkSlot = 8,
    };

    enum Ways : u32
    {
        WayAtOnce = 0,
        WayLinear = 1,
        WaySquared = 2,
        WaySquareRoot = 3,
    };

    const GccVTableEntry* vtable;
    CameraFollowerBits bits;
    u8 unused08[8];
    Vector4 point;
    f32 rate;
    f32 ownRate;
    u8 unused28[8];

    static CameraPointFollower* Construct(CameraPointFollower* follower) RETAIL(FUN_0027de68);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027df20);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_0027e900);
    void Take(const Vector4* rotation, const Vector4* point) RETAIL(FUN_0027df50);
    void Reset() RETAIL(func_0027E0B0);
    void Step(TimeClock* clock, const Vector4* rotation, Vector4* point) RETAIL(func_0027A918);
    void FollowSubtype(const CameraSubtype* subtype) RETAIL(func_0027DF60);
    void SetRate(f32 rate) RETAIL_N32(func_0027E030);
    void SetKeepsRate(u32 keeps) RETAIL(FUN_0027de28);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0027e100);

    void DestroyVirtual(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, destroyFlags);
    }

    void TakeVirtual(const Vector4* rotation, const Vector4* point)
    {
        CallVirtual<void>(this, vtable, TakeSlot, rotation, point);
    }

    void ResetVirtual()
    {
        CallVirtual<void>(this, vtable, ResetSlot);
    }

    void StepVirtual(TimeClock* clock, const Vector4* rotation, Vector4* point)
    {
        CallVirtual<void>(this, vtable, StepSlot, clock, rotation, point);
    }

    void FollowSubtypeVirtual(const CameraSubtype* subtype)
    {
        CallVirtual<void>(this, vtable, FollowSubtypeSlot, subtype);
    }

    void SetRateVirtual(f32 rate)
    {
        CallVirtual<void>(this, vtable, SetRateSlot, rate);
    }

    void SetKeepsRateVirtual(u32 keeps)
    {
        CallVirtual<void>(this, vtable, SetKeepsRateSlot, keeps);
    }

    u32 CanChangeChunkVirtual(ChunkData* from, ChunkLinkData* link)
    {
        return CallVirtual<u32>(this, vtable, CanChangeChunkSlot, from, link);
    }
};
CHECK_OFFSET(CameraPointFollower, point, 0x10);
CHECK_OFFSET(CameraPointFollower, rate, 0x20);
CHECK_SIZE(CameraPointFollower, 0x30);

class CameraTarget
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        ResetSlot = 2,
        StepSlot = 3,
        ValueSlot = 4,
        CanChangeChunkSlot = 5,
    };

    f32 along;
    u8 unused04[0xC];
    Vector4 rotation;
    Vector4 point;
    Vector4 objectRotation;
    Vector4 objectPosition;
    Vector4 velocity;
    u8 facesMovement;
    u8 smoothed;
    u8 unused62[2];
    const GccVTableEntry* vtable;

    static void ConstructBase(CameraTarget* target);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027b768);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0027b798);

    void DestroyVirtual(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, destroyFlags);
    }

    void ResetVirtual()
    {
        CallVirtual<void>(this, vtable, ResetSlot);
    }

    void StepVirtual(TimeClock* clock)
    {
        CallVirtual<void>(this, vtable, StepSlot, clock);
    }

    f32 ValueVirtual(CameraNode* trigger)
    {
        return CallVirtual<f32>(this, vtable, ValueSlot, trigger);
    }

    u32 CanChangeChunkVirtual(ChunkData* from, ChunkLinkData* link)
    {
        return CallVirtual<u32>(this, vtable, CanChangeChunkSlot, from, link);
    }
};
CHECK_OFFSET(CameraTarget, point, 0x20);
CHECK_OFFSET(CameraTarget, objectPosition, 0x40);
CHECK_OFFSET(CameraTarget, facesMovement, 0x60);
CHECK_OFFSET(CameraTarget, smoothed, 0x61);
CHECK_OFFSET(CameraTarget, vtable, 0x64);

class CameraPositioner
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        ResetSlot = 2,
        StepSlot = 3,
        TakeSlot = 4,
        CanChangeChunkSlot = 5,
        KeepsRigRotationSlot = 6,
    };

    u32 unused00;
    s32 fov;
    u8 unused08[8];
    Vector4 rotation;
    Vector4 position;
    u8 smoothed;
    u8 keepsRate;
    u8 unused32[2];
    const GccVTableEntry* vtable;
    u8 unused38[8];

    static void ConstructBase(CameraPositioner* positioner);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027c210);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0027c240);
    u32 KeepsRigRotation() RETAIL(FUN_0027b760);

    void DestroyVirtual(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, destroyFlags);
    }

    void ResetVirtual(InstanceContext* instance, CameraTarget* target)
    {
        CallVirtual<void>(this, vtable, ResetSlot, instance, target);
    }

    void StepVirtual(TimeClock* clock, CameraTarget* target)
    {
        CallVirtual<void>(this, vtable, StepSlot, clock, target);
    }

    void TakeVirtual(f32 value, CameraNode* trigger, CameraTarget* target)
    {
        CallVirtual<void>(this, vtable, TakeSlot, value, trigger, target);
    }

    u32 CanChangeChunkVirtual(ChunkData* from, ChunkLinkData* link)
    {
        return CallVirtual<u32>(this, vtable, CanChangeChunkSlot, from, link);
    }

    u32 KeepsRigRotationVirtual()
    {
        return CallVirtual<u32>(this, vtable, KeepsRigRotationSlot);
    }
};
CHECK_OFFSET(CameraPositioner, fov, 0x4);
CHECK_OFFSET(CameraPositioner, position, 0x20);
CHECK_OFFSET(CameraPositioner, vtable, 0x34);
CHECK_SIZE(CameraPositioner, 0x40);

union CameraRigBits
{
    u32 value;
    struct
    {
        u32 smoothed : 1;
        u32 ignoresTrigger : 1;
        u32 ownsTargetFollower : 1;
        u32 ownsCameraFollower : 1;
        u32 ownsTarget : 1;
        u32 ownsPositioner : 1;
        u32 unused6 : 26;
    };
};
CHECK_SIZE(CameraRigBits, 4);

class CameraRig
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        ResetSlot = 2,
        StepSlot = 3,
        CanChangeChunkSlot = 4,
        PrepareSlot = 5,
        RestoreDefaultsSlot = 6,
        AssembleSlot = 7,
    };

    CameraRigBits bits;
    CameraNode* trigger;
    CameraPointFollower* targetFollower;
    CameraPointFollower* cameraFollower;
    CameraTarget* target;
    CameraPositioner* positioner;
    u8 unused18[8];
    Vector4 keptRotation;
    const GccVTableEntry* vtable;
    u8 unused34[0xC];

    static CameraRig* Construct(CameraRig* rig) RETAIL(FUN_0027b948);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0026f228);
    void Reset(InstanceContext* instance) RETAIL(FUN_0026f330);
    void Step(TimeClock* clock) RETAIL(FUN_0026f3f0);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0026f778);
    void DropTargetFollower() RETAIL(FUN_0027b830);
    void DropCameraFollower() RETAIL(FUN_0027b888);
    void DropTarget() RETAIL(FUN_0027b8e0);

    void DestroyVirtual(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, destroyFlags);
    }

    void ResetVirtual(InstanceContext* instance)
    {
        CallVirtual<void>(this, vtable, ResetSlot, instance);
    }

    void StepVirtual(TimeClock* clock)
    {
        CallVirtual<void>(this, vtable, StepSlot, clock);
    }

    u32 CanChangeChunkVirtual(ChunkData* from, ChunkLinkData* link)
    {
        return CallVirtual<u32>(this, vtable, CanChangeChunkSlot, from, link);
    }
};
CHECK_OFFSET(CameraRig, keptRotation, 0x20);
CHECK_OFFSET(CameraRig, vtable, 0x30);
CHECK_SIZE(CameraRig, 0x40);

class CutscenePositioner : public CameraPositioner
{
public:
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027cd20);
    void Reset(InstanceContext* instance, CameraTarget* target) RETAIL(FUN_0027cd58);
    void Clear() RETAIL(FUN_0027cd88);
    void Step(TimeClock* clock, CameraTarget* target) RETAIL(FUN_0027cd90);
    void Take(f32 value, CameraNode* trigger, CameraTarget* target) RETAIL_N32(FUN_0027cd78);
};
CHECK_SIZE(CutscenePositioner, 0x40);

class CutsceneCameraRig : public CameraRig
{
public:
    CutscenePositioner ownPositioner;

    static CutsceneCameraRig* Construct(CutsceneCameraRig* rig) RETAIL(FUN_0027e7a0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027e888);
    void Prepare(InstanceContext* player) RETAIL(FUN_0027e8b8);
    void RestoreDefaults() RETAIL(FUN_0027e8e0);
    void Assemble() RETAIL(FUN_0027e8e8);

    void AssembleVirtual()
    {
        CallVirtual<void>(this, vtable, AssembleSlot);
    }
};
CHECK_OFFSET(CutsceneCameraRig, ownPositioner, 0x40);
CHECK_SIZE(CutsceneCameraRig, 0x80);

union ScriptedTargetBits
{
    u32 value;
    struct
    {
        u32 moving : 1;
        u32 curve : 3;
        u32 unused4 : 28;
    };
};
CHECK_SIZE(ScriptedTargetBits, 4);

class ScriptedCameraTarget : public CameraTarget
{
public:
    ScriptedTargetBits bits;
    u8 unused74[0xC];
    Vector4 start;
    Vector4 end;
    u32 moveStart;
    s32 moveTicks;
    class LayoutPath* path;
    u32 unusedAC;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0027cbf8);
    void Reset() RETAIL(FUN_0027cc28);
    void Step(TimeClock* clock) RETAIL(FUN_00279208);
    f32 Value(CameraNode* node) RETAIL(func_0027CBD8);
    f32 MoveShare(TimeClock* clock) RETAIL(FUN_002793b0);
    void Stop() RETAIL(FUN_0027ccf0);
};
CHECK_OFFSET(ScriptedCameraTarget, bits, 0x70);
CHECK_OFFSET(ScriptedCameraTarget, start, 0x80);
CHECK_OFFSET(ScriptedCameraTarget, moveStart, 0xA0);
CHECK_SIZE(ScriptedCameraTarget, 0xB0);

union ScriptedPositionerBits
{
    u32 value;
    struct
    {
        u32 easesIn : 1;
        u32 easesOut : 1;
        u32 curve : 3;
        u32 arcs : 1;
        u32 unused6 : 26;
    };
};
CHECK_SIZE(ScriptedPositionerBits, 4);

class ScriptedCameraPositioner : public CameraPositioner
{
public:
    ScriptedPositionerBits bits;
    u32 unused44;
    u8 unused48[8];
    Vector4 start;
    Vector4 end;
    s32 startFov;
    s32 endFov;
    u32 moveStart;
    s32 moveTicks;
    u32 easeStart;
    s32 easeTicks;
    class LayoutPath* path;
    u32 unused8C;

    static ScriptedCameraPositioner* Construct(ScriptedCameraPositioner* positioner) RETAIL(FUN_00278798);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027ca40);
    void Reset(InstanceContext* instance, CameraTarget* target) RETAIL(FUN_0027ca70);
    void Step(TimeClock* clock, CameraTarget* target) RETAIL(FUN_00278960);
    void Take(f32 value, CameraNode* trigger, CameraTarget* target) RETAIL_N32(FUN_0027ca90);
    void Clear() RETAIL(FUN_00278840);
    void Stop() RETAIL(FUN_0027cb48);
    f32 MoveShare(TimeClock* clock) RETAIL(FUN_00278da8);
    f32 LinearShare(const u32* now) RETAIL(FUN_00279040);
    f32 EaseShare(const u32* now) RETAIL(FUN_00279118);
    void LookAt(const Vector4* point, Vector4* turn, const Vector4* eye) RETAIL(FUN_0027cac0);
};
CHECK_OFFSET(ScriptedCameraPositioner, bits, 0x40);
CHECK_OFFSET(ScriptedCameraPositioner, start, 0x50);
CHECK_OFFSET(ScriptedCameraPositioner, startFov, 0x70);
CHECK_OFFSET(ScriptedCameraPositioner, path, 0x88);
CHECK_SIZE(ScriptedCameraPositioner, 0x90);

union GameRigScriptBits
{
    u32 value;
    struct
    {
        u32 unused0 : 2;
        u32 unused2 : 1;
        u32 mirrored : 1;
        u32 frameWanted : 1;
        u32 frameChanged : 1;
        u32 hasFirstPlace : 1;
        u32 hasSecondPlace : 1;
        u32 worldUp : 1;
        u32 unused9 : 23;
    };
};
CHECK_SIZE(GameRigScriptBits, 4);

class GameCameraRig : public CameraRig
{
public:
    GameRigScriptBits scriptBits;
    ReferencedObject* firstObject;
    ReferencedObject* secondObject;
    u32 unused4C;
    Vector4 firstPlace;
    Vector4 secondPlace;
    Matrix4x4 frame;
    u32 unusedB0;
    class LayoutPath* targetPath;
    class LayoutPath* cameraPath;
    u32 unusedBC;
    CameraPointFollower ownTargetFollower;
    CameraPointFollower ownCameraFollower;
    ScriptedCameraTarget ownTarget;
    ScriptedCameraPositioner ownPositioner;

    static GameCameraRig* Construct(GameCameraRig* rig) RETAIL(FUN_0027ad50);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027e6c8);
    void Prepare(InstanceContext* player) RETAIL(FUN_0027e718);
    void RestoreDefaults() RETAIL(FUN_0027e770);
    void Assemble() RETAIL(FUN_0027e778);
    void ResetScript() RETAIL(FUN_0027e608);
    void MakeFrame() RETAIL(FUN_0027af78);
    void ClearFirstPlace() RETAIL(FUN_0027e508);
    void ClearSecondPlace() RETAIL(FUN_0027e568);
};
CHECK_OFFSET(GameCameraRig, firstPlace, 0x50);
CHECK_OFFSET(GameCameraRig, frame, 0x70);
CHECK_OFFSET(GameCameraRig, targetPath, 0xB4);
CHECK_OFFSET(GameCameraRig, ownTargetFollower, 0xC0);
CHECK_OFFSET(GameCameraRig, ownTarget, 0x120);
CHECK_OFFSET(GameCameraRig, ownPositioner, 0x1D0);
CHECK_SIZE(GameCameraRig, 0x260);

extern "C"
{
    extern const GccVTableEntry g_CutsceneCameraRigVTable[] RETAIL(D_00304BE8);
    extern const GccVTableEntry g_CutscenePositionerVTable[] RETAIL(D_00304CF0);
    extern const GccVTableEntry g_GameCameraRigVTable[] RETAIL(D_00304C30);
    extern const GccVTableEntry g_ScriptedCameraTargetVTable[] RETAIL(D_00304D30);
    extern const GccVTableEntry g_ScriptedCameraPositionerVTable[] RETAIL(D_00304D68);

    s32* CameraRigPlace(s32* fov, CameraRig* rig, const Matrix4x4* matrix, Vector4* rotation, Vector4* position)
        RETAIL(FUN_0026f880);
    extern s32 g_DefaultFov RETAIL(D_0030A7D0);
    extern s32 g_UnreadCameraAngle9A0 RETAIL(D_0030A9A0);
    extern s32 g_UnreadCameraAngle9B0 RETAIL(D_0030A9B0);
    extern s32 g_UnreadCameraAngle9B8 RETAIL(D_0030A9B8);
    extern s32 g_UnreadCameraAngle9C8 RETAIL(D_0030A9C8);
    extern s32 g_UnreadCameraAngle9D0 RETAIL(D_0030A9D0);
    extern s32 g_UnreadCameraAngle9E0 RETAIL(D_0030A9E0);
    extern s32 g_UnreadCameraAngle9E8 RETAIL(D_0030A9E8);
    extern s32 g_UnreadCameraAngle9F0 RETAIL(D_0030A9F0);
    extern s32 g_UnreadCameraAngle9F8 RETAIL(D_0030A9F8);
    extern s32 g_UnreadCameraAngleA00 RETAIL(D_0030AA00);
    extern s32 g_UnreadCameraAngleA08 RETAIL(D_0030AA08);
    extern s32 g_UnreadCameraAngleA10 RETAIL(D_0030AA10);
    extern s32 g_UnreadCameraAngleA18 RETAIL(D_0030AA18);
    extern s32 g_UnreadCameraAngleA20 RETAIL(D_0030AA20);
    extern s32 g_UnreadCameraAngleA28 RETAIL(D_0030AA28);
    extern s32 g_UnreadCameraAngleA30 RETAIL(D_0030AA30);
    extern s32 g_UnreadCameraAngleA38 RETAIL(D_0030AA38);
    extern s32 g_UnreadCameraAngleA40 RETAIL(D_0030AA40);
    extern s32 g_UnreadCameraAngleA48 RETAIL(D_0030AA48);
    extern s32 g_UnreadCameraAngleA50 RETAIL(D_0030AA50);
    extern s32 g_UnreadCameraAngleA58 RETAIL(D_0030AA58);
    extern s32 g_UnreadCameraAngleA60 RETAIL(D_0030AA60);
    extern Vector4 g_UnreadCameraVector RETAIL(D_003BDC00);
    void InitCameraModule(u32 initialise, u32 priority) RETAIL(FUN_0027b358);
    void ConstructCameraModule() RETAIL(FUN_0027ea00);
}

union CameraLensBits
{
    u32 value;
    struct
    {
        u32 projectionChanged : 1;
        u32 ownsRig : 1;
        u32 ownsNext : 1;
        u32 curve : 3;
        u32 unused6 : 26;
    };
};
CHECK_SIZE(CameraLensBits, 4);

struct CameraLensNode : GameNode
{
    static constexpr u32 TypeId = 0x141F;

    CameraLensBits bits;
    s32 fov;
    f32 pixelAspect;
    f32 nearPlane;
    f32 farPlane;
    CameraRig* rig;
    CameraRig* next;
    u32 blendStart;
    s32 blendTicks;

    static CameraLensNode* Construct(CameraLensNode* node) RETAIL(FUN_0027be38);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0027bef0);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_0027bfb8);
    u32 Kind() RETAIL(GetNodeIndex_0x9);
    void Step(TimeClock* clock, u32 way) RETAIL(FUN_0027c068);
    u32 Update(TimeClock* clock) RETAIL(FUN_00270ad8);
    u32 Type() RETAIL(FUN_0027b600);
    CameraRig* SetRig(CameraRig* rig, u32 reset) RETAIL(FUN_0027c0e0);
    CameraRig* BlendTo(CameraRig* rig, s32 ticks, u8 curve) RETAIL(FUN_00270918);
};
CHECK_OFFSET(CameraLensNode, bits, 0x18);
CHECK_OFFSET(CameraLensNode, rig, 0x2C);
CHECK_SIZE(CameraLensNode, 0x3C);

extern "C"
{
    extern const GccVTableEntry g_CameraLensNodeVTable[] RETAIL(UnkNode_0x9_Methods);
    extern const GccVTableEntry g_CameraRigVTable[] RETAIL(D_00305148);
    extern const GccVTableEntry g_CameraPointFollowerVTable[] RETAIL(D_00304CA0);
    extern const GccVTableEntry g_CameraFollowerBaseVTable[] RETAIL(D_00305310);
    extern const GccVTableEntry g_CameraTargetVTable[] RETAIL(D_00305208);
    extern const GccVTableEntry g_CameraPositionerVTable[] RETAIL(D_00305240);

    s32* CameraLensBlend(s32* fov, CameraLensNode* lens, TimeClock* clock, Matrix4x4* matrix) RETAIL(FUN_002705d8);
}

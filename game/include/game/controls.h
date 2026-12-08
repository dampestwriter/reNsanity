#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/bindings.h"
#include "game/math.h"

struct AgentNode;
struct GamePad;
struct InstanceContext;
struct ObjectPlace;
struct TimeClock;

class ControlsHandler
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        ResetSlot = 2,
        FrameSlot = 3,
    };

    enum Action : u32
    {
        ActionCross = 0,
        ActionSquare = 1,
        ActionCircle = 2,
        ActionL = 3,
        ActionR = 4,
        ActionL2 = 5,
        ActionStart = 6,
    };

    enum Axis : u32
    {
        AxisX = 0,
        AxisY = 1,
    };

    ButtonBindings bindings;
    const GccVTableEntry* vtable;

    static ControlsHandler* Construct(ControlsHandler* handler, u32 axisCount, u32 actionCount) RETAIL(FUN_00164e90);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00164f58);

    void StickInWorld(ObjectPlace* place, const Matrix4x4* view, const Vector4* stick, Vector4* out) RETAIL(FUN_00162830);
    void TurnToward(const Vector4* direction, const Vector4* up, const Vector4* forward, Vector4* turn) RETAIL(FUN_001629d0);
    void GiveTurn(Vector4* turn, const Vector4* move, AgentNode* node) RETAIL(FUN_00162c40);
    void Move(f32 length, InstanceContext* instance, const Vector4* direction) RETAIL_N32(FUN_00162da8);
    void MoveBy(TimeClock* clock, const Vector4* velocity, InstanceContext* instance) RETAIL(FUN_001630d8);
    void ReadButtons(GamePad* pad, InstanceContext* instance) RETAIL(FUN_00163270);

    void DestroyVirtual(u32 destroyFlags)
    {
        CallVirtual<void>(this, vtable, DestroySlot, destroyFlags);
    }

    void ResetVirtual()
    {
        CallVirtual<void>(this, vtable, ResetSlot);
    }

    void FrameVirtual(TimeClock* clock, GamePad* pad, InstanceContext* instance)
    {
        CallVirtual<void>(this, vtable, FrameSlot, clock, pad, instance);
    }
};
CHECK_OFFSET(ControlsHandler, vtable, 0xC);
CHECK_SIZE(ControlsHandler, 0x10);

class CharacterControls : public ControlsHandler
{
public:
    static CharacterControls* Construct(CharacterControls* handler) RETAIL(InitBindings);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00164e60);
    void Reset() RETAIL(FUN_00164e88);
    void Frame(TimeClock* clock, GamePad* pad, InstanceContext* instance) RETAIL(FUN_00162ed8);
};
CHECK_SIZE(CharacterControls, 0x10);

class VehicleControls : public ControlsHandler
{
public:
    u8 stickIsCross;
    u8 unused11[3];

    static VehicleControls* Construct(VehicleControls* handler, u32 stickIsCross) RETAIL(InitVehicleButtonBindings);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00164d78);
    void Reset() RETAIL(FUN_00164da0);
    void Frame(TimeClock* clock, GamePad* pad, InstanceContext* instance) RETAIL(FUN_00162358);
};
CHECK_SIZE(VehicleControls, 0x14);

class StickControls : public ControlsHandler
{
public:
    void Destroy(u32 destroyFlags) RETAIL(FUN_00164fb0);
    void Reset() RETAIL(FUN_00165008);
    void Frame(TimeClock* clock, GamePad* pad, InstanceContext* instance) RETAIL(FUN_00165010);
};

extern "C"
{
    extern const GccVTableEntry g_ControlsHandlerVTable[] RETAIL(D_002F46D8);
    extern const GccVTableEntry g_CharacterControlsVTable[] RETAIL(D_002F4688);
    extern const GccVTableEntry g_VehicleControlsVTable[] RETAIL(D_002F46B0);
}

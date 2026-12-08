#pragma once

#include "abi.h"
#include "common.h"

struct GamePad;
struct PadButtons;

union ButtonBindingFlags
{
    u32 value;
    struct
    {
        u32 count : 4;
        u32 hasModifier : 1;
        u32 modifierHeld : 1;
        u32 modifier : 8;
        u32 unused14 : 18;
    };
};
CHECK_SIZE(ButtonBindingFlags, 4);

struct ButtonBinding
{
    static constexpr u32 MostButtons = 4;

    u8 buttons[MostButtons];
    ButtonBindingFlags flags;
};
CHECK_SIZE(ButtonBinding, 8);

struct AxisBinding
{
    ButtonBinding binding;
    f32 deadZone;
    f32 scale;
};
CHECK_SIZE(AxisBinding, 0x10);

struct ButtonBindings
{
    static constexpr f32 AxisDeadZone = Rounded(0.3);

    enum Edge : u32
    {
        WhileHeld = 0,
        OnPress = 1,
    };

    u8 actionCount;
    u8 axisCount;
    u8 unused02[2];
    ButtonBinding* actions;
    AxisBinding* axes;

    static ButtonBindings* Construct(ButtonBindings* bindings, u32 axisCount, u32 actionCount) RETAIL(FUN_002b3730);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002b4290);
    void Clear() RETAIL(FUN_002b42f8);
    void AddButton(u32 action, u32 button) RETAIL(SetDigitalBind);
    u32 Has(const PadButtons* pad, u32 action, u32 onPress) RETAIL(FUN_002b3868);
    f32 Pressure(GamePad* pad, u32 action) RETAIL(FUN_002b39a8);
    f32 AxisValue(GamePad* pad, u32 axis) RETAIL(FUN_002b3b40);
    void AddAxis(f32 deadZone, u32 axis, u32 padAxis) RETAIL_N32(SetAnalogBind);
};
CHECK_SIZE(ButtonBindings, 0xC);

#pragma once

#include "common.h"

namespace Platform::Pads
{
enum State : s32
{
    StateDisconnected = 0,
    StateFindingPad = 1,
    StateFindingCtp1 = 2,
    StateExecutingRequest = 4,
    StateStable = 6,
    StateError = 7,
};

enum RequestState : s32
{
    RequestComplete = 0,
    RequestFailed = 1,
    RequestBusy = 2,
};

enum ModeInfo : s32
{
    InfoCurrentId = 1,
    InfoCurrentExtendedId = 2,
    InfoCurrentIndex = 3,
    InfoModeTable = 4,
};

constexpr s32 ModeTableLength = -1;

enum ModeId : s32
{
    ModeIdDigital = 4,
    ModeIdAnalog = 7,
};

enum MainMode : s32
{
    MainModeDigital = 0,
    MainModeAnalog = 1,
};

enum ModeLock : s32
{
    ModeUnlocked = 2,
    ModeLocked = 3,
};

constexpr s32 CountActuators = -1;

constexpr u32 BufferSize = 256;

enum ReportByte : u32
{
    ReportMode = 1,
    ReportButtonsHigh = 2,
    ReportButtonsLow = 3,
    StickRightX = 4,
    StickRightY = 5,
    StickLeftX = 6,
    StickLeftY = 7,
    PressureRight = 8,
    PressureLeft = 9,
    PressureUp = 10,
    PressureDown = 11,
    PressureTriangle = 12,
    PressureCircle = 13,
    PressureCross = 14,
    PressureSquare = 15,
    PressureL1 = 16,
    PressureR1 = 17,
    PressureL2 = 18,
    PressureR2 = 19,
};

s32 Initialise();
s32 Open(s32 port, s32 slot, void* buffer);
s32 Close(s32 port, s32 slot);
s32 Read(s32 port, s32 slot, u8* data);
State GetState(s32 port, s32 slot);
RequestState GetRequestState(s32 port, s32 slot);
s32 InfoMode(s32 port, s32 slot, ModeInfo info, s32 index);
s32 SetMainMode(s32 port, s32 slot, MainMode mode, ModeLock lock);
s32 InfoActuator(s32 port, s32 slot, s32 actuator, s32 term);
s32 SetActuatorAlign(s32 port, s32 slot, const u8 align[6]);
s32 SetActuatorDirect(s32 port, s32 slot, const u8 values[6]);
s32 InfoPressureMode(s32 port, s32 slot);
s32 EnterPressureMode(s32 port, s32 slot);

enum CameraInversionAxis : u32
{
    CameraInvertsHorizontal = 1,
    CameraInvertsVertical = 2,
};

u32 CameraInversion();
}

#pragma once

#include "abi.h"
#include "common.h"
#include "game/math.h"

struct AiPosition;
struct ExitPointAnimation;
struct InstanceContext;
struct Reference;

union AttachmentBits
{
    u64 value;
    struct
    {
        u64 follow : 4;
        u64 kind : 3;
        u64 keepsOffset : 1;
        u64 unused8 : 8;
        u64 exitPoint : 8;
        u64 joined : 1;
        u64 hangs : 1;
        u64 unused26 : 38;
    };
};
CHECK_SIZE(AttachmentBits, 8);

struct Attachment
{
    enum Follow : u32
    {
        FollowsPlace = 0,
        FollowsPosition = 1,
        FollowsHanging = 2,
        FollowsSpring = 4,
        FollowsPinned = 5,
        FollowsJoining = 6,
    };

    enum Kind : u32
    {
        KindInstance = 0,
        KindPosition = 1,
        KindSpring = 2,
    };

    Matrix4x4 offset;
    Matrix4x4 takenOffset;
    Vector4 point;
    InstanceContext* instance;
    Reference* instanceReference;
    AiPosition* position;
    Reference* focus;
    InstanceContext* holder;
    ExitPointAnimation* exitPoint;
    ExitPointAnimation* focusExitPoint;
    f32 stiffness;
    f32 damping;
    f32 length;
    AttachmentBits bits;
};
CHECK_OFFSET(Attachment, point, 0x80);
CHECK_OFFSET(Attachment, instanceReference, 0x94);
CHECK_OFFSET(Attachment, holder, 0xA0);
CHECK_OFFSET(Attachment, bits, 0xB8);
CHECK_SIZE(Attachment, 0xC0);

extern "C"
{
    Attachment* ConstructAttachment(Attachment* attachment, InstanceContext* holder, InstanceContext* instance) RETAIL(FUN_00192c80);
    Attachment* ConstructPositionAttachment(Attachment* attachment, InstanceContext* holder, AiPosition* position)
        RETAIL(FUN_00192db8);
    void DestroyAttachment(Attachment* attachment, u32 destroyFlags) RETAIL(FUN_00192e30);
    void AttachToHolder(f32 push, Attachment* attachment, u32 keepOffset, Matrix4x4* matrix) RETAIL_N32(FUN_00192ef8);
    void AttachAtExitPoint(Attachment* attachment, u32 exitPoint, u32 keepOffset, Matrix4x4* matrix) RETAIL(FUN_00193328);
    void SetAttachmentSpring(f32 stiffness, f32 length, Attachment* attachment, const Vector4* point, const Vector4* offset,
                             InstanceContext* focus, u32 focusExitPoint) RETAIL_N32(FUN_00193498);
    void SetAttachmentExitPoint(Attachment* attachment, u32 exitPoint) RETAIL(FUN_00193630);
    void HangFromHolder(Attachment* attachment, InstanceContext* instance) RETAIL(FUN_001936a0);
}

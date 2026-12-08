#pragma once

#include "abi.h"
#include "common.h"
#include "game/attachment.h"
#include "game/instances.h"
#include "game/math.h"

struct AiPosition;
struct ChunkData;
struct ChunkLinkData;
struct TimeClock;

union AttachmentsPathBits
{
    u32 value;
    struct
    {
        u32 count : 5;
        u32 unused5 : 27;
    };
};
CHECK_SIZE(AttachmentsPathBits, 4);

struct AttachmentsPath
{
    static constexpr u32 Most = 16;

    Attachment* entries[Most];
    AttachmentsPathBits bits;

    u32 Count() const
    {
        return bits.count;
    }
};
CHECK_SIZE(AttachmentsPath, 0x44);

union AttachmentsNodeBits
{
    u32 value;
    struct
    {
        u32 linkedCount : 5;
        u32 noPath : 1;
        u32 unused6 : 1;
        u32 currentLinked : 5;
        u32 unused12 : 20;
    };
};
CHECK_SIZE(AttachmentsNodeBits, 4);

union AttachmentLinkFlags
{
    u8 value;
    struct
    {
        u8 kept : 1;
        u8 marked : 1;
        u8 unused2 : 6;
    };

    enum Mask : u8
    {
        Kept = 0x1,
        Marked = 0x2,
    };
};
CHECK_SIZE(AttachmentLinkFlags, 1);

struct AttachmentsNode : GameNode
{
    static constexpr u32 ClassId = 0x130A;
    static constexpr u32 MostLinked = 16;
    static constexpr u32 CountMask = 0x1F;

    AttachmentsNodeBits bits;
    f32 stickiness;
    InstanceContext* linked[MostLinked];
    AttachmentLinkFlags linkFlags[MostLinked];
    AttachmentsPath* path;

    u32 LinkedCount() const
    {
        return bits.linkedCount;
    }

    static AttachmentsNode* Construct(AttachmentsNode* node) RETAIL(FUN_00196030);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00196070);
    u32 CanChangeChunk(ChunkData* from, ChunkLinkData* link) RETAIL(FUN_001960b8);
    void Step(TimeClock* clock, u32 way) RETAIL(FUN_00196168);
    u32 Update(TimeClock* clock) RETAIL(FUN_00197548);
    u32 GetKind() RETAIL(GetNodeIndex_0019A7F8);
    u32 GetClassId() RETAIL(FUN_0019a800);

    void Reset() RETAIL(FUN_00196208);
    u32 UnlinkAt(u32 index, u32 force) RETAIL(FUN_00195ed8);
    u32 LetGo(InstanceContext* instance) RETAIL(FUN_00195f68);
    void FreeEmptyPath() RETAIL(FUN_00195fd8);
    u32 NoneKept() RETAIL(FUN_001963b8);
    Attachment* Add(InstanceContext* holder, InstanceContext* instance) RETAIL(FUN_001965d8);
    void UnlinkUnkept() RETAIL(FUN_001970d8);
    void UnlinkMissing() RETAIL(FUN_00197290);
    InstanceContext* UnlinkIndex(u32 index) RETAIL(FUN_00197440);
    u32 FollowPath() RETAIL(FUN_001974e8);
};
CHECK_OFFSET(AttachmentsNode, bits, 0x18);
CHECK_OFFSET(AttachmentsNode, linked, 0x20);
CHECK_OFFSET(AttachmentsNode, linkFlags, 0x60);
CHECK_SIZE(AttachmentsNode, 0x74);

union AttachFlags
{
    u32 value;
    struct
    {
        u32 withOffset : 1;
        u32 replaces : 1;
        u32 launchesReplaced : 1;
        u32 marksLink : 1;
        u32 unused4 : 28;
    };

    enum Mask : u32
    {
        WithOffset = 0x1,
        Replaces = 0x2,
        LaunchesReplaced = 0x4,
        MarksLink = 0x8,
    };
};
CHECK_SIZE(AttachFlags, 4);

extern "C"
{
    extern const GccVTableEntry g_AttachmentsNodeVTable[] RETAIL(D_002F6010);
    extern Attachment* g_LastAttachment RETAIL(D_00309B88);
    extern u16 g_AttachedPositionFlag RETAIL(D_0030AA9C);

    void AttachmentAnchor(Attachment* attachment, Vector4* out) RETAIL(FUN_001937a8);
    void HoldAttachmentOnSpring(Attachment* attachment, f32 strength, f32 stiffness) RETAIL_N32(FUN_00193848);
    void HoldAttachmentInPlace(Attachment* attachment, f32 strength, f32 stiffness) RETAIL_N32(FUN_001939e8);
    void HandOnVelocity(Attachment* attachment) RETAIL(FUN_00193960);
    void MakeAttachmentMatrix(Attachment* attachment, u32 positionOnly) RETAIL(FUN_00193b18);
    u32 UpdateAttachment(Attachment* attachment) RETAIL(FUN_00193ca8);
    u32 UpdateHanging(Attachment* attachment, const Matrix4x4* holder) RETAIL(FUN_001947d0);
    u32 UpdateSpring(Attachment* attachment, const Matrix4x4* holder) RETAIL(FUN_00194d98);

    AttachmentsPath* ConstructPath(AttachmentsPath* path) RETAIL(FUN_00195188);
    void DestroyPath(AttachmentsPath* path, u32 destroyFlags) RETAIL(FUN_001951a0);
    u32 AddToPath(AttachmentsPath* path, Attachment* attachment) RETAIL(FUN_001951e8);
    s32 PathIndexOf(void* path, InstanceContext* instance) RETAIL(FUN_001953a8);
    Attachment* AttachmentOn(AttachmentsPath* path, InstanceContext* instance) RETAIL(FUN_00195400);
    void RemoveFromPath(AttachmentsPath* path, u32 index, u32 update) RETAIL(FUN_00195450);
    void ClearPath(AttachmentsPath* path) RETAIL(FUN_00195510);
    InstanceContext* UnslottedAttachment(void* path) RETAIL(FUN_001955a0);
    InstanceContext* SlottedAttachment(void* path, u32 slot) RETAIL(FUN_00195600);
    InstanceContext* TakeUnslotted(AttachmentsPath* path) RETAIL(FUN_00195658);
    InstanceContext* TakeSlotted(AttachmentsPath* path, u32 slot) RETAIL(FUN_001956d8);
    u32 RemoveInstanceFromPath(AttachmentsPath* path, InstanceContext* instance, u32 unused, u32 update) RETAIL(FUN_00195758);
    InstanceContext* UpdatePath(AttachmentsPath* path) RETAIL(FUN_001957d8);
    s32 AttachedInstances(AttachmentsPath* path, InstanceContext** out, s32 most) RETAIL(FUN_00195870);

    void* AttachmentsOf(InstanceContext* instance) RETAIL(FUN_001975b0);
    u32 LinkInstance(void* attachments, InstanceContext* instance, u32 flag) RETAIL(FUN_00196258);
    s32 IndexOfLinked(void* attachments, InstanceContext* instance) RETAIL(FUN_00195e98);
    void LinkAllOf(void* attachments, void* other) RETAIL(FUN_00196320);
    u32 UnlinkInstance(void* attachments, InstanceContext* instance, u32 unused, u32 update, u32 force) RETAIL(FUN_00196cb0);
    void UnlinkAll(void* attachments) RETAIL(FUN_00196e88);
    InstanceContext* TakeFirstLinked(void* attachments, u32 force) RETAIL(FUN_00196e50);
    void UnlinkSpawned(void* attachments, u32 sleep) RETAIL(FUN_00197348);
    u32 HangOnExitPoint(void* attachments, InstanceContext* holder, InstanceContext* instance, u32 exitPoint, u32 flags,
                        const Matrix4x4* offset, u32 force) RETAIL(FUN_00196408);
    u32 AttachInstance(void* attachments, InstanceContext* holder, InstanceContext* instance, u32 flags,
                       const Matrix4x4* offset) RETAIL(FUN_001969b0);
    void AttachLinkedAgents(void* attachments, InstanceContext* instance, u32 withOffset) RETAIL(FUN_00196b78);
    void AttachLinkedAgentsToSlot(void* attachments, InstanceContext* instance, u32 slot, u32 withOffset) RETAIL(FUN_00196c08);
    u32 AttachSpring(f32 power, f32 damping, f32 length, void* attachments, InstanceContext* instance, const Vector4* target,
                     u32 joint, const Vector4* offset, InstanceContext* end, InstanceContext* focus, u32 focusJoint)
        RETAIL_N32(FUN_001966b0);
    u32 AttachToAiPosition(void* attachments, InstanceContext* instance, AiPosition* position) RETAIL(FUN_00196798);
    u32 HoldOnSpring(f32 strength, f32 stiffness, void* attachments, InstanceContext* holder, InstanceContext* held)
        RETAIL_N32(FUN_001968c0);
    u32 HoldInPlace(f32 strength, f32 stiffness, void* attachments, InstanceContext* held) RETAIL_N32(FUN_00196958);
    InstanceContext* DetachExitPoint(void* attachments, u32 exitPoint, u32 unused, u32 keep) RETAIL(FUN_00196d88);
    InstanceContext* DetachUnslotted(void* attachments) RETAIL(FUN_00196e00);
    void DetachAllSprings(void* attachments) RETAIL(FUN_00197140);
    void ReleaseLinkedInstances(void* attachments, u32 flags) RETAIL(FUN_00197618);
    void SetLastAttachmentMode(void* attachments, u32 mode) RETAIL(FUN_001974c0);
}

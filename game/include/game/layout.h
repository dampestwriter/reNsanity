#pragma once

#include "abi.h"
#include "common.h"
#include "game/math.h"
#include "game/properties.h"
#include "game/resources.h"
#include "game/string.h"
#include "gcc2.h"

class Stream;

struct IdArray
{
    u16* data;
    u32 count;
    u32 capacity;
    u32 growth;
};
CHECK_SIZE(IdArray, 0x10);

struct IdArrayIterator
{
    const GccVTableEntry* vtable;
    IdArray* array;
    s32 index;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00262a50);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_00262a20);
    void First() RETAIL(FUN_00262a80);
    u32 IsDone() RETAIL(FUN_00262a88);
    u16* Current() RETAIL(FUN_00262ac8);
    void Next() RETAIL(FUN_00262ab8);
    void Previous() RETAIL(FUN_00263a68);
    void Last() RETAIL(FUN_00263a78);
    IdArrayIterator* Assign(const IdArrayIterator* other) RETAIL(FUN_00263a90);

    void TriggerIdsDestroy(u32 destroyFlags) RETAIL(FUN_0026aa58);
    void TriggerIdsBaseDestroy(u32 destroyFlags) RETAIL(FUN_0026aa28);
    void TriggerIdsFirst() RETAIL(FUN_0026aa88);
    u32 TriggerIdsIsDone() RETAIL(FUN_0026aa90);
    u16* TriggerIdsCurrent() RETAIL(FUN_0026aad0);
    void TriggerIdsNext() RETAIL(FUN_0026aac0);
    void TriggerIdsPrevious() RETAIL(FUN_0026b8e8);
    void TriggerIdsLast() RETAIL(FUN_0026b8f8);
    u16* TriggerIdsCurrentAgain() RETAIL(FUN_0026b910);
    IdArrayIterator* TriggerIdsAssign(const IdArrayIterator* other) RETAIL(FUN_0026b928);
};
CHECK_SIZE(IdArrayIterator, 0xC);

struct ObjectInstance
{
    Vector4 position;
    TaggedValue rotation[3];
    IdArray instances;
    IdArray positions;
    IdArray paths;
    PropertyList* properties;
    s16 objectId;
    s16 refListIndex;
    s16 spawnScript;
    u8 ownsProperties;
    u8 unused57[0x60 - 0x57];

    static ObjectInstance* ConstructEmpty(ObjectInstance* instance) RETAIL(InitGameInstance_);
    static ObjectInstance* Construct(ObjectInstance* instance, Stream* stream) RETAIL(InitInstance);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025efd8);
    void Read(Stream* stream) RETAIL(ReadInstance);
    void UseProperties(PropertyList* list) RETAIL(CopyInstProps_);
};
CHECK_OFFSET(ObjectInstance, instances, 0x1C);
CHECK_OFFSET(ObjectInstance, properties, 0x4C);
CHECK_OFFSET(ObjectInstance, ownsProperties, 0x56);
CHECK_SIZE(ObjectInstance, 0x60);

struct InstanceTemplate
{
    String name;
    s8 exitPoints;
    s8 reactJoints;
    s16 objectId;
    s8 objectSubType;
    s8 objectType;
    u8 unused12[2];
    IdArray starters;
    PropertyList properties;

    static InstanceTemplate* Construct(InstanceTemplate* instanceTemplate, Stream* stream) RETAIL(FUN_00261b68);
    void Read(Stream* stream) RETAIL(FUN_00263978);
};
CHECK_OFFSET(InstanceTemplate, starters, 0x14);
CHECK_OFFSET(InstanceTemplate, properties, 0x24);
CHECK_SIZE(InstanceTemplate, 0x48);

union TriggerHeader
{
    u32 value;
    struct
    {
        u32 kind : 8;
        u32 onEnter : 1;
        u32 onStay : 1;
        u32 onExit : 1;
        u32 onEnterOnce : 1;
        u32 notPolled : 1;
        u32 unused13 : 19;
    };
};
CHECK_SIZE(TriggerHeader, 4);

class LayoutTrigger
{
public:
    TriggerHeader header;
    u32 activators;
    f32 checkInterval;
    u32 unused0C;
    Vector4 rotation;
    Vector4 position;
    Vector4 scale;
    IdArray instances;
    const GccVTableEntry* vtable;
    u8 unused54[0x60 - 0x54];

    static LayoutTrigger* Construct(LayoutTrigger* trigger) RETAIL(InitTrigger);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0026ee58);
    void Read(Stream* stream) RETAIL(ReadBaseTrigger);
};
CHECK_OFFSET(LayoutTrigger, rotation, 0x10);
CHECK_OFFSET(LayoutTrigger, instances, 0x40);
CHECK_OFFSET(LayoutTrigger, vtable, 0x50);
CHECK_SIZE(LayoutTrigger, 0x60);

class MessageTrigger : public LayoutTrigger
{
public:
    static constexpr u32 TypeId = 0x1813;

    s16 messages[4];
    u8 unused68[0x70 - 0x68];

    void Destroy(u32 destroyFlags) RETAIL(FUN_00209c78);
    void Read(Stream* stream) RETAIL(ReadTrigger);
    u32 ItemType() RETAIL(FUN_00209c68);
};
CHECK_SIZE(MessageTrigger, 0x70);

class CameraTrigger : public LayoutTrigger
{
public:
    static constexpr u32 TypeId = 0x1C00;

    struct MainCamera* camera;
    u8 unused64[0x70 - 0x64];

    void Destroy(u32 destroyFlags) RETAIL(FUN_0027e218);
    void Read(Stream* stream) RETAIL(ReadCamera);
    u32 ItemType() RETAIL(FUN_0027e210);
};
CHECK_SIZE(CameraTrigger, 0x70);

struct SoundBox
{
    Vector4 min;
    Vector4 max;
    Vector4 position;
    Matrix4x4 matrix;
    Matrix4x4 inverse;
    f32 radiusSquared;
    u8 unusedB4[0xC0 - 0xB4];

    static SoundBox* Construct(SoundBox* box, const LayoutTrigger* trigger) RETAIL(FUN_001dd4f0);
    u32 Contains(const Vector4* point) RETAIL(FUN_001e5370);
};
CHECK_OFFSET(SoundBox, inverse, 0x70);
CHECK_SIZE(SoundBox, 0xC0);

struct LayoutPosition
{
    Vector4 position;

    void Read(Stream* stream) RETAIL(FUN_0023c760);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0023c738);
};
CHECK_SIZE(LayoutPosition, 0x10);

class PointList
{
public:
    enum Slot : u32
    {
        DestroySlot = 1,
        ReadSlot = 3,
    };

    static constexpr u32 TypeId = 0x1511;

    s32 count;
    Vector4* points;
    const GccVTableEntry* vtable;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0018ea10);
    void Transform(const Matrix4x4* matrix) RETAIL(FUN_0018eb28);
    void Read(Stream* stream) RETAIL(ReadPathPoints);
    u32 ItemType() RETAIL(FUN_0018e6c8);
};
CHECK_SIZE(PointList, 0xC);

class LayoutPath : public PointList
{
public:
    static constexpr u32 TypeId = 0x1512;

    f32* lengths;
    f32* steps;
    u8 unused14[0xC];
    Vector4 searchPoint;
    Vector4 nearest;
    f32 nearestDistance;
    f32 nearestShare;
    s32 searchSegment;
    u32 unused4C;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0018e758);
    void Read(Stream* stream) RETAIL(ReadPath);
    u32 ItemType() RETAIL(FUN_0018e750);
};
CHECK_OFFSET(LayoutPath, searchPoint, 0x20);
CHECK_OFFSET(LayoutPath, nearestDistance, 0x40);
CHECK_OFFSET(LayoutPath, searchSegment, 0x48);
CHECK_SIZE(LayoutPath, 0x50);

struct ContactMessage
{
    Vector4 point;
    u32 hitKinds;
    u8 damage;
    u8 unused15[0x20 - 0x15];

    static ContactMessage* Construct(ContactMessage* message) RETAIL(FUN_0011c1e8);
};
CHECK_SIZE(ContactMessage, 0x20);

enum HitKind : u32
{
    HitExplosion = 1u << 1,
    HitFallingThrough = 1u << 2,
    HitBurning = 1u << 3,
    HitIceteroid = 1u << 4,
    HitProjectile = 1u << 5,
    HitKind6 = 1u << 6,
    HitElectric = 1u << 7,
    HitKind8 = 1u << 8,
    HitGeneric = 1u << 10,
    HitCrush = 1u << 11,
    HitKind12 = 1u << 12,
    HitKind13 = 1u << 13,
    HitKind14 = 1u << 14,
    HitBite = 1u << 15,
    HitSpin = 1u << 16,
    HitKick = 1u << 17,
    HitKind18 = 1u << 18,
    HitHeavy = 1u << 19,
    HitKind21 = 1u << 21,
    HitKind22 = 1u << 22,
    HitSinking = 1u << 23,
    HitKneeDrop = 1u << 24,
    HitWater = 1u << 25,
};

union SurfaceFlags
{
    enum Mask : u32
    {
        SolidToPlayerProbes = 0x10,
        BlocksCamera = 0x20,
        SolidToObjects = 0x40,
        BlocksLineOfSight = 0x80,
        SolidToPlayer = 0x100000,
    };

    u32 value;
    struct
    {
        u32 unused0 : 4;
        u32 solidToPlayerProbes : 1;
        u32 blocksCamera : 1;
        u32 solidToObjects : 1;
        u32 blocksLineOfSight : 1;
        u32 sendsContactMessageToObjects : 1;
        u32 sendsContactMessageToPlayer : 1;
        u32 sticky : 1;
        u32 soft : 1;
        u32 unused12 : 8;
        u32 solidToPlayer : 1;
        u32 unused21 : 11;
    };
};
CHECK_SIZE(SurfaceFlags, 4);

constexpr u16 NoSurfaceId = 0xFFFF;

enum SurfaceId : u16
{
    SurfaceSlippyMetal = 7,
    SurfaceWood = 8,
    SurfaceMetal = 9,
    SurfaceSand = 10,
    SurfaceWater = 12,
    SurfaceIce = 17,
};

struct CollisionSurface
{
    static constexpr u32 PhysicsParameters = 10;
    static constexpr u32 VolumeScales = 5;

    u32 header;
    s32 id;
    SurfaceFlags flags;
    f32 acceleration;
    f32 friction;
    f32 restitution;
    f32 rollFriction;
    f32 spinFriction;
    f32 downhillPull;
    f32 steepNormalY;
    u8 unused28[0x30 - 0x28];
    Vector4 flow;
    ContactMessage contact;
    u16 surfaceId;
    u16 impactSound;
    u16 hardImpactSound;
    u16 scrapeSound;
    u16 stepSound1;
    u16 stepSound2;
    u16 landSound;
    u16 impactParticles;
    u16 hardImpactParticles;
    u16 stepParticles;
    f32 volumeScales[VolumeScales];
    u8 unused88[0x90 - 0x88];

    void Read(Stream* stream) RETAIL(ReadCollisionSurface);
};
CHECK_OFFSET(CollisionSurface, contact, 0x40);
CHECK_OFFSET(CollisionSurface, surfaceId, 0x60);
CHECK_OFFSET(CollisionSurface, volumeScales, 0x74);
CHECK_SIZE(CollisionSurface, 0x90);

struct SurfaceTable
{
    CollisionSurface surfaces[128];
    u32 count;

    void Add(const CollisionSurface* surface) RETAIL(CopySurfaceIntoTable);
};
CHECK_OFFSET(SurfaceTable, count, 0x4800);

extern "C"
{
    extern SurfaceTable g_CollisionSurfaces RETAIL(G_CollisionSurfaces);
    void SetUndefinedId(u16* id) RETAIL(SetUndefinedID_);
    void ReadNewedIds(IdArray* ids, Stream* stream) RETAIL(FUN_00263c18);
    extern const GccVTableEntry g_LayoutTriggerVTable[] RETAIL(D_00304BA0);
    extern const GccVTableEntry g_MessageTriggerVTable[] RETAIL(GameTrigger_Methods);
    extern const GccVTableEntry g_CameraTriggerVTable[] RETAIL(GameCamera_Methods);
    extern const GccVTableEntry g_PointListVTable[] RETAIL(D_002F5C90);
    extern const GccVTableEntry g_LayoutPathVTable[] RETAIL(D_002F5C28);
    f32 NearestPointOnPath(LayoutPath* path, const Vector4* position, Vector4* nearest) RETAIL(FUN_0018e840);
    void PathDirectionAt(f32 along, LayoutPath* path, Vector4* direction) RETAIL_N32(FUN_00189550);
    void PathDifferencesStep(const LayoutPath* path, Vector4* differences) RETAIL(FUN_0018e920);
    void PathDirectionIn(f32 into, const LayoutPath* path, Vector4* direction, s32 segment) RETAIL_N32(FUN_0018ea78);
    void PathTangentIn(f32 into, const LayoutPath* path, Vector4* tangent, s32 segment) RETAIL_N32(FUN_00189c18);
}

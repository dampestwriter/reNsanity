#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/math.h"

class Stream;
struct SceneryCell;
struct SphereVolume;
struct CapsuleVolume;

enum VolumeType : u32
{
    VolumeTypeBox = 0x1601,
    VolumeTypeSphere = 0x1604,
    VolumeTypeCapsule = 0x1606,
    VolumeTypeBySphere = 0x1608,
};

enum SegmentMode : s32
{
    SegmentLine = 0,
    SegmentRay = 1,
    SegmentBounded = 2,
};

struct alignas(16) VolumeContact
{
    enum Kind : u32
    {
        BoxFace = 1,
        BetweenSpheres = 2,
    };

    Vector4 normal;
    u32 kind;
};
CHECK_OFFSET(VolumeContact, kind, 0x10);

struct alignas(16) Volume
{
    enum Placement : s32
    {
        Apart = 0,
        Inside = 1,
        Partly = 2,
        Untested = -1,
    };

    Vector4 sphere;
    const GccVTableEntry* vtable;

    void Destroy(u32 flags) RETAIL(FUN_001ff1e8);
    Volume* Clone() RETAIL(FUN_001ff218);
    void Bounds(Vector4* min, Vector4* max) RETAIL(FUN_002011b8);
    void Read(Stream* stream) RETAIL(FUN_00201228);
    void None16() RETAIL(FUN_001ff230);
};
CHECK_OFFSET(Volume, vtable, 0x10);
CHECK_SIZE(Volume, 0x20);

struct alignas(16) BoundingVolume : Volume
{
    Vector4 min;
    Vector4 max;
    Vector4 halfSize;

    void SetBox(const Vector4* low, const Vector4* high) RETAIL(FUN_001f6ad8);

    void Destroy(u32 flags) RETAIL(FUN_001ff248);
    BoundingVolume* Clone() RETAIL(FUN_001ff2f8);
    void Bounds(Vector4* low, Vector4* high) RETAIL(FUN_001ff4c0);
    u32 TestPoint(const Vector4* point) RETAIL(FUN_001f6c00);
    u32 TestSphere(f32 radius, const Vector4* centre) RETAIL_N32(FUN_001ff288);
    u32 TestSegment(const Vector4* segment, s32 mode) RETAIL(FUN_001ff610);
    u32 SegmentCrossing(const Vector4* segment, s32 mode, f32* share) RETAIL(FUN_001ff638);
    u32 SegmentFirstInside(const Vector4* segment, s32 mode, f32* share) RETAIL(FUN_001ff668);
    u32 None9() RETAIL(FUN_001ff5b8);
    s32 TestVolume(Volume* other) RETAIL(FUN_001f6da0);
    Volume* TransformedCopy(const Matrix4x4* matrix) RETAIL(FUN_001ff998);
    u32 TransformInto(const Matrix4x4* matrix, Volume* other) RETAIL(FUN_001ff9a0);
    u32 Contact(Volume* other, VolumeContact* contact) RETAIL(FUN_001ff2e0);
    u32 Type() RETAIL(FUN_001ff2e8);
    void Read(Stream* stream) RETAIL(FUN_001ff908);
    u32 TestSphereInBox(f32 radius, const Vector4* centre, const Vector4* low, const Vector4* high) RETAIL_N32(FUN_001ff4d8);
    u32 None18() RETAIL(FUN_001ff6a8);
    u32 None19() RETAIL(FUN_001ff6b0);

    u32 SegmentInBox(const Vector4* low, const Vector4* high, const Vector4* segment) RETAIL(FUN_001f70f8);
    u32 SegmentCrossingBox(const Vector4* low, const Vector4* high, const Vector4* segment, s32 mode, f32* share)
        RETAIL(FUN_001ff698);
    u32 SegmentFirstInsideBox(const Vector4* low, const Vector4* high, const Vector4* segment, s32 mode, f32* share)
        RETAIL(FUN_001ff6a0);
    f32 FaceDistanceSquared(const Vector4* point, const Vector4* low, const Vector4* high) RETAIL(FUN_001f73d8);
    u32 TestBox(const BoundingVolume* other) RETAIL(FUN_001f6fc0);
    u32 TestSphereVolume(const SphereVolume* other) RETAIL(FUN_001ff5d0);
    u32 TestCapsule(const CapsuleVolume* other) RETAIL(FUN_001f6ed8);
    void TransformIntoBySphere(const Matrix4x4* matrix, Volume* other) RETAIL(FUN_001ffa80);
};
CHECK_OFFSET(BoundingVolume, min, 0x20);
CHECK_OFFSET(BoundingVolume, halfSize, 0x40);
CHECK_SIZE(BoundingVolume, 0x50);

struct alignas(16) SphereVolume : Volume
{
    f32 radiusSquared;

    static SphereVolume* Construct(SphereVolume* volume, const Vector4* centre, f32 radius) RETAIL_N32(FUN_00200148);
    void Destroy(u32 flags) RETAIL(FUN_00200180);
    SphereVolume* Clone() RETAIL(FUN_001ff360);
    u32 TestPoint(const Vector4* point) RETAIL(FUN_002001b0);
    u32 TestSphere(f32 radius, const Vector4* centre) RETAIL_N32(FUN_00200220);
    u32 TestSegment(const Vector4* segment, s32 mode) RETAIL(FUN_001fa9d0);
    u32 SegmentCrossing(const Vector4* segment, s32 mode, f32* share) RETAIL(FUN_001fabc8);
    u32 SegmentFirstInside(const Vector4* segment, s32 mode, f32* share) RETAIL(FUN_002004b0);
    u32 None9() RETAIL(FUN_002002b8);
    s32 TestVolume(Volume* other) RETAIL(FUN_001fa770);
    SphereVolume* TransformedCopy(const Matrix4x4* matrix) RETAIL(FUN_002002c0);
    u32 TransformInto(const Matrix4x4* matrix, Volume* other) RETAIL(FUN_00200340);
    u32 Contact(Volume* other, VolumeContact* contact) RETAIL(FUN_001fa888);
    u32 Type() RETAIL(FUN_001ff358);

    u32 TestSphereVolume(const SphereVolume* other) RETAIL(FUN_00200420);
};
CHECK_OFFSET(SphereVolume, radiusSquared, 0x20);
CHECK_SIZE(SphereVolume, 0x30);

struct alignas(16) CapsuleVolume : Volume
{
    f32 radius;
    f32 radiusSquared;
    f32 halfLength;
    Vector4 start;
    Vector4 end;

    static CapsuleVolume* Construct(CapsuleVolume* capsule, f32 boundingRadius, const Matrix4x4* matrix, const Vector4* start,
                                    const Vector4* end) RETAIL_N32(FUN_001f8390);
    static CapsuleVolume* ConstructCopy(CapsuleVolume* capsule, const CapsuleVolume* other) RETAIL(FUN_001ffa88);
    void Destroy(u32 flags) RETAIL(FUN_001ffae8);
    CapsuleVolume* Clone() RETAIL(FUN_001ff3c8);
    u32 TestPoint(const Vector4* point) RETAIL(FUN_001ffb18);
    u32 TestSphere(f32 sphereRadius, const Vector4* centre) RETAIL_N32(FUN_001ffbd0);
    u32 TestSegment(const Vector4* segment, s32 mode) RETAIL(FUN_001ffcb8);
    u32 SegmentCrossing(const Vector4* segment, s32 mode, f32* share) RETAIL(FUN_001ffcc0);
    u32 SegmentFirstInside(const Vector4* segment, s32 mode, f32* share) RETAIL(FUN_001ffcc8);
    u32 None9() RETAIL(FUN_001ffcd0);
    s32 TestVolume(Volume* other) RETAIL(FUN_001f8488);
    CapsuleVolume* TransformedCopy(const Matrix4x4* matrix) RETAIL(FUN_001ffcd8);
    u32 TransformInto(const Matrix4x4* matrix, Volume* other) RETAIL(FUN_001f85d0);
    u32 Contact(Volume* other, VolumeContact* contact) RETAIL(FUN_001f8a90);
    u32 Type() RETAIL(FUN_001ff3c0);

    u32 TestCapsule(const CapsuleVolume* other) RETAIL(FUN_001f8708);
    u32 TouchesCapsule(const CapsuleVolume* other) RETAIL(FUN_001f8910);
    u32 TouchesSphere(const Vector4* centre, f32 sphereRadius) const RETAIL_N32(FUN_001ffd58);
    u32 TestSphereVolume(const SphereVolume* other) RETAIL(FUN_001ffd28);
    u32 TestBox(const BoundingVolume* other) RETAIL(FUN_001ffe00);
};
CHECK_OFFSET(CapsuleVolume, radius, 0x20);
CHECK_OFFSET(CapsuleVolume, halfLength, 0x28);
CHECK_OFFSET(CapsuleVolume, start, 0x30);
CHECK_SIZE(CapsuleVolume, 0x50);

struct ListIterator
{
    const GccVTableEntry* vtable;
    void* list;
    void* node;

    void BaseDestroy(u32 flags) RETAIL(FUN_001ff418);
};
CHECK_SIZE(ListIterator, 0xC);

extern "C"
{
    extern const GccVTableEntry g_VolumeVTable[] RETAIL(D_002FC700);
    extern const GccVTableEntry g_BoxVolumeVTable[] RETAIL(D_002FC658);
    extern const GccVTableEntry g_SphereVolumeVTable[] RETAIL(D_002FC5C8);
    extern const GccVTableEntry g_CapsuleVolumeVTable[] RETAIL(D_002FC538);

    void BoxFacePlane(const BoundingVolume* box, const Vector4* point, Vector4* plane) RETAIL(FUN_001f68d8);
    u32 VolumeTouchesBox(BoundingVolume* volume, const Box* box) RETAIL(FUN_001f7458);

    f32 SegmentBoxDistanceSquared(const BoundingVolume* box, const Vector4* segment, f32* share, Vector4* nearest)
        RETAIL(FUN_001ff6d0);
    f32 LocalSegmentBoxDistanceSquared(const BoundingVolume* box, const Vector4* segment, f32* share, Vector4* nearest)
        RETAIL(FUN_001ff790);
    f32 PointBoxDistanceSquared(const BoundingVolume* box, const Vector4* point, Vector4* nearest) RETAIL(FUN_001ff868);
    f32 LineBoxDistanceSquared(const BoundingVolume* box, const Vector4* line, f32* share, Vector4* nearest) RETAIL(FUN_001f7510);
    void LineThroughBoxFace(const BoundingVolume* box, s32 i0, s32 i1, s32 i2, Vector4* point, const Vector4* direction,
                            const Vector4* pointLessExtents, f32* share, f32* squared) RETAIL(FUN_001f7778);
    void LineBoxNoZeros(const BoundingVolume* box, Vector4* point, const Vector4* direction, f32* share, f32* squared)
        RETAIL(FUN_001f7d98);
    void LineBoxOneZero(const BoundingVolume* box, s32 i0, s32 i1, s32 i2, Vector4* point, const Vector4* direction, f32* share,
                        f32* squared) RETAIL(FUN_001f7ec8);
    void LineBoxTwoZeros(const BoundingVolume* box, s32 i0, s32 i1, s32 i2, Vector4* point, const Vector4* direction, f32* share,
                         f32* squared) RETAIL(FUN_001f8100);
    void LineBoxThreeZeros(const BoundingVolume* box, Vector4* point, f32* squared) RETAIL(FUN_001f8248);

    u32 VolumeHoldsCell(SceneryCell* cell, BoundingVolume* volume) RETAIL(FUN_001fa640);
}

inline void SetBoundingVolume(BoundingVolume* volume, const Vector4* min, const Vector4* max)
{
    volume->SetBox(min, max);
}

inline void ReadBoxVolume(BoundingVolume* volume, Stream* stream)
{
    volume->Read(stream);
}

#pragma once

#include "abi.h"
#include "common.h"
#include "game/math.h"

struct ObjectPlace;

extern "C"
{
    void GetRotationVec(Vector4* rotation, const Matrix4x4* matrix) RETAIL(GetRotationVec_);
    u32 TurnPlace(ObjectPlace* place, const Vector4* rotation) RETAIL(Rotate);
    u32 TurnPlaceAboutX(ObjectPlace* place, const s32* angle) RETAIL(FUN_0019af18);
    u32 TurnPlaceAboutY(ObjectPlace* place, const s32* angle) RETAIL(FUN_0019afd0);
    u32 TurnPlaceAboutZ(ObjectPlace* place, const s32* angle) RETAIL(FUN_0019b088);
    u32 MovePlaceLocally(ObjectPlace* place, const Vector4* offset) RETAIL(FUN_0019abc0);
    void SyncPlacePosition(ObjectPlace* place) RETAIL(FUN_0019ab68);
    u32 ResetObjectPlace(ObjectPlace* place) RETAIL(FUN_0019a370);
    u32 SetPlaceMatrix(ObjectPlace* place, const Matrix4x4* matrix) RETAIL(FUN_0018b6d0);
    ObjectPlace* ConstructObjectPlace(ObjectPlace* place) RETAIL(ConstructTransGeoPoint);
    ObjectPlace* CopyObjectPlace(ObjectPlace* place, const ObjectPlace* other) RETAIL(FUN_0018b660);
    ObjectPlace* AssignObjectPlace(ObjectPlace* place, const ObjectPlace* other) RETAIL(FUN_0018b698);
    void RotateAndTranslate(ObjectPlace* place) RETAIL(RotateAndTranslate);
}

union PlaceBits
{
    u64 value;
    struct
    {
        u64 moved : 1;
        u64 turned : 1;
        u64 matrixMoved : 1;
        u64 matrixTurned : 1;
        u64 unused4 : 60;
    };

    enum Mask : u64
    {
        Moved = 0x1,
        Turned = 0x2,
        MatrixMoved = 0x4,
        MatrixTurned = 0x8,
    };
};
CHECK_SIZE(PlaceBits, 8);

struct alignas(16) ObjectPlace
{
    Matrix4x4 matrix;
    Vector4 position;
    Vector4 rotation;
    PlaceBits bits;

    void MarkMoved()
    {
        bits.value = (bits.value | PlaceBits::Moved) & ~u64{PlaceBits::MatrixMoved};
    }

    void MarkTurned()
    {
        bits.value = (bits.value | PlaceBits::Turned) & ~u64{PlaceBits::MatrixTurned};
    }

    void MarkPositionSynced()
    {
        bits.value &= ~u64{PlaceBits::Moved} & ~u64{PlaceBits::MatrixMoved};
    }

    void MarkRotationSynced()
    {
        bits.value &= ~u64{PlaceBits::Turned} & ~u64{PlaceBits::MatrixTurned};
    }

    void SyncPosition()
    {
        if ((bits.value & PlaceBits::MatrixMoved) != 0)
        {
            position.x = matrix.m[3][0];
            position.w = matrix.m[3][3];
            position.y = matrix.m[3][1];
            position.z = matrix.m[3][2];
            MarkPositionSynced();
        }
    }

    void SyncRotation()
    {
        if ((bits.value & PlaceBits::MatrixTurned) != 0)
        {
            GetRotationVec(&rotation, &matrix);
            MarkRotationSynced();
        }
    }

    bool MoveTo(const Vector4* to)
    {
        if (to->x == position.x && to->y == position.y && to->z == position.z)
        {
            return false;
        }

        MarkMoved();
        position = *to;
        return true;
    }

    bool TurnTo(const Vector4* to)
    {
        if (to->x == rotation.x && to->y == rotation.y && to->z == rotation.z && to->w == rotation.w)
        {
            return false;
        }

        MarkTurned();
        rotation.x = to->x;
        rotation.y = to->y;
        rotation.z = to->z;
        rotation.w = to->w;
        return true;
    }

    bool MoveBy(const Vector4* move)
    {
        if (__builtin_fabsf(move->x) <= Epsilon && __builtin_fabsf(move->y) <= Epsilon && __builtin_fabsf(move->z) <= Epsilon)
        {
            return false;
        }

        SyncPosition();
        MarkMoved();
        position.x = position.x + move->x;
        position.y = position.y + move->y;
        position.z = position.z + move->z;
        return true;
    }
};
CHECK_OFFSET(ObjectPlace, bits, 0x60);
CHECK_SIZE(ObjectPlace, 0x70);

#pragma once

#include "abi.h"
#include "common.h"

struct alignas(16) Vector4
{
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};
CHECK_SIZE(Vector4, 0x10);

struct Vector2
{
    f32 x;
    f32 y;
};
CHECK_SIZE(Vector2, 8);

struct alignas(16) Matrix4x4
{
    f32 m[4][4];
};
CHECK_SIZE(Matrix4x4, 0x40);

union FloatBits
{
    u32 value;
    struct
    {
        u32 mantissa : 23;
        u32 exponent : 8;
        u32 sign : 1;
    };
};
CHECK_SIZE(FloatBits, 4);
constexpr u32 FloatExponentBias = 127;

constexpr f32 LengthEpsilon = 0x1.5798ecp-29f;
constexpr f32 Epsilon = 0x1.a36e2ep-15f;
constexpr f32 InverseEpsilon = 0x1.b7cdfep-34f;
constexpr f32 Infinite = 0x1.93e594p+99f;
constexpr f32 Pi = 0x1.921fb6p+1f;
constexpr f32 TwoPi = 0x1.921fb6p+2f;
constexpr f32 HalfPi = 0x1.921fb6p+0f;
constexpr f32 QuarterPi = 0x1.921fb6p-1f;
constexpr f32 InversePi = 0x1.45f306p-2f;
constexpr s32 QuarterTurnAngle = 0x4000;
constexpr s32 HalfTurnAngle = 0x8000;
constexpr s32 FullTurnAngle = 0x10000;
constexpr f32 AngleToRadians = 0x1.921fb6p-14f;
constexpr f32 RadiansToAngle = 0x1.45f306p+13f;
constexpr f32 DegreesToAngle = 0x1.6c16c2p+7f;
constexpr f32 DegreesToRadians = 0x1.1df46cp-6f;

extern "C"
{
    s32* SignedAngleAbout(s32* angle, const Vector4* from, const Vector4* to, u32 axis) RETAIL(FUN_00188670);
    s32* SignedAngleAboutY(s32* angle, const Vector4* from, const Vector4* to) RETAIL(FUN_0018e560);
    f32 SegmentPointDistanceSquared(const Vector4* segment, const Vector4* point) RETAIL(FUN_00184ad0);
    f32 PointSegmentDistanceSquared(const Vector4* segment, const Vector4* point) RETAIL(FUN_00184c60);
    f32 NearestSegmentPoint(const Vector4* segment, const Vector4* point, Vector4* nearest) RETAIL(FUN_00184df8);
    f32 SegmentsDistanceSquared(const Vector4* first, const Vector4* second, f32* firstShare, f32* secondShare)
        RETAIL(FUN_00185088);
}

enum AngleUnit : u32
{
    AngleRadians = 0,
    AngleDegrees = 1,
    AngleTurns = 2,
};

inline f32 Kept(f32 value)
{
    asm("" : "+f"(value));
    return value;
}

constexpr u32 PositionRow = 3;
inline constexpr s32 NextAxis[3] = {1, 2, 0};

inline const Vector4* RowOf(const Matrix4x4* matrix, u32 row)
{
    return reinterpret_cast<const Vector4*>(matrix->m[row]);
}

inline Vector4* RowOf(Matrix4x4* matrix, u32 row)
{
    return reinterpret_cast<Vector4*>(matrix->m[row]);
}

inline f32 ArcCosineOfPositive(f32 value)
{
    constexpr f32 A3 = -0x1.32dc6p-6f;
    constexpr f32 A2 = 0x1.302c4ep-4f;
    constexpr f32 A1 = 0x1.b26908p-3f;
    constexpr f32 A0 = 0x1.921b48p+0f;
    return ((value * A3 + A2) * value - A1) * value + A0;
}

inline s32 WrapAngle(s32 angle)
{
    return static_cast<s32>(((static_cast<u32>(angle) + HalfTurnAngle) & (FullTurnAngle - 1)) - HalfTurnAngle);
}

enum PlaneSideResult : u32
{
    InFrontOfPlane = 1,
    OnPlane = 2,
    BehindPlane = 3,
};

struct Box
{
    Vector4 min;
    Vector4 max;

    u32 Contains(const Vector4* point) const RETAIL(FUN_001f8f00);
};
CHECK_SIZE(Box, 0x20);

struct Vector2Curve
{
    u32 count;
    Vector2* points;
};

struct Vector4Curve
{
    u32 count;
    Vector4* points;
};

extern "C"
{
    extern const Matrix4x4 g_IdentityMatrix RETAIL(D_002EA0A0);
    extern s32 g_RandomSeed RETAIL(D_0030A458);

    void MatrixIdentity(Matrix4x4* matrix) RETAIL(FUN_002c6890);
    Vector2* CopyVector2(Vector2* out, const Vector2* vector) RETAIL(FUN_00164ca8);
    void MatrixRotateX(Matrix4x4* matrix, s32 angle);
    void MatrixRotateY(Matrix4x4* matrix, s32 angle);
    void MatrixRotateZ(Matrix4x4* matrix, s32 angle);

    s32 RandomNext(s32* seed) RETAIL(FUN_002c6b58);
    f32 RandomFloat01(u64* state);

    void SinCos16(s32 angle, f32* out);
    void SinCosRadians(f32 radians, f32* out);
    f32 Sin16(s32 angle);
    f32 Cos16(s32 angle);
    void SinCos16Pair(s32 first, s32 second, f32* out);

    void AngleFrom(s32* angle, f32 value, u32 unit) RETAIL_N32(FUN_0011bf10);
    s32* DivideAngle(s32* angle, f32 divisor) RETAIL_N32(FUN_0011bf78);
    s32* MultiplyAngle(s32* angle, f32 scale) RETAIL_N32(FUN_0015de00);
    s32* AddRadiansToAngle(s32* angle, f32 radians) RETAIL_N32(FUN_0015ddd0);

    void GetRotationXYZ(Vector4* rotation, const s32* x, const s32* y, const s32* z) RETAIL(GetRotationXYZ);
    void GetRotationXY(Vector4* rotation, const s32* x, const s32* y) RETAIL(GetRotationXY);
    void GetRotationXZ(Vector4* rotation, const s32* x, const s32* z) RETAIL(GetRotationXZ);
    void GetRotationYZ(Vector4* rotation, const s32* y, const s32* z) RETAIL(GetRotationYZ);
    void MultiplyRotations(Vector4* out, const Vector4* a, const Vector4* b) RETAIL(RotateVecByVec);
    void RotationFromPitch(Vector4* rotation, const s32* pitch) RETAIL(FUN_0018dd20);
    void RotationFromYaw(Vector4* rotation, const s32* yaw) RETAIL(FUN_0018ddb0);
    void RotationFromRoll(Vector4* rotation, const s32* roll) RETAIL(FUN_0018de40);
    void RotationAboutAxis(Vector4* rotation, const Vector4* axis, const s32* angle, u32 unitAxis) RETAIL(FUN_0018df28);
    void AxisAngleOfRotation(Vector4* rotation, Vector4* axis, s32* angle, u32 normalized) RETAIL(FUN_001872e0);
    void HalfAngleSinCos(f32* sine, f32* cosine) RETAIL(FUN_0018cc18);
    void TurnToward(f32 share, Vector4* out, const Vector4* from, const Vector4* to) RETAIL_N32(FUN_00188a90);
    void AxesAround(const Vector4* direction, Vector4* side, Vector4* up) RETAIL(FUN_00188160);
    void YawOfDirection(s32* yaw, const Vector4* direction) RETAIL(FUN_0018cfc0);
    void AngleBetweenRotations(s32* angle, Vector4* a, Vector4* b) RETAIL(FUN_001876c8);
    void RotateByQuaternion(Vector4* rotation, const Vector4* vector, Vector4* out, u32 normalized) RETAIL(FUN_00187528);
    void AnglesOfRotation(const Vector4* rotation, s32* x, s32* y, s32* z) RETAIL(FUN_0018ded0);
    void SnapToYaw(Vector4* rotation, f32 step) RETAIL_N32(FUN_00187c48);
    s32* AngleBetweenDirections(s32* angle, const Vector4* from, const Vector4* to) RETAIL(FUN_00188358);
    void TurnBySineCosine(f32 sine, f32 cosine, Vector4* vector, const Vector4* axis, u32 unitAxis) RETAIL_N32(FUN_00188950);
    void TurnAboutAxis(Vector4* vector, const Vector4* axis, const s32* angle, u32 unitAxis) RETAIL(FUN_0018e590);
    void SlerpRotations(f32 t, Vector4* out, const Vector4* from, const Vector4* to) RETAIL_N32(FUN_00187890);
    u32 SameRotation(const Vector4* rotation, const Vector4* other, f32 tolerance) RETAIL_N32(FUN_00186930);
    void MatrixFromRotation(Matrix4x4* matrix, const Vector4* rotation) RETAIL(Rotate_);
    void MatrixAboutAxis(f32 sine, f32 cosine, Matrix4x4* matrix, const Vector4* axis, u32 unitAxis) RETAIL_N32(FUN_001857e8);
    void AxisAngleMatrix(Matrix4x4* matrix, const Vector4* axis, const s32* angle, u32 unitAxis) RETAIL(FUN_0018d638);
    void MatrixBetween(Matrix4x4* matrix, const Vector4* from, const Vector4* to) RETAIL(FUN_00185c10);
    void RotationBetween(Vector4* rotation, const Vector4* from, const Vector4* to) RETAIL(FUN_00187d78);
    void LookAtMatrix(Matrix4x4* matrix, const Vector4* eye, const Vector4* target, const Vector4* up) RETAIL(FUN_00185df8);
    void MatrixFacing(Matrix4x4* matrix, const Vector4* direction) RETAIL(FUN_001861d0);
    void BasisAround(Matrix4x4* matrix, const Vector4* axis, s32 row) RETAIL(FUN_00186398);
    void LookAlong(Matrix4x4* matrix, const Vector4* direction, const Vector4* up) RETAIL(FUN_001860b0);
    f32 ClampFloat(f32 value, f32 low, f32 high) RETAIL(ClampFloat);
    void MathsDebugStub() RETAIL(UnkDebugFunction3);
    void CosSin16(const s32* angle, f32* cosine, f32* sine) RETAIL(FUN_0018c0a8);
    f32 SinOfAngle(const s32* angle) RETAIL(FUN_0018c050);
    f32 CosOfAngle(const s32* angle) RETAIL(FUN_0018c078);
    f32 TanOfAngle(const s32* angle) RETAIL(FUN_0018c0f8);
    void MatrixRotationZ(Matrix4x4* matrix, const s32* angle) RETAIL(FUN_0018c428);
    void MatrixScaleRows(Matrix4x4* matrix, const Vector4* scale) RETAIL(FUN_001844d8);
    void MatrixScaleColumns(Matrix4x4* matrix, const Vector4* scale) RETAIL(FUN_00184570);
    void SampleVector2Curve(const Vector2Curve* curve, f32 t, Vector2* out) RETAIL_N32(FUN_0017c668);
    void SampleVector4Curve(const Vector4Curve* curve, f32 t, Vector4* out) RETAIL_N32(FUN_001ac110);
    Vector4* CopyVector4(Vector4* out, const Vector4* vector) RETAIL(FUN_0018e080);

    s32 GetRand();
    f32 GetRandFloat();
    f32 RandomSigned() RETAIL(FUN_0018c880);
    f32 RandomSignedTimes(f32 range) RETAIL(GetRandFloat_);

    s32 NextPowerOfTwo(s32 value) RETAIL(FUN_002c6d70);

    void TransformPoint(Vector4* out, const Vector4* point, const Matrix4x4* matrix);
    void TransformVector(Vector4* out, const Vector4* vector, const Matrix4x4* matrix);
    void RotateVectorY(Vector4* out, const Vector4* vector, s32 angle);
    void RotateVectorZ(Vector4* out, const Vector4* vector, s32 angle);
    void ScaleVector(Vector4* out, const Vector4* vector, f32 scale) RETAIL_N32(FUN_002c6fb0);
    f32 SquaredDistance(const Vector4* a, const Vector4* b) RETAIL(FUN_0018f388);
    f32 DotProduct(const Vector4* a, const Vector4* b) RETAIL(FUN_001a0058);
    f32 InverseLength(const Vector4* vector, f32 epsilon) RETAIL_N32(RSQRT);
    void SubtractVectors(Vector4* out, const Vector4* from, const Vector4* vector) RETAIL(FUN_002c6fd8);
    f32 InverseLength4(f32 fallback, f32 epsilon, const Vector4* vector) RETAIL_N32(FUN_0011c028);
    Vector4* PlaneThrough(Vector4* plane, const Vector4* normal, const Vector4* point) RETAIL(FUN_0018d8c0);
    void PlaneFromTriangle(Vector4* plane, const Vector4* first, const Vector4* second, const Vector4* third);
    u32 PerpendicularOf(const Vector4* vector, Vector4* out) RETAIL(FUN_0018e1d0);
    u32 PlaneSide(f32 epsilon, const Vector4* plane, const Vector4* point) RETAIL_N32(FUN_0018d9d0);
    void ProjectOntoPlane(const Vector4* plane, const Vector4* point, Vector4* out) RETAIL(FUN_0018db90);
    void TransformPlane(const Vector4* plane, const Matrix4x4* matrix, Vector4* out) RETAIL(FUN_0018daa0);
    void MatrixFromRows(Matrix4x4* matrix, const Vector4* x, const Vector4* y, const Vector4* z, const Vector4* w) RETAIL(FUN_0018c1c0);
    s32* AngleOfCosine(f32 cosine, s32* angle) RETAIL_N32(FUN_0018bec8);
    s32* AngleOfSine(f32 sine, s32* angle) RETAIL_N32(ArcSin16);
    void MatrixFromColumns(Matrix4x4* matrix, const Vector4* x, const Vector4* y, const Vector4* z, const Vector4* w)
        RETAIL(FUN_0018c1e8);
    void MatrixAboutX(Matrix4x4* matrix, const s32* angle) RETAIL(FUN_0018c278);
    void MatrixAboutY(Matrix4x4* matrix, const s32* angle) RETAIL(FUN_0018c350);
    void MatrixFromPitchYaw(Matrix4x4* matrix, const s32* pitch, const s32* yaw) RETAIL(FUN_00183260);
    void MatrixFromPitchRoll(Matrix4x4* matrix, const s32* pitch, const s32* roll) RETAIL(FUN_001834d0);
    void MatrixFromYawRoll(Matrix4x4* matrix, const s32* yaw, const s32* roll) RETAIL(FUN_00183740);
    void MatrixFromAngles(Matrix4x4* matrix, const s32* x, const s32* y, const s32* z) RETAIL(FUN_001839b0);
    void TurnAboutY(const Matrix4x4* matrix, const Vector4* vector, Vector4* out) RETAIL(FUN_0018c650);
    void MoveAlongAxes(Matrix4x4* matrix, const Vector4* move) RETAIL(FUN_0018c6d8);
    void AddMatrixPosition(const Matrix4x4* matrix, const Vector4* vector, Vector4* out) RETAIL(FUN_0018c740);
    s32 RandomInt() RETAIL(FUN_0018c788);
    s32 RandomBelow(s32 count) RETAIL(GetRandom);
    s32 RandomFrom(s32 low, s32 count) RETAIL(GetRandRange);
    f32 RandomBelowFloat(f32 range) RETAIL(FUN_0018c910);
    f32 RandomFromFloat(f32 low, f32 range) RETAIL(FUN_0018c950);
    f32 RandomAround(f32 centre, f32 range) RETAIL(FUN_0018c9a0);
    s32 SolveQuadratic(f32* roots, f32 a, f32 b, f32 c) RETAIL_N32(FUN_0018ca78);
    f32 PowerOf(f32 base, s32 exponent) RETAIL_N32(FUN_0018cb38);
    f32 PositivePart(f32 value, f32 scale) RETAIL(FUN_0018cbc8);
    void NormalizePair(f32* x, f32* y, f32 tolerance) RETAIL_N32(FUN_0018ccd8);
    void TurnPair(f32* x, f32* y, f32 cosine, f32 sine, f32 tolerance) RETAIL_N32(FUN_0018ce00);
    f32 OverlappingRangesSpan(f32 firstLow, f32 firstHigh, f32 secondLow, f32 secondHigh) RETAIL(FUN_0018cdb8);
    void PitchOfDirection(s32* pitch, const Vector4* direction) RETAIL(FUN_0018d028);
    s32* SignedAngleAboutX(s32* angle, const Vector4* from, const Vector4* to) RETAIL(FUN_0018e530);
    f32 HalfLifeShare(f32 halfLife, f32 seconds) RETAIL(FUN_0018d090);
    void LinePointAt(f32 along, const Vector4* line, Vector4* out) RETAIL_N32(FUN_0018d0d8);
    f32 LineDotDifference(const Vector4* line, const Vector4* point) RETAIL(FUN_0018d198);
    u32 LineAtLeast(const Vector4* line, f32* lengthSquared, f32 length, f32 scale) RETAIL_N32(FUN_0018d1f0);
    s32 TruncateToInt(f32 value) RETAIL(FUN_0018b580);
    f32 LengthSquared(const Vector4* vector) RETAIL(FUN_0018b590);
    s32* AngleOfPoint(s32* angle, f32 y, f32 x) RETAIL_N32(FUN_001830a8);
    void MatrixFromAxes(Matrix4x4* matrix, const Vector4* x, const Vector4* y, const Vector4* z) RETAIL(FUN_0018d3f0);
    void SetMatrixPosition(Matrix4x4* matrix, const Vector4* position) RETAIL(FillPosition);
    void PreMultiply(Matrix4x4* matrix, const Matrix4x4* by) RETAIL(FUN_0018d5b8);
    void MultiplyReversed(const Matrix4x4* a, const Matrix4x4* b, Matrix4x4* out) RETAIL(FUN_0018d608);
    void EulerAnglesOfMatrix(const Matrix4x4* matrix, s32* x, s32* y, s32* z) RETAIL(FUN_00185910);
    void AnglesOfMatrix(const Matrix4x4* matrix, s32* angles) RETAIL(FUN_0018d6c8);
    void TurnMatrix(Matrix4x4* matrix, const Vector4* rotation) RETAIL(FUN_0018d7b0);
    u32 PlaneSideOf(const Vector4* plane, const Vector4* point) RETAIL(FUN_0018d968);
    void PlaneAlongNormal(const Vector4* normal, const Vector4* point, Vector4* plane) RETAIL(FUN_0018da50);
    void TransformPlaneInPlace(Vector4* plane, const Matrix4x4* matrix) RETAIL(FUN_0018db18);
    void ProjectOntoPlaneInPlace(const Vector4* plane, Vector4* point) RETAIL(FUN_0018dc20);
    void RotationFromAxisSine(f32 sine, f32 cosine, Vector4* rotation, const Vector4* axis, u32 unitAxis) RETAIL_N32(FUN_0018dfa8);
    void ReflectAcross(Vector4* vector, const Vector4* normal, u32 unitNormal) RETAIL(FUN_0018e0b0);
    void RemoveComponentAlong(Vector4* vector, const Vector4* normal, u32 unitNormal) RETAIL(FUN_0018e420);
    f32 TripleProduct(const Vector4* a, const Vector4* b, const Vector4* c, Vector4* terms) RETAIL(FUN_0018e288);
    u32 AreParallel(f32 tolerance, const Vector4* a, const Vector4* b, f32* dot) RETAIL_N32(FUN_0018e608);
    void InvertMatrix(const Matrix4x4* matrix, s32 size, Matrix4x4* out) RETAIL(FUN_00183b60);
    f32 MatrixMinor(const Matrix4x4* matrix, u32 element) RETAIL(FUN_00183e48);
    void JitterVector(f32 spread, f32 yScale, f32 xScale, f32 zScale, Vector4* vector) RETAIL_N32(FUN_0023cfd8);
    void ScaleAlongAxis(f32 share, Vector4* vector, const Vector4* axis, u32 unitAxis) RETAIL_N32(FUN_0018e310);
    void TransposeMatrix(const Matrix4x4* matrix, s32 size, Matrix4x4* out) RETAIL(FUN_0018c588);
    void TransposeInPlace(Matrix4x4* matrix, s32 size) RETAIL(FUN_0018c510);
    void SortThree(const f32* values, s32* largest, s32* middle, s32* smallest) RETAIL(FUN_0018cf08);
    void OuterProduct(Matrix4x4* out, const f32* column, const Vector4* row) RETAIL(FUN_0018d728);
    void ScaleRotation(f32 scale, Matrix4x4* matrix) RETAIL_N32(FUN_0018d530);
    void AddRotation(Matrix4x4* matrix, const Matrix4x4* add) RETAIL(FUN_0018d490);
    void AddToDiagonal(f32 value, Matrix4x4* matrix, u32 all) RETAIL_N32(FUN_0018d4e8);

    extern Box g_DefaultBox RETAIL(G_DefaultBbox_);
    extern Vector4 g_JointScale RETAIL(GlobalJointScale);
    extern Vector4 g_XAxis RETAIL(D_00323880);
    extern Vector4 g_YAxis RETAIL(D_00323890);
    extern Vector4 g_ZAxis RETAIL(D_003238A0);
    void InitMathConstants(u32 initialise, u32 priority) RETAIL(FUN_0018b4c0);
    void MathConstantsConstructor() RETAIL(FUN_0018f7b8);

    struct MinimumSearch
    {
        s32 steps;
        f32 tolerance;
        f32 closeness;
        f32 low;
        f32 high;
        f32 previous;
        f32 previousValue;
        f32 second;
        f32 secondValue;
        f32 tried;
        f32 triedValue;
    };
    CHECK_SIZE(MinimumSearch, 0x2C);
    s32 FindMinimum(MinimumSearch* search, void* argument, const void* function, f32* at, f32* value, u32 valueKnown)
        RETAIL(FUN_0018f3d0);

    void InitIdentityMatrix(Matrix4x4* matrix);
    void VuTransposeRotation(const Matrix4x4* matrix, Matrix4x4* out) RETAIL(CopyMatrix_);
    void VuTranspose(const Matrix4x4* matrix, Matrix4x4* out) RETAIL(FUN_0018ee40);
    void VuInvertRigid(Matrix4x4* out, const Matrix4x4* matrix) RETAIL(FUN_0018ef18);
    void VuInvertRigidInPlace(Matrix4x4* matrix) RETAIL(FUN_0018ef98);
    void VuMultiplyMatrices(const Matrix4x4* a, const Matrix4x4* b, Matrix4x4* out) RETAIL(MultiplyMatrices);
    void MultiplyInPlace(Matrix4x4* matrix, const Matrix4x4* by) RETAIL(MultiplyMatByMat);
    void VuTransformPoint(const Matrix4x4* matrix, const Vector4* point, Vector4* out) RETAIL(MultiplyMatrixByVector);
    void VuRotateVector(const Matrix4x4* matrix, const Vector4* vector, Vector4* out) RETAIL(TransformVector_);
    void VuTransformByRows(const Matrix4x4* rows, const Vector4* point, Vector4* out) RETAIL(FUN_0018ecc0);
    void TransposeQuadwords(void* rows) RETAIL(FUN_0018ee88);
}

constexpr s32 CurveRefineSteps = 4;
constexpr f32 CurveRefineTolerance = Epsilon;

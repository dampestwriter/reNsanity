#pragma once

#include "common.h"

struct Matrix4x4;
struct Vector4;

namespace Platform::Math
{
void SinCos(f32 first, f32 second, f32* out);
f32 Max(f32 first, f32 second);
f32 Min(f32 first, f32 second);

void SlerpRotations(const Vector4* from, const Vector4* to, f32 share, Vector4* out);
void EulerRotation(const Vector4* anglesNow, const Vector4* anglesNext, const Vector4* moveNow, const Vector4* moveNext,
                   Vector4* rotation, Vector4* move);
void TurnRotation(const Vector4* by, Vector4* rotation);
void Lerp(const Vector4* from, const Vector4* to, f32 share, Vector4* out);
void JointMatrix(const Vector4* rotation, const Vector4* parentScale, const Vector4* scale, const Vector4* translation,
                 const Matrix4x4* parent, Matrix4x4* out);
void MultiplyByParent(const Matrix4x4* matrix, const Matrix4x4* parent, Matrix4x4* out);

f32 ViewDistance(s32 view, const f32* point);

bool ParticleBlockView(s32 view, bool keepsTranslation, const f32* extents, const Matrix4x4* gravity, const f32* place, f32 scale,
                       Matrix4x4* matrix, f32* distance);

f32 DivideBySquareRoot(f32 value, f32 square);

void SetRay(const Vector4* start, const Vector4* end);
void StartRayTriangle(const Vector4* vertices, const Vector4* nearest);
bool FinishRayTriangle(Vector4* hit);

inline f32 CosinePolynomial(f32 radians)
{
    constexpr f32 MinusInverseTurn = -0x1.45F30Ep-3f;
    constexpr f32 Term1 = 0x1.921FB4p+2f;
    constexpr f32 Term3 = -0x1.4ABBC0p+5f;
    constexpr f32 Term5 = 0x1.4668AEp+6f;
    constexpr f32 Term7 = -0x1.324CC2p+6f;
    constexpr f32 Term9 = 0x1.3DAF6Ep+5f;
    f32 angle = __builtin_fabsf(radians);
    f32 turns = angle * MinusInverseTurn;
    f32 whole = -static_cast<f32>(static_cast<s32>(-turns));
    f32 fraction = whole - turns;
    f32 t = __builtin_fabsf(fraction - 0.5f) - 0.25f;
    f32 t2 = t * t;
    f32 t4 = t2 * t2;
    f32 t8 = t4 * t4;
    f32 sum = Term3 * t * t2;
    sum += Term7 * t * t2 * t4;
    sum += Term5 * t * t4;
    sum += t * Term1;
    return sum + Term9 * t * t8;
}

inline void SinCosPolynomial(f32 first, f32 second, f32* out)
{
    constexpr f32 ProgramHalfPi = 0x1.921FB0p+0f;
    out[0] = CosinePolynomial(first - ProgramHalfPi);
    out[1] = CosinePolynomial(first);
    out[2] = CosinePolynomial(second - ProgramHalfPi);
    out[3] = CosinePolynomial(second);
}
}

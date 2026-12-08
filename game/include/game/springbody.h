#pragma once

#include "abi.h"
#include "common.h"
#include "game/array.h"
#include "game/math.h"
#include "gcc2.h"

struct SpringBody;
struct TimeClock;

struct SpringPoint
{
    f32 mass;
    f32 drag;
    u8 pinned;
    u8 unused09[7];
    Vector4 position;
    Vector4 velocity;
    Vector4 force;
};
CHECK_OFFSET(SpringPoint, position, 0x10);
CHECK_SIZE(SpringPoint, 0x40);

struct Spring
{
    SpringPoint* start;
    SpringPoint* end;
    f32 restLength;
    f32 stiffness;
    f32 damping;
};
CHECK_SIZE(Spring, 0x14);

class SpringChain
{
public:
    static constexpr u32 DestroySlot = 1;

    PointerArray<Spring> springs;
    const GccVTableEntry* vtable;
    u32 segments;
    SpringPoint* first;
    SpringPoint* last;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00191b90);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_0018f7d8);
    void ApplySprings() RETAIL(FUN_0018f8c8);
    void Build(const Vector4* along, const Vector4* start, SpringBody* body) RETAIL(FUN_00190b90);
};
CHECK_OFFSET(SpringChain, vtable, 0x10);
CHECK_SIZE(SpringChain, 0x20);

struct SpringBody
{
    u32 passes;
    u8 unused04[0xC];
    Vector4 fixedAxis;
    PointerArray<SpringPoint> points;
    PointerArray<SpringChain> chains;
};
CHECK_OFFSET(SpringBody, fixedAxis, 0x10);
CHECK_OFFSET(SpringBody, points, 0x20);
CHECK_SIZE(SpringBody, 0x40);

extern "C"
{
    extern const GccVTableEntry g_SpringChainVTable[] RETAIL(D_002F5D30);
    extern const GccVTableEntry g_SpringListVTable[] RETAIL(D_002F5F28);
    extern const GccVTableEntry g_SpringsIteratorBaseVTable[] RETAIL(D_002F5EF0);
    extern const GccVTableEntry g_PointsIteratorBaseVTable[] RETAIL(D_002F5E60);
    extern const GccVTableEntry g_ChainsIteratorBaseVTable[] RETAIL(D_002F5DD0);

    void StopSpringPoint(SpringPoint* point) RETAIL(FUN_00191580);
    Spring* ConstructSpring(f32 restLength, Spring* spring, SpringPoint* start, SpringPoint* end) RETAIL_N32(FUN_00191520);
    void DestroySpring(Spring* spring, u32 destroyFlags) RETAIL(FUN_00191548);
    void ApplySpring(Spring* spring) RETAIL(FUN_0018f960);

    SpringChain* ConstructSpringChain(void* memory, u32 segments, SpringBody* body) RETAIL(FUN_00191ac8);
    void SetChainSprings(f32 stiffness, f32 damping, SpringChain* chain) RETAIL_N32(FUN_00191470);
    void PinChainStart(SpringChain* chain, const Vector4* point) RETAIL(FUN_00191bb8);
    void LayChain(SpringChain* chain, const Vector4* start, const Vector4* end) RETAIL(FUN_00191130);

    void AddSpringChain(SpringBody* body, SpringChain* chain) RETAIL(FUN_00191828);
    void SetPointsDrag(f32 drag, SpringBody* body) RETAIL_N32(FUN_00191780);
    void StartSpringForces(SpringBody* body, const Vector4* force, const Vector4* gravity) RETAIL(FUN_0018fc88);
    void MoveSpringPoint(f32 seconds, SpringPoint* point, const Vector4* fixedAxis) RETAIL_N32(FUN_0018fb18);
    void MoveSpringPoints(f32 seconds, SpringBody* body) RETAIL_N32(FUN_0018fe08);
    void SimulateSpringBody(SpringBody* body, TimeClock* clock, const Vector4* force, const Vector4* gravity) RETAIL(FUN_001900c8);
    void DestroySpringBody(SpringBody* body, u32 destroyFlags) RETAIL(FUN_0018ff28);
}

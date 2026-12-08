#pragma once

#include "abi.h"
#include "common.h"
#include "game/math.h"
#include "gcc2.h"

constexpr f32 IkTurnTolerance = 0x1.0624dep-11f;

struct IkLink
{
    static constexpr u32 DestroySlot = 1;

    IkLink* next;
    IkLink* previous;
    f32 x;
    f32 y;
    f32 length;
    f32 cosine;
    f32 sine;
    f32 planeCosine;
    f32 planeSine;
    u8 limited;
    u8 unused25[3];
    f32 lowCosine;
    f32 lowSine;
    f32 highCosine;
    f32 highSine;
    u8 turnScaled;
    u8 unused39[3];
    f32 turnShare;
    const GccVTableEntry* vtable;
};
CHECK_OFFSET(IkLink, limited, 0x24);
CHECK_OFFSET(IkLink, turnShare, 0x3C);
CHECK_SIZE(IkLink, 0x44);

struct IkSolver
{
    IkLink root;
    f32 endX;
    f32 endY;
    s32 linkCount;
    f32 targetX;
    f32 targetY;
    const GccVTableEntry* vtable;
};
CHECK_OFFSET(IkSolver, linkCount, 0x4C);
CHECK_OFFSET(IkSolver, vtable, 0x58);
CHECK_SIZE(IkSolver, 0x5C);

struct IkChain
{
    Vector4 start;
    Vector4 end;
    Vector4 direction;
    IkSolver solver;
};
CHECK_OFFSET(IkChain, solver, 0x30);
CHECK_SIZE(IkChain, 0x90);

extern "C"
{
    extern const GccVTableEntry g_IkLinkVTable[] RETAIL(D_002F5CF8);
    extern const GccVTableEntry g_IkSolverVTable[] RETAIL(D_002F5CE0);

    IkSolver* ConstructIkSolver(void* solver) RETAIL(FUN_0018bd30);
    void SetIkLinks(void* chain, u32 count, const f32* lengths, const f32* angles) RETAIL(FUN_0018b860);
    void SetIkEnds(void* chain, const Vector4* start, const Vector4* end) RETAIL(FUN_0018b880);
    s32 SolveIk(void* chain, Vector4* points, u32 steps, f32 tolerance) RETAIL_N32(FUN_0018ba20);
    void DestroyIkChain(void* chain, u32 destroyFlags) RETAIL(FUN_0018b960);
    void IkPlanePoint(const IkChain* chain, f32* along, f32* height, const Vector4* point) RETAIL(FUN_0018b9b0);

    void UpdateIkLink(IkLink* link) RETAIL(FUN_0018bb98);
    void TurnIkLink(IkLink* link, f32* sine, f32* cosine, f32 turnSine, f32 turnCosine) RETAIL_N32(FUN_0018bc30);
    void SetIkLowLimit(IkLink* link, f32 sine, f32 cosine) RETAIL_N32(FUN_0018bcf8);
    void SetIkHighLimit(IkLink* link, f32 sine, f32 cosine) RETAIL_N32(FUN_0018bd10);
    s32 CountIkLinks(const IkSolver* solver) RETAIL(FUN_0018be40);
    s32 RunIkSolver(IkSolver* solver, u32 steps, f32 tolerance) RETAIL_N32(FUN_0018be70);
    void DestroyIkLink(IkLink* link, u32 destroyFlags) RETAIL(FUN_0018b820);
    void DestroyIkSolver(IkSolver* solver, u32 destroyFlags) RETAIL(FUN_0018bda8);

    void AddIkLinks(IkSolver* solver, u32 count, const f32* lengths, const f32* angles) RETAIL(FUN_001828e0);
    void SetIkLimits(void* chain, u32 linkNumber, const f32* low, const f32* high) RETAIL(FUN_001824b0);
    s32 StepIkSolver(IkSolver* solver, u32 steps, f32 tolerance) RETAIL_N32(FUN_00182b08);
    void ScaleIkTurn(f32 share, f32* sine, f32* cosine, s32 terms) RETAIL_N32(FUN_001847b0);
    void KeepIkLinkWithinLimits(IkLink* link, f32* sine, f32* cosine, f32 tolerance) RETAIL_N32(FUN_00182680);
    void SinCosTimes(f32* sine, f32* cosine, u32 times) RETAIL(FUN_00184660);
}

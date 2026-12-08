#pragma once

#include "abi.h"
#include "common.h"
#include "game/math.h"
#include "gcc2.h"

class Stream;

union AiPositionFlags
{
    u16 value;
    struct
    {
        u16 blocked : 1;
        u16 airborne : 1;
        u16 alwaysTaken : 1;
        u16 scriptFlag3 : 1;
        u16 neverTaken : 1;
        u16 attached : 1;
        u16 scriptFlag6 : 1;
        u16 unused7 : 9;
    };

    enum Mask : u16
    {
        Blocked = 0x1,
        Airborne = 0x2,
        AlwaysTaken = 0x4,
        ScriptFlag3 = 0x8,
        NeverTaken = 0x10,
        Attached = 0x20,
        ScriptFlag6 = 0x40,
    };
};
CHECK_SIZE(AiPositionFlags, 2);

union AiPositionBits
{
    u32 value;
    struct
    {
        u32 stamp : 15;
        u32 linkCount : 5;
        u32 cost : 8;
        u32 unused28 : 4;
    };
};
CHECK_SIZE(AiPositionBits, 4);

struct AiPosition
{
    static constexpr u32 MostCost = 0xFF;
    static constexpr u16 NoPrevious = 0xFF;

    Vector4 position;
    AiPositionBits bits;
    struct AiPath** links;
    u16 previousChunk;
    u16 previousPosition;
    AiPositionFlags flags;
    u16 unused1E;

    static AiPosition* Construct(AiPosition* position) RETAIL(FUN_0023ce48);
    void Read(Stream* stream) RETAIL(FUN_0023cf48);
    struct AiPath* PathTo(u32 chunk, u32 index) RETAIL(FUN_0023cea0);
};
CHECK_OFFSET(AiPosition, flags, 0x1C);
CHECK_SIZE(AiPosition, 0x20);

union AiPathFlags
{
    static constexpr u16 NotPlainMask = 0x1E0;

    u16 value;
    struct
    {
        u16 unused0 : 1;
        u16 unused1 : 1;
        u16 needsJump : 1;
        u16 needsLongJump : 1;
        u16 needsHighJump : 1;
        u16 needsFlight : 1;
        u16 scriptFlag6 : 1;
        u16 scriptFlag7 : 1;
        u16 scriptFlag8 : 1;
        u16 unused9 : 7;
    };

    enum Mask : u16
    {
        NeedsJump = 0x4,
        NeedsLongJump = 0x8,
        NeedsHighJump = 0x10,
        NeedsFlight = 0x20,
        ScriptFlag6 = 0x40,
        ScriptFlag7 = 0x80,
        ScriptFlag8 = 0x100,
    };
};
CHECK_SIZE(AiPathFlags, 2);

constexpr u16 NoAiIndex = 0xFFFF;

struct AiPath
{
    u16 positionA;
    u16 positionB;
    AiPathFlags flags;
    u16 chunkA;
    u16 chunkB;

    void Read(Stream* stream) RETAIL(FUN_002526a0);
};
CHECK_SIZE(AiPath, 0xA);

struct Route
{
    static constexpr u32 MostSearchedSteps = 255;

    u16 chunks[256];
    u16 positions[256];
    u8 count;
    u8 unused401;

    struct AiPosition* PositionAt(u32 step) RETAIL(FUN_00253de0);
    struct AiPath* PathTo(u32 step) RETAIL(FUN_00253e28);
    void Occupy() RETAIL(FUN_00253eb8);
    void Leave() RETAIL(FUN_00253f70);
};
CHECK_SIZE(Route, 0x402);

struct AiNavigation
{
    AiPosition** positions;
    AiPath** paths;
    u16 positionCount;
    u16 pathCount;
    struct PathFinder* pathFinder;
    const GccVTableEntry* vtable;

    static AiNavigation* Construct(AiNavigation* navigation, struct PathFinder* pathFinder) RETAIL(FUN_0023bf40);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0023bf68);
    void ClearPositions() RETAIL(FUN_0023bfc0);
    void ClearPaths() RETAIL(FUN_0023c068);
    void SetPositionCount(u32 count) RETAIL(FUN_0023c0e8);
    void SetPathCount(u32 count) RETAIL(FUN_0023c1c8);
    void SetPosition(u32 index, AiPosition* position) RETAIL(FUN_0023c578);
    void SetPath(u32 index, AiPath* path) RETAIL(FUN_0023c5f8);
    void SetPathFinder(struct PathFinder* finder) RETAIL(FUN_0023c510);
    void StampPositions(u32 stamp) RETAIL(FUN_0023c518);
    AiPosition* Nearest(const Vector4* point) RETAIL(FUN_0023c288);
    AiPosition* NearestIndex(const Vector4* point, u16* index) RETAIL(FUN_0023c348);
    AiPosition* NearestWithFlags(const Vector4* point, u16* index, u32 required, u32 ruledOut) RETAIL(FUN_0023c410);
    void CollectInside(u32 chunkIndex, const Box* box, Route* route) RETAIL(FUN_0023c650);
    void Link(struct PathFinder* finder, u32 chunkIndex) RETAIL(FUN_0022c2e8);
};
CHECK_SIZE(AiNavigation, 0x14);

union RouteRequestFlags
{
    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 unused1 : 1;
        u32 distanceOnly : 1;
        u32 avoidsFocus : 1;
        u32 nearFocus : 1;
        u32 positionCosts : 1;
        u32 unused6 : 4;
        u32 noRoute : 1;
        u32 unused11 : 6;
        u32 rulesOutJumps : 1;
        u32 rulesOutHighJumps : 1;
        u32 rulesOutLongJumps : 1;
        u32 rulesOutFlights : 1;
        u32 rulesOutScriptFlag6 : 1;
        u32 rulesOutScriptFlag7 : 1;
        u32 rulesOutScriptFlag8 : 1;
        u32 rulesOutPlainPaths : 1;
        u32 unused25 : 7;
    };
};
CHECK_SIZE(RouteRequestFlags, 4);

struct RouteRequest
{
    RouteRequestFlags flags;
    u8 unused04;
    u8 unused05[3];
    f32 unused08;
    f32 unused0C;
    f32 unused10;
    f32 nearFocusWeight;
    f32 unused18;
    u16 startPosition;
    u16 endPosition;
    u16 startChunk;
    u16 endChunk;
};
CHECK_OFFSET(RouteRequest, nearFocusWeight, 0x14);
CHECK_OFFSET(RouteRequest, startPosition, 0x1C);
CHECK_OFFSET(RouteRequest, startChunk, 0x20);

struct SearchEntry
{
    AiPosition* position;
    u16 chunk;
    u16 index;
    f32 cost;
    f32 estimate;
};
CHECK_SIZE(SearchEntry, 0x10);

struct PathFinder
{
    static constexpr u32 MostChunks = 128;
    static constexpr u32 StepCostSlot = 2;
    static constexpr u32 EstimateSlot = 3;
    static constexpr u32 FindRouteSlot = 4;

    AiNavigation* navigations[MostChunks];
    u16 count;
    u16 unused202;
    SearchEntry entries[255];
    u8 unused11F4;
    u8 unused11F5[0x1200 - 0x11F5];
    Vector4 routeStart;
    Vector4 routeEnd;
    Vector4 focus;
    f32 focusRadius;
    RouteRequest* request;
    const GccVTableEntry* vtable;
    u32 unused123C;

    static PathFinder* Construct(PathFinder* finder) RETAIL(FUN_00252750);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002527b0);
    void Clear() RETAIL(FUN_00252818);
    u8 CollectInside(const Box* box, Route* route) RETAIL(FUN_00252848);
    void NewSearch() RETAIL(FUN_002528d8);
    Route* MakeRoute(RouteRequest* request, AiPosition* start, u32 chunk, u32 position) RETAIL(FUN_00252960);
    Route* Search(RouteRequest* request) RETAIL(FUN_00242ff8);
    f32 SquaredDistance(const AiPath* path, const Vector4* a, const Vector4* b) RETAIL(FUN_00252ab8);
    f32 SquaredDistanceOf(const Vector4* a, const Vector4* b) RETAIL(FUN_00252a78);
};
CHECK_OFFSET(PathFinder, count, 0x200);
CHECK_OFFSET(PathFinder, routeStart, 0x1200);
CHECK_OFFSET(PathFinder, focus, 0x1220);
CHECK_OFFSET(PathFinder, vtable, 0x1238);
CHECK_SIZE(PathFinder, 0x1240);

struct GamePathFinder : PathFinder
{
    static GamePathFinder* Construct(GamePathFinder* finder) RETAIL(FUN_0017c378);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0017c3b0);
    f32 StepCost(const AiPath* path, const AiPosition* from, const AiPosition* to) RETAIL(FUN_00178588);
    f32 Estimate(const Vector4* a, const Vector4* b) RETAIL(FUN_0017c3d8);
};

extern "C"
{
    extern const GccVTableEntry g_AiNavigationVTable[] RETAIL(D_00301318);
    extern const GccVTableEntry g_PathFinderVTable[] RETAIL(D_00302178);
    extern const GccVTableEntry g_GamePathFinderVTable[] RETAIL(MiniBigBoi_Methods);
    extern PathFinder* g_PathFinder RETAIL(G_MiniBigBoi);
    extern u32 g_PathSearchStamp RETAIL(D_0030A10C);
    void SetNearFocusWeight(PathFinder* finder, f32 weight) RETAIL_N32(FUN_00252500);
}

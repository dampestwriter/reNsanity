#include "game/characters.h"
#include "game/colour.h"
#include "game/conditions.h"
#include "game/events.h"
#include "game/math.h"
#include "game/memory.h"
#include "game/nodecontrollers.h"

extern "C"
{
    extern const GccVTableEntry g_ItemBuilderBaseVTable[] RETAIL(BuilderBaseFunctions);
    void DestroyItemBuilderBase(void* builder, u32 destroyFlags) RETAIL(FUN_00122ec0);
    void DestroyScriptBuilder(void* builder, u32 destroyFlags) RETAIL(FUN_0011c220);
    Vector4* CopyQuadword(Vector4* to, const Vector4* from) RETAIL(MovePositionFromPos2ToPos1);
    Vector4* MatrixRow(Matrix4x4* matrix, u32 row) RETAIL(GetPositionFromRTS);
    u16* CopyHalfword(u16* to, const u16* from) RETAIL(MoveShortFromS2toS1);
    extern Vector4 g_ConditionsUp RETAIL(D_0030BAC0);
    extern f32 g_ConditionsShadowY RETAIL(D_0030A4C4);
    extern f32 g_ConditionsShadowX RETAIL(D_0030A4C0);
    extern u32 g_ConditionsShadowColour RETAIL(D_0030A4C8);
    extern u32 g_ConditionsZero RETAIL(D_0030A4D0);
    extern s32 g_ConditionsAngle45 RETAIL(D_0030A4D8);
}

namespace
{
void EndEvent(GameEvent* event, u32 destroyFlags)
{
    event->vtable = g_GameEventVTable;
    RemoveReference(&event->argument);
    if (event->reference != nullptr)
    {
        event->reference->object = nullptr;
    }

    if ((destroyFlags & 1) != 0)
    {
        MemoryDeallocate2_(event);
    }
}

void EndBuilder(void* builder, u32 destroyFlags)
{
    *static_cast<const GccVTableEntry**>(builder) = g_ItemBuilderBaseVTable;
    if ((destroyFlags & 1) != 0)
    {
        MemoryDeallocate2_(builder);
    }
}
}

void GameEvent::Destroy(u32 destroyFlags)
{
    EndEvent(this, destroyFlags);
}

void GameEvent::ArgumentEventDestroy(u32 destroyFlags)
{
    EndEvent(this, destroyFlags);
}

void GameEvent::EventCallerDestroy(u32 destroyFlags)
{
    EndEvent(this, destroyFlags);
}

void GameEvent::ApplyNothing()
{
}

void DestroyItemBuilderBase(void* builder, u32 destroyFlags)
{
    EndBuilder(builder, destroyFlags);
}

void DestroyScriptBuilder(void* builder, u32 destroyFlags)
{
    EndBuilder(builder, destroyFlags);
}

void JointHook::Destroy(u32 destroyFlags)
{
    vtable = g_JointHookVTable;
    if ((destroyFlags & 1) != 0)
    {
        MemoryDeallocate2_(this);
    }
}

void NodeController::Destroy(u32 destroyFlags)
{
    vtable = g_NodeControllerVTable;
    if ((destroyFlags & 1) != 0)
    {
        MemoryDeallocate2_(this);
    }
}

void NodeController::Start()
{
}

void NodeController::Frame(TimeClock*)
{
}

void NodeController::Restart(u32)
{
}

void NodeController::Stop()
{
}

Vector4* CopyQuadword(Vector4* to, const Vector4* from)
{
    asm volatile("lq $8, 0(%1)\n\t"
                 "sq $8, 0(%0)"
                 :
                 : "r"(to), "r"(from)
                 : "$8", "memory");
    return to;
}

Vector4* MatrixRow(Matrix4x4* matrix, u32 row)
{
    return RowOf(matrix, row);
}

u16* CopyHalfword(u16* to, const u16* from)
{
    *to = *from;
    return to;
}

void InitConditionChecksModule(u32 initialize, u32 priority)
{
    if (priority != DefaultInitPriority || initialize == 0)
    {
        return;
    }

    g_ConditionsUp.w = 1.0f;
    g_ConditionsUp.x = 0.0f;
    g_ConditionsShadowY = UiShadowOffset;
    g_ConditionsUp.y = 1.0f;
    g_ConditionsUp.z = 0.0f;
    g_ConditionsShadowX = UiShadowOffset;
    ColourSet(&g_ConditionsShadowColour, 0.0f, 0.0f, 0.0f, UiShadowAlpha);
    g_ConditionsZero = 0;
    AngleFrom(&g_ConditionsAngle45, QuarterPi, AngleRadians);
}

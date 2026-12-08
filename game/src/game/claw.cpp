#include "game/characters.h"

#include "game/agentparts.h"
#include "game/agents.h"
#include "game/animation.h"
#include "game/attachments.h"
#include "game/clock.h"
#include "game/instances.h"
#include "game/math.h"
#include "game/objectnode.h"
#include "game/place.h"
#include "game/properties.h"
#include "game/reference.h"
#include "platform/system.h"
#include "retail/libc.h"

#include <cstddef>
#include <cstdint>

EABI_EXPORT(FUN_001467d0, &ClawController::Frame);

namespace
{
constexpr u32 ClawHandExitPoint = 8;
constexpr u32 GravityProperty = 1;

constexpr f32 LockLength = 10.0f;
constexpr f32 LockNearHalf = 1.0f;
constexpr f32 LockFarHalf = 7.0f;
constexpr u32 GrabbablePriority = 1;

constexpr f32 ReachSeconds = Rounded(0.12);
constexpr f32 FlySeconds = Rounded(0.1);
constexpr f32 PullSeconds = Rounded(0.28);
constexpr f32 LeapSeconds = 0.5f;
constexpr f32 DropSeconds = Rounded(0.2);
constexpr f32 JumpOffSeconds = Rounded(0.1);
constexpr f32 SwipeOutSeconds = Rounded(0.18);
constexpr f32 SwipeBackSeconds = Rounded(0.08);
constexpr f32 AfterSwipeSeconds = Rounded(0.1);

constexpr u32 EventGrab = 0x37;
constexpr u32 EventTargetLost = 0x38;
constexpr u32 EventHookHit = 0x39;
constexpr u32 EventPointHit = 0x3A;
constexpr u32 EventSwipe = 0x3C;
constexpr u32 EventLeap = 0x3D;
constexpr u32 EventHang = 0x3E;
constexpr u32 EventDrop = 0x3F;
constexpr u32 EventJumpOff = 0x40;
constexpr u32 GrapleLeaves = 0xB;
constexpr u32 GrapleHits = 0xC;
constexpr u32 GrapleLeap = 0xD;
constexpr u32 GrapleBack = 0xE;
constexpr u32 GrapleSwipeOut = 0xF;
constexpr u32 GrapleSwipeBack = 0x10;
constexpr u32 GrapleSwipeDone = 0x11;

InstanceContext* ObjectOf(const Reference* handle)
{
    return handle != nullptr ? static_cast<InstanceContext*>(handle->object) : nullptr;
}

CharacterPart* PartOf(CharacterAgent* agent)
{
    return static_cast<CharacterPart*>(agent->part);
}

s32 ClockUnits(f32 seconds)
{
    return static_cast<s32>(g_ClockUnitsPerSecond * seconds);
}

bool TimeIsUp(const ClawController* claw, const TimeClock* clock)
{
    return static_cast<s32>(clock->time - claw->stateStart) >= claw->duration;
}

bool StateShare(const ClawController* claw, const TimeClock* clock, f32* share)
{
    constexpr f32 LeastShare = Rounded(0.01);

    s32 elapsed = static_cast<s32>(clock->time - claw->stateStart);
    f32 fraction = static_cast<f32>(elapsed) * g_SecondsPerClockUnit / (static_cast<f32>(claw->duration) * g_SecondsPerClockUnit);
    if (elapsed >= claw->duration)
    {
        *share = 1.0f;
        return true;
    }

    *share = fraction < LeastShare ? LeastShare : fraction;
    return false;
}

void Between(Vector4* out, const Vector4* from, const Vector4* to, f32 share)
{
    out->x = from->x + (to->x - from->x) * share;
    out->y = from->y + (to->y - from->y) * share;
    out->z = from->z + (to->z - from->z) * share;
    out->w = 1.0f;
}

s32 AngleBetween(s32 from, s32 to, f32 share)
{
    f32 radians = static_cast<f32>(to) * AngleToRadians * share + static_cast<f32>(from) * AngleToRadians * (1.0f - share);
    return static_cast<s32>(radians * RadiansToAngle);
}

s32 NearestTo(s32 angle, s32 other)
{
    s32 difference = static_cast<s32>(static_cast<u32>(angle) - static_cast<u32>(other));
    if (difference > HalfTurnAngle)
    {
        return static_cast<s32>(static_cast<u32>(angle) - FullTurnAngle);
    }

    if (difference < -HalfTurnAngle)
    {
        return static_cast<s32>(static_cast<u32>(angle) + FullTurnAngle);
    }

    return angle;
}

bool IsAttacking(u32 kind)
{
    return kind == AttackSlam || kind == AttackSlamVariant || kind == AttackSlide || kind == AttackSlideVariant
           || kind == AttackSpin || kind == AttackSpinVariant;
}

bool IsNone(const Vector4& point)
{
    return __builtin_fabsf(point.x) <= Epsilon && __builtin_fabsf(point.y) <= Epsilon && __builtin_fabsf(point.z) <= Epsilon;
}

ExitPointAnimation* ClawHandOf(InstanceContext* instance)
{
    OgiAnimator* animator = static_cast<ModelNode*>(GetGameNode(&instance->nodes, NodeModel))->animator;
    return animator->exitPoints != nullptr ? animator->exitPoints->data[ClawHandExitPoint] : nullptr;
}

GrapleAgent* GrapleAgentOf(InstanceContext* instance)
{
    void* node = GetGameNode(&instance->nodes, NodeGraple);
    return *reinterpret_cast<GrapleAgent* const*>(reinterpret_cast<std::uintptr_t>(node) + offsetof(AgentNode, agent));
}

void TellGraple(ClawController* claw, u32 event)
{
    InstanceContext* graple = ObjectOf(claw->graple);
    if (graple != nullptr)
    {
        RunAgentEvent(GrapleAgentOf(graple), event, 0, 0, 0);
    }
}

void TakeGraple(ClawController* claw, InstanceContext* instance)
{
    auto* attachments = static_cast<AttachmentsNode*>(GetGameNode(&instance->nodes, NodeAttachments));
    if (attachments == nullptr || attachments->path == nullptr)
    {
        return;
    }

    Attachment* const* entries = attachments->path->entries;
    u32 count = attachments->path->bits.count;
    for (u32 index = 0; index < count; index++)
    {
        Attachment* attachment = entries[index];
        if (attachment != nullptr && attachment->bits.kind == Attachment::KindInstance)
        {
            AssignReference(&claw->graple, ObjectOf(attachment->instanceReference));
        }
    }
}

void HoldStill(CharacterPart* part)
{
    part->RequestForward(0.0f);
    part->RequestSideways(0.0f);
}

void HoldInPlace(CharacterPart* part)
{
    HoldStill(part);
    part->RequestVertical(0.0f);
    part->gravity = 0.0f;
}

void TakeOwnGravity(CharacterAgent* agent)
{
    PartOf(agent)->gravity = agent->properties->GetFloat(GravityProperty);
}

void JumpOff(ClawController* claw, s32* next)
{
    RunAgentEvent(claw->agent, EventJumpOff, reinterpret_cast<u32>(claw->agent->instance), 0, 0);
    claw->duration = ClockUnits(JumpOffSeconds);
    *next = ClawController::StateJumpedOff;
}

Vector4 GrabPointOf(InstanceContext* target, ObjectPlace* place)
{
    Vector4 grab;
    if (target == nullptr)
    {
        grab = g_DefaultBox.min;
        grab.w = 1.0f;
        return grab;
    }

    auto* grabbable = static_cast<AgentNode*>(GetGameNode(&target->nodes, NodeGrabbable));
    const Vector4* landing = grabbable != nullptr ? GrabbableLandingPoint(grabbable, place) : nullptr;
    if (landing != nullptr)
    {
        grab = *landing;
        grab.w = 1.0f;
        return grab;
    }

    Vector4 offset;
    VuRotateVector(&place->matrix, &g_ClawGrabOffset, &offset);
    ObjectPlace* targetPlace = target->place;
    targetPlace->SyncPosition();
    grab = targetPlace->position;
    grab.x = grab.x + offset.x;
    grab.y = grab.y + offset.y;
    grab.z = grab.z + offset.z;
    return grab;
}

void MoveInstance(InstanceContext* instance, const Vector4* position)
{
    ObjectPlace* place = instance->place;
    place->SyncPosition();
    if (place->MoveTo(position))
    {
        QueueObject(instance);
    }
}

void TurnInstance(InstanceContext* instance, const s32* x, const s32* y, const s32* z)
{
    ObjectPlace* place = instance->place;
    place->SyncRotation();
    Vector4 rotation;
    GetRotationXYZ(&rotation, x, y, z);
    if (place->TurnTo(&rotation))
    {
        QueueObject(instance);
    }
}
}

static_assert(offsetof(ClawController, grabYaw) == 0x18);
static_assert(offsetof(ClawController, claw) == 0x30);
static_assert(offsetof(ObjectNode, motion) == 0x128);
static_assert(offsetof(CharacterAgent, buttons) == 0xF0);

ClawController* ClawController::Construct(ClawController* claw, CharacterAgent* agent)
{
    claw->graple = nullptr;
    claw->agent = agent;
    TargetLock::Construct(&claw->lock);
    claw->Reset();
    claw->lock.offset = g_ClawLockOffset;
    claw->lock.SetFlatShape(LockLength, LockNearHalf, LockFarHalf);
    claw->lock.AddKind(NodeGrabbable, GrabbablePriority);
    return claw;
}

void ClawController::Reset()
{
    RetailLibc::MemorySet(&bits, 0, sizeof(bits));
    bits.state = StateReady;
    bits.next = StateNoNext;
    bits.grab = GrabNone;
    AssignReference(&graple, nullptr);
    stateStart = 0;
    duration = 0;
    circleTime = 0;
    lock.Reset();
}

void ClawController::AimPoints(Vector4* handOut, s32* facingYaw, Vector4* point, s32* grabYawOut, Vector4* grabPoint)
{
    constexpr f32 ReachAhead = 5.0f;

    InstanceContext* instance = agent->instance;
    ObjectPlace* place = instance->place;
    RotateAndTranslate(place);
    const Matrix4x4* handMatrix = &UpdateExitPointMatrix(ClawHandOf(instance))->matrix;
    Vector4 handPoint;
    if (handOut != nullptr || facingYaw != nullptr)
    {
        handPoint = *RowOf(handMatrix, 3);
    }

    const Matrix4x4* aimed = nullptr;
    Vector4 aim;
    if (facingYaw != nullptr || point != nullptr || grabYawOut != nullptr)
    {
        aimed = ObjectOf(lock.target) != nullptr ? &lock.targetMatrix : nullptr;
        if (aimed != nullptr)
        {
            aim = *RowOf(aimed, 3);
        }
        else
        {
            aim = *RowOf(handMatrix, 2);
            f32 scale = ReachAhead / Kept(__builtin_sqrtf(aim.x * aim.x + aim.y * aim.y + aim.z * aim.z));
            aim.x = aim.x * scale + handMatrix->m[3][0];
            aim.y = aim.y * scale + handMatrix->m[3][1];
            aim.z = aim.z * scale + handMatrix->m[3][2];
        }
    }

    if (facingYaw != nullptr)
    {
        s32 yaw;
        YawOfDirection(&yaw, RowOf(&place->matrix, 2));
        *facingYaw = yaw;
    }

    Vector4 grab;
    if (grabYawOut != nullptr || grabPoint != nullptr)
    {
        grab = GrabPointOf(ObjectOf(lock.target), place);
    }

    if (handOut != nullptr)
    {
        *handOut = handPoint;
    }

    if (point != nullptr)
    {
        *point = aim;
    }

    if (grabYawOut != nullptr)
    {
        if (bits.grab != GrabHook)
        {
            Vector4 way = IsNone(grab) ? aim : grab;
            way.x = way.x - hand.x;
            way.y = way.y - hand.y;
            way.z = way.z - hand.z;
            s32 yaw;
            YawOfDirection(&yaw, &way);
            *grabYawOut = yaw;
        }
        else if (aimed != nullptr)
        {
            Vector4 back = *RowOf(aimed, 2);
            back.x = -back.x;
            back.y = -back.y;
            back.z = -back.z;
            s32 yaw;
            YawOfDirection(&yaw, &back);
            *grabYawOut = yaw;
        }
    }

    if (grabPoint != nullptr && !IsNone(grab))
    {
        *grabPoint = grab;
    }
}

void ClawController::PlaceGraple(TimeClock* clock, const Vector4* clawPoint, const Vector4* handPoint)
{
    if (ObjectOf(graple) == nullptr)
    {
        return;
    }

    InstanceContext* instance = agent->instance;
    ExitPointAnimation* clawHand = UpdateExitPointMatrix(ClawHandOf(instance));
    GrapleAgent* grapleAgent = GrapleAgentOf(ObjectOf(graple));
    if (handPoint != nullptr)
    {
        grapleAgent->SetEnds(handPoint, clawPoint);
    }

    u32 state = bits.state;
    if (state >= StatePulled && state <= StateLettingGo && agent->Linked() == 0)
    {
        ObjectPlace* place = instance->place;
        place->SyncPosition();
        Vector4 position = place->position;
        position.x = position.x - clawHand->matrix.m[3][0] + handPoint->x;
        position.y = position.y - clawHand->matrix.m[3][1] + handPoint->y;
        position.z = position.z - clawHand->matrix.m[3][2] + handPoint->z;
        MoveInstance(instance, &position);
        return;
    }

    InstanceContext* grapleInstance = ObjectOf(graple);
    ObjectPlace* place = grapleInstance->place;
    place->SyncRotation();
    Vector4 rotation;
    GetRotationVec(&rotation, &clawHand->matrix);
    if (place->TurnTo(&rotation))
    {
        QueueObject(grapleInstance);
    }
}

void ClawController::Ready(TimeClock* clock, u32 circle, s32* next)
{
    u32 kind = static_cast<BasicAgentPart*>(agent->part)->bits.attackKind;
    if (circle == 0 || IsAttacking(kind))
    {
        bits.grab = GrabNone;
        return;
    }

    u32 event = EventNone;
    InstanceContext* aimed = ObjectOf(lock.target);
    auto* grabbable = aimed != nullptr ? static_cast<AgentNode*>(GetGameNode(&aimed->nodes, NodeGrabbable)) : nullptr;
    if (grabbable != nullptr)
    {
        *next = StateReaching;
        duration = ClockUnits(ReachSeconds);
        if (IsHookGrabbable(grabbable) != 0)
        {
            bits.grab = GrabHook;
            event = EventGrab;
        }
        else if (IsHookGrabbable(grabbable) == 0)
        {
            bits.grab = GrabPoint;
            event = EventGrab;
        }
    }
    else if (circleTime >= stateStart)
    {
        bits.grab = GrabSwipe;
        duration = ClockUnits(ReachSeconds);
        *next = StateWindingUp;
        event = EventSwipe;
    }
    else
    {
        bits.grab = GrabNone;
    }

    RunAgentEvent(agent, event, 0, 0, 0);
}

void ClawController::Reach(TimeClock* clock, u32 circle, s32* next)
{
    CharacterPart* part = PartOf(agent);
    InstanceContext* aimed = ObjectOf(lock.target);
    if (part->flags.onGround != 0)
    {
        HoldStill(part);
    }

    part->gravity = agent->properties->GetFloat(GravityProperty);
    if (aimed == nullptr)
    {
        RunAgentEvent(agent, EventTargetLost, 0, 0, 0);
        *next = StateReady;
        return;
    }

    if (TimeIsUp(this, clock))
    {
        TellGraple(this, GrapleLeaves);
        *next = StateFlying;
        duration = ClockUnits(FlySeconds);
        AimPoints(&hand, nullptr, nullptr, nullptr, nullptr);
        PlaceGraple(clock, &hand, &hand);
    }
}

void ClawController::Fly(TimeClock* clock, u32 circle, s32* next)
{
    CharacterPart* part = PartOf(agent);
    if (part->flags.onGround != 0)
    {
        HoldStill(part);
    }

    part->gravity = 0.0f;
    agent->buttons.locked.value = 0;
    AimPoints(&hand, &startYaw, &to, nullptr, nullptr);
    from = hand;
    f32 share;
    if (!StateShare(this, clock, &share))
    {
        Between(&claw, &from, &to, share);
        PlaceGraple(clock, &claw, &hand);
        return;
    }

    MotionState* motion = static_cast<ObjectNode*>(GetGameNode(&agent->instance->nodes, NodeObject))->motion;
    claw = to;
    Vector4 pull = to;
    f32 seconds = 1.0f;
    u32 grab = bits.grab;
    if (grab == GrabHook || grab == GrabPoint)
    {
        RunAgentEvent(agent, grab == GrabHook ? EventHookHit : EventPointHit, 0, 0, 0);
        TellGraple(this, GrapleHits);
        seconds = PullSeconds;
        *next = StatePulled;
    }

    f32 inverse = 1.0f / seconds;
    pull.x = (pull.x - from.x) * inverse;
    pull.y = (pull.y - from.y) * inverse;
    pull.z = (pull.z - from.z) * inverse;
    motion->startVelocity = motion->velocity;
    motion->velocity = pull;
    duration = ClockUnits(seconds);
    PlaceGraple(clock, &claw, &hand);
}

void ClawController::Retract(TimeClock* clock, u32 circle, s32* next)
{
    TakeOwnGravity(agent);
    Vector4 handPoint;
    AimPoints(&handPoint, nullptr, nullptr, nullptr, nullptr);
    f32 share;
    if (StateShare(this, clock, &share))
    {
        TellGraple(this, GrapleBack);
        *next = StateReady;
        return;
    }

    Vector4 clawPoint;
    Between(&clawPoint, &claw, &handPoint, share);
    PlaceGraple(clock, &clawPoint, &handPoint);
}

void ClawController::Pull(TimeClock* clock, u32 circle, s32* next)
{
    CharacterPart* part = PartOf(agent);
    InstanceContext* instance = agent->instance;
    HoldInPlace(part);
    AimPoints(nullptr, nullptr, &to, &grabYaw, nullptr);
    grabYaw = NearestTo(grabYaw, startYaw);
    claw = to;
    f32 share;
    if (StateShare(this, clock, &share))
    {
        u32 grab = bits.grab;
        if (grab == GrabHook)
        {
            RunAgentEvent(agent, EventHang, 0, 0, 0);
            TellGraple(this, GrapleBack);
            *next = StateHanging;
        }
        else if (grab == GrabPoint)
        {
            duration = ClockUnits(LeapSeconds);
            *next = StateLeaping;
        }
    }

    ObjectPlace* place = instance->place;
    place->SyncRotation();
    s32 x;
    s32 y;
    s32 z;
    AnglesOfRotation(&place->rotation, &x, &y, &z);
    y = AngleBetween(startYaw, grabYaw, share);
    Between(&hand, &from, &to, share);
    TurnInstance(instance, &x, &y, &z);
    PlaceGraple(clock, &claw, &hand);
}

void ClawController::LetGo(TimeClock* clock, u32 cross, s32* next)
{
    if (cross != 0)
    {
        JumpOff(this, next);
        return;
    }

    InstanceContext* instance = agent->instance;
    TakeOwnGravity(agent);
    RunAgentEvent(agent, EventDrop, reinterpret_cast<u32>(instance), 0, 0);
    duration = ClockUnits(DropSeconds);
    *next = StateDropped;
}

void ClawController::Leap(TimeClock* clock, s32* next)
{
    constexpr f32 UpSpeed = 10.0f;
    constexpr f32 NoTime = Rounded(0.01);
    constexpr f32 Faster = Rounded(1.1);

    if (clock->time != static_cast<u32>(stateStart))
    {
        if (TimeIsUp(this, clock))
        {
            *next = StateReady;
            lock.Drop();
        }

        return;
    }

    InstanceContext* instance = agent->instance;
    f32 gravity = agent->properties->GetFloat(GravityProperty);
    TellGraple(this, GrapleLeap);
    Vector4 way;
    AimPoints(nullptr, nullptr, nullptr, nullptr, &way);
    way.x = way.x - to.x;
    way.y = way.y - to.y;
    way.z = way.z - to.z;
    f32 times[2];
    f32 time;
    switch (SolveQuadratic(times, gravity * -0.5f, UpSpeed, -way.y))
    {
    case 1:
        time = times[0];
        break;
    case 2:
        time = times[0] > times[1] ? times[0] : times[1];
        break;
    default:
        time = NoTime;
        break;
    }

    Vector4 velocity = {0.0f, UpSpeed, __builtin_sqrtf(way.x * way.x + way.z * way.z) / time * Faster, 1.0f};
    agent->PushBack(gravity, &velocity, EventLeap, instance);
    if (agent->walk != nullptr)
    {
        agent->walk->bits.pushHolds = 1;
    }
}

void ClawController::WindUp(TimeClock* clock, u32 circle, s32* next)
{
    InstanceContext* aimed = ObjectOf(lock.target);
    CharacterPart* part = PartOf(agent);
    HoldStill(part);
    part->gravity = agent->properties->GetFloat(GravityProperty);
    AimPoints(&hand, nullptr, nullptr, nullptr, nullptr);
    PlaceGraple(clock, &hand, &hand);
    f32 share;
    if (StateShare(this, clock, &share))
    {
        TellGraple(this, GrapleSwipeOut);
        *next = StateSwipingOut;
        duration = ClockUnits(SwipeOutSeconds);
    }

    if (aimed == nullptr)
    {
        return;
    }

    InstanceContext* instance = agent->instance;
    ObjectPlace* place = instance->place;
    RotateAndTranslate(place);
    Vector4 way = to;
    AimPoints(&hand, nullptr, &to, nullptr, nullptr);
    ObjectPlace* turned = instance->place;
    turned->SyncRotation();
    s32 x;
    s32 y;
    s32 z;
    AnglesOfRotation(&turned->rotation, &x, &y, &z);
    way.x = way.x - place->matrix.m[3][0];
    way.y = way.y - place->matrix.m[3][1];
    way.z = way.z - place->matrix.m[3][2];
    s32 facing = y;
    s32 yaw;
    YawOfDirection(&yaw, &way);
    y = AngleBetween(facing, NearestTo(yaw, facing), share);
    TurnInstance(instance, &x, &y, &z);
}

void ClawController::SwipeOut(TimeClock* clock, u32 circle, s32* next)
{
    CharacterPart* part = PartOf(agent);
    HoldStill(part);
    part->gravity = agent->properties->GetFloat(GravityProperty);
    f32 share;
    if (StateShare(this, clock, &share))
    {
        TellGraple(this, GrapleSwipeBack);
        *next = StateSwipingBack;
        duration = ClockUnits(SwipeBackSeconds);
    }

    AimPoints(&hand, nullptr, &to, nullptr, nullptr);
    Between(&claw, &hand, &to, share);
    PlaceGraple(clock, &claw, &hand);
}

void ClawController::SwipeBack(TimeClock* clock, u32 circle, s32* next)
{
    CharacterPart* part = PartOf(agent);
    HoldStill(part);
    part->gravity = agent->properties->GetFloat(GravityProperty);
    f32 share;
    if (StateShare(this, clock, &share))
    {
        TellGraple(this, GrapleSwipeDone);
        *next = StateAfterSwipe;
        duration = ClockUnits(AfterSwipeSeconds);
    }

    AimPoints(&hand, nullptr, &to, nullptr, nullptr);
    Between(&claw, &to, &hand, share);
    PlaceGraple(clock, &claw, &hand);
}

void ClawController::Frame(f32 circle, f32 cross, TimeClock* clock)
{
    InstanceContext* instance = agent->instance;
    u32 circlePressed = 0.0f < circle;
    u32 crossPressed = 0.0f < cross;
    s32 next = NoNextState;
    u32 now = clock->time;
    if (ObjectOf(graple) == nullptr)
    {
        TakeGraple(this, instance);
    }

    if (bits.next != StateNoNext)
    {
        bits.state = bits.next;
        stateStart = now;
        bits.next = StateNoNext;
    }

    switch (bits.state)
    {
    case StateReady:
    case StateReaching:
    case StateSwipingOut:
        lock.Search(clock, instance, ObjectOf(graple));
        break;
    case StateFlying:
    case StateReturning:
    case StatePulled:
    case StateHanging:
    case StateLeaping:
    case StateWindingUp:
    case StateAfterSwipe:
        lock.Keep(clock, instance, ObjectOf(graple));
        break;
    case StateLettingGo:
    case StateDropped:
    case StateJumpedOff:
    case StateSwipingBack:
        lock.Drop();
        break;
    }

    switch (bits.state)
    {
    case StateReady:
        Ready(clock, circlePressed, &next);
        break;
    case StateReaching:
        Reach(clock, circlePressed, &next);
        break;
    case StateFlying:
        Fly(clock, circlePressed, &next);
        break;
    case StateReturning:
        Retract(clock, circlePressed, &next);
        break;
    case StatePulled:
        Pull(clock, circlePressed, &next);
        break;
    case StateHanging:
        if (crossPressed != 0)
        {
            JumpOff(this, &next);
        }
        else if (circlePressed != 0 && bits.circleHeld == 0)
        {
            next = StateLettingGo;
        }
        else
        {
            HoldInPlace(PartOf(agent));
        }

        break;
    case StateLettingGo:
        LetGo(clock, crossPressed, &next);
        break;
    case StateJumpedOff:
        if (TimeIsUp(this, clock))
        {
            TakeOwnGravity(agent);
            next = StateReady;
        }

        break;
    case StateLeaping:
        Leap(clock, &next);
        break;
    case StateWindingUp:
        WindUp(clock, circlePressed, &next);
        break;
    case StateSwipingOut:
        SwipeOut(clock, circlePressed, &next);
        break;
    case StateSwipingBack:
        SwipeBack(clock, circlePressed, &next);
        break;
    case StateAfterSwipe:
        HoldStill(PartOf(agent));
        TakeOwnGravity(agent);
        [[fallthrough]];
    case StateDropped:
        if (TimeIsUp(this, clock))
        {
            next = StateReady;
        }

        break;
    }

    if (circlePressed != 0 && bits.circleHeld == 0)
    {
        circleTime = now;
    }

    bits.circleHeld = circlePressed != 0;
    bits.crossHeld = 0.0f < cross;
    if (next != NoNextState)
    {
        bits.next = next;
    }
}

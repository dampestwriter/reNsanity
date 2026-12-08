#include "game/objectnode.h"

#include "game/animation.h"
#include "game/camerarig.h"
#include "game/clock.h"
#include "game/collision.h"
#include "game/controllers.h"
#include "game/decals.h"
#include "game/events.h"
#include "game/instanceparticles.h"
#include "game/instances.h"
#include "game/layout.h"
#include "game/math.h"
#include "game/memory.h"
#include "game/nodecontrollers.h"
#include "game/objects.h"
#include "game/particles.h"
#include "game/place.h"
#include "game/reference.h"
#include "game/sound.h"

#include <cstddef>
#include <cstdint>

extern "C"
{
    void AddInstanceDecal(const CollisionSurface* unused, InstanceContext* instance, const Matrix4x4* frame,
                          const Vector4* offset) RETAIL(AddInstanceDecal);
}

namespace
{
constexpr u32 NoContactKind = 0xFF;
constexpr f32 SlowestSpeed = Rounded(0.0001);
constexpr u16 SandSurface = 10;
constexpr u16 SnowSurface = 15;
constexpr s32 SandPuffSystem = 0xF5;
constexpr f32 LoudnessPerStrength = Rounded(0.1);
constexpr f32 LoudestSound = 3.0f;
constexpr f32 SmallestShake = Rounded(0.01);

const Vector4* OffsetOf(const TrailArguments* trail)
{
    return trail->bits.offsetGiven ? reinterpret_cast<const Vector4*>(trail->offset) : nullptr;
}

void OrientFrame(const TrailArguments* trail, Matrix4x4* frame)
{
    u32 turned = trail->bits.turned;
    OrientParticleFrame(turned, trail->bits.axes, OffsetOf(trail), frame);
}

Matrix4x4 TrailFrame(const TrailArguments* trail, InstanceContext* instance)
{
    Matrix4x4 frame = *ParticleFrame(instance, trail->exitPoint);
    OrientFrame(trail, &frame);
    return frame;
}

bool PassesThreshold(f32 squared, f32 threshold)
{
    return (0.0f < threshold && threshold < squared) || squared < -threshold;
}

f32 SquaredLength(const Vector4* vector)
{
    return vector->x * vector->x + vector->y * vector->y + vector->z * vector->z;
}

f32 SecondsSince(const TimeClock* clock, s32 time)
{
    return static_cast<f32>(static_cast<s32>(clock->time - time)) * g_SecondsPerClockUnit;
}

bool TrailEmits(const TrailArguments* trail, TimeClock* clock, ObjectNode* node, f32 strength)
{
    switch (trail->bits.kind)
    {
    case TrailArguments::KindAlways:
        return true;
    case TrailArguments::KindTimed:
    {
        s32* time = node->particleTrails->time;
        f32 interval = trail->interval;
        if (trail->bits.bySpacing)
        {
            Vector4 velocity = node->motion->velocity;
            f32 speed = Kept(__builtin_sqrtf(SquaredLength(&velocity)));
            if (!(SlowestSpeed <= speed))
            {
                return false;
            }

            interval = 1.0f / (speed * trail->spacing);
        }

        if (!(interval < SecondsSince(clock, *time)))
        {
            return false;
        }

        bool emits = 0 < *time || trail->randomInterval == 0.0f;
        *time = clock->time;
        *time = *time - static_cast<s32>(RandomBelowFloat(trail->randomInterval) * g_ClockUnitsPerSecond);
        return emits;
    }
    case TrailArguments::KindFaster:
    {
        Vector4 velocity = node->motion->velocity;
        if (!PassesThreshold(SquaredLength(&velocity), trail->threshold))
        {
            return false;
        }

        if (trail->bits.bySpacing)
        {
            s32* time = node->particleTrails->time;
            if (!(trail->spacing < SecondsSince(clock, *time)))
            {
                return false;
            }

            *time = clock->time;
        }

        return true;
    }
    case TrailArguments::KindChanging:
    {
        const MotionState* motion = node->motion;
        Vector4 change = {motion->velocity.x - motion->startVelocity.x, motion->velocity.y - motion->startVelocity.y,
                          motion->velocity.z - motion->startVelocity.z, 1.0f};
        return PassesThreshold(SquaredLength(&change), trail->threshold);
    }
    case TrailArguments::KindUnsetVector:
    {
        Vector4 leftover;
        asm volatile("" : "=m"(leftover));
        return PassesThreshold(SquaredLength(&leftover), trail->threshold);
    }
    case TrailArguments::KindAnimation:
        return TrailAnimationRestarted(trail, clock, node) != 0;
    case TrailArguments::KindStronger:
        return trail->strength < strength;
    default:
        return false;
    }
}

Matrix4x4 EmitterFrame(const TrailArguments* trail, ObjectNode* node, InstanceContext* instance)
{
    constexpr u32 ExitPointSpace = 0;
    constexpr u32 StartSpace = 1;
    constexpr u32 PlaceSpace = 2;
    u32 space = trail->bits.space;
    if (space == ExitPointSpace)
    {
        return TrailFrame(trail, instance);
    }

    Matrix4x4 frame;
    InitIdentityMatrix(&frame);
    if (space == StartSpace)
    {
        MatrixFromRotation(&frame, &node->information.rotation);
        *RowOf(&frame, PositionRow) = node->information.position;
    }
    else if (space == PlaceSpace)
    {
        ObjectPlace* place = instance->place;
        RotateAndTranslate(place);
        frame = place->matrix;
    }
    else
    {
        return frame;
    }

    if (trail->bits.offsetGiven)
    {
        MoveAlongAxes(&frame, OffsetOf(trail));
    }

    return frame;
}

u16 SurfaceIdOf(const CollisionSurface* surface)
{
    std::uintptr_t address = reinterpret_cast<std::uintptr_t>(surface) + offsetof(CollisionSurface, surfaceId);
    return *reinterpret_cast<const u16*>(address);
}

u32 SlotSound(const TrailArguments* trail, ObjectNode* node)
{
    u32 slot = trail->sounds[RandomBelow(trail->bits.soundCount)];
    GameObject* object = node->sourceNode != nullptr ? SourceObject(node->sourceNode) : node->object;
    if (slot == NoSoundSlot)
    {
        return NoSoundId;
    }

    u16 found;
    GetObjectSoundId(&found, object, slot);
    if (found != NoSoundId)
    {
        return found & ResourceIndexMask;
    }

    GameObject* own = node->OwnObject();
    if (own == nullptr)
    {
        return NoSoundId;
    }

    GetObjectSoundId(&found, own, slot);
    return found != NoSoundId ? found & ResourceIndexMask : NoSoundId;
}
}

TrailArguments* ConstructTrailArguments(TrailArguments* trail)
{
    TrailBits made = {};
    made.unused4 = 1;
    made.unused14 = 1;
    made.contact = NoContactKind;
    trail->bits.value = (trail->bits.value & TrailBits::KeptOnMaking) | made.value;
    trail->exitPoint = NoParticleExitPoint;
    trail->system = NoParticleSystem;
    for (u16& sound : trail->sounds)
    {
        sound = NoSoundId;
    }

    trail->extraSound = NoSoundId;
    trail->message = NoMessage;
    trail->surface = ObjectNode::NoSurface;
    trail->threshold = 0.0f;
    trail->interval = 0.0f;
    trail->randomInterval = 0.0f;
    trail->unused30 = 0;
    trail->shakeX = 0.0f;
    trail->shakeY = 0.0f;
    trail->shakeStrength = 0.0f;
    trail->unused40 = 0;
    trail->shakeFalloff = 0.0f;
    trail->volume = 1.0f;
    trail->randomPitch = 0.0f;
    trail->pitch = 1.0f;
    trail->progress = 0.0f;
    trail->strength = 0.0f;
    trail->spacing = 0.0f;
    return trail;
}

s32 StepTrail(TrailArguments* trail, TimeClock* clock, ObjectNode* node, s32 emitter)
{
    s32 result = -1;
    f32 strength = node->particleTrails->strength;
    bool emits = TrailOnItsSurface(trail, node) != 0 && TrailEmits(trail, clock, node, strength);
    InstanceContext* instance = node->owner;
    u32 kind = trail->bits.kind;
    u32 contact = trail->bits.contact;
    const Vector4* waterPoint = nullptr;
    const CollisionSurface* surface = nullptr;
    if (contact != NoContactKind)
    {
        s32 index = node->waterSurface;
        if (index != ObjectNode::NoSurface)
        {
            waterPoint = &node->waterPoint;
        }
        else
        {
            index = node->surface;
        }

        if (index != ObjectNode::NoSurface)
        {
            surface = &g_CollisionSurfaces.surfaces[index];
        }
    }

    Matrix4x4 frame;
    bool framed = false;
    bool atWater = false;
    u32 system = surface != nullptr ? GetSurfaceParticle(surface, contact) : trail->system;
    if (system != NoParticleSystem)
    {
        if (kind == TrailArguments::KindAnimation)
        {
            if (emits)
            {
                framed = true;
                frame = *ParticleFrame(instance, trail->exitPoint);
                if (waterPoint != nullptr)
                {
                    OrientFrame(trail, &frame);
                    atWater = true;
                    *RowOf(&frame, PositionRow) = *waterPoint;
                    LeaveTrailDecals(trail, &frame, instance->chunk);
                }
                else if (SurfaceIdOf(surface) == SandSurface || SurfaceIdOf(surface) == SnowSurface)
                {
                    AddInstanceDecal(surface, instance, &frame, OffsetOf(trail));
                }

                s32 played = StartEmitterKeepingTranslation(instance, system, 1, nullptr);
                if (played >= 0)
                {
                    SetEmitterFrame(played, &frame);
                }
            }
            else
            {
                result = StopTrail(trail, emitter);
            }
        }
        else if (!emits)
        {
            result = StopTrail(trail, emitter);
        }
        else if (emitter >= 0)
        {
            result = emitter;
        }
        else
        {
            result = StartTrail(trail, system, 1, node);
        }

        if (result >= 0)
        {
            Matrix4x4 emitterFrame = EmitterFrame(trail, node, instance);
            if (trail->bits.gravityFrame)
            {
                SetEmitterGravityFrame(emitter, &emitterFrame);
            }
            else
            {
                SetEmitterFrame(emitter, &emitterFrame);
            }
        }
    }
    else if (surface != nullptr && kind == TrailArguments::KindAnimation && emits)
    {
        u16 id = surface->surfaceId;
        if (id == SandSurface || id == SnowSurface)
        {
            framed = true;
            frame = *ParticleFrame(instance, trail->exitPoint);
            AddInstanceDecal(surface, instance, &frame, OffsetOf(trail));
        }

        if (id == SandSurface)
        {
            s32 puff = -1;
            StartParticleEmitter(&puff, SandPuffSystem, &frame.m[PositionRow][0], 1, instance->chunk);
        }
    }

    f32 volume = trail->bits.volumeGiven ? trail->volume : -1.0f;
    u32 sound = NoSoundId;
    if (emits)
    {
        if (surface != nullptr)
        {
            sound = trail->bits.noSurfaceSound ? NoSoundId : GetSurfaceSound(surface, contact, &volume);
            if (kind == TrailArguments::KindAnimation && !atWater)
            {
                framed = true;
                frame = TrailFrame(trail, instance);
                if (waterPoint != nullptr)
                {
                    *RowOf(&frame, PositionRow) = *waterPoint;
                    LeaveTrailDecals(trail, &frame, instance->chunk);
                }
            }
        }
        else
        {
            sound = SlotSound(trail, node);
        }
    }

    u32 seen = instance->seen;
    if (sound != NoSoundId && emits && seen < InstanceContext::SoundSeenLimit)
    {
        if (!framed)
        {
            framed = true;
            frame = TrailFrame(trail, instance);
        }

        u32 group = trail->bits.soundGroup == 1 ? 1 : 0;
        if (0.0f < trail->strength)
        {
            f32 louder = (strength - trail->strength) * LoudnessPerStrength;
            if (0.0f < volume)
            {
                louder = volume * louder;
            }

            volume = louder;
            if (LoudestSound < volume)
            {
                volume = LoudestSound;
            }
        }

        f32 pitch = trail->bits.pitchGiven ? trail->pitch : 1.0f;
        if (trail->bits.randomPitch)
        {
            pitch = pitch + RandomSignedTimes(trail->randomPitch);
        }

        if (trail->bits.pitchByThreshold)
        {
            pitch = pitch * trail->threshold;
        }

        PlaySoundByIdAt(volume, pitch, sound, group, instance->chunk, RowOf(&frame, PositionRow), ListenerVoiceKind(), -1);
    }

    if (trail->bits.shakesCamera && emits)
    {
        if (!framed)
        {
            frame = TrailFrame(trail, instance);
        }

        if (SmallestShake < trail->shakeX || SmallestShake < trail->shakeY)
        {
            PushCameraShakeAxes(&g_CameraShake, RowOf(&frame, PositionRow), trail->shakeX, trail->shakeY, trail->shakeX,
                                trail->shakeFalloff);
        }
        else
        {
            PushCameraShake(&g_CameraShake, RowOf(&frame, PositionRow), trail->shakeStrength, trail->shakeFalloff);
        }
    }

    if (trail->message != NoMessage && emits)
    {
        Reference* sender = instance != nullptr ? AddReference(instance) : nullptr;
        auto* memory = static_cast<GameEvent*>(MemoryAllocate(sizeof(GameEvent)));
        GameEvent* event = GameEvent::Construct(memory, trail->message, &sender, ObjectNodeKinds);
        Reference* handle = event != nullptr ? AddEventReference(event) : nullptr;
        QueueEvent(instance, &handle);
    }

    return result;
}

void LeaveTrailDecals(const TrailArguments* trail, const Matrix4x4* frame, ChunkData* chunk)
{
    if (trail->bits.decalCount == 0)
    {
        AddDecalFromDescriptor(frame, chunk);
        return;
    }

    for (u32 index = 0; index < trail->bits.decalCount; index++)
    {
        Matrix4x4 spread = *frame;
        Vector4 offset = {0.0f, 0.0f, 0.0f, 1.0f};
        f32 range = trail->spacing;
        f32 x = RandomSigned() * range;
        RandomSigned();
        f32 z = RandomSigned() * range;
        offset.x = offset.x + x;
        offset.y = offset.y + 0.0f;
        offset.z = offset.z + z;
        spread.m[PositionRow][0] = spread.m[PositionRow][0] + offset.x;
        spread.m[PositionRow][1] = spread.m[PositionRow][1] + offset.y;
        spread.m[PositionRow][2] = spread.m[PositionRow][2] + offset.z;
        AddDecalFromDescriptor(&spread, chunk);
    }
}

u32 TrailAnimationRestarted(const TrailArguments* trail, TimeClock*, ObjectNode* node)
{
    s32* time = node->particleTrails->time;
    auto* model = static_cast<ModelNode*>(GetGameNode(&node->owner->nodes, NodeModel));
    if (model->animator == nullptr)
    {
        return 0;
    }

    if (!(GetAnimationProgress(model->animator, OgiAnimator::RootJoint) < trail->progress))
    {
        *time = 0;
        return 0;
    }

    if (*time != 0)
    {
        return 0;
    }

    *time = 1;
    return 1;
}

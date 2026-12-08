#pragma once

#include "abi.h"
#include "common.h"
#include "game/array.h"
#include "game/instances.h"
#include "game/math.h"
#include "game/string.h"

class LayoutPath;
class NodeController;
class PropertyHolder;
struct AiPath;
struct AiPosition;
class Agent;
struct BehaviourRunner;
struct CollisionSurface;
struct ControlPacket;
struct GameObject;
struct LayoutPosition;
struct ObjectPlace;
struct Reference;
struct DynamicBody;
struct RigidBody;
struct Route;
struct ScriptStarter;
struct TimeClock;

enum Designator : u32
{
    FirstDesignator = 0xDE,
    DesignatesLinkedById = 0xDF,
    DesignatesNextStep = 0xEF,
    DesignatesItself = 0xF0,
    DesignatesPlayer = 0xF2,
    DesignatesOriginator = 0xF4,
    DesignatesHeadTarget = 0xF5,
    DesignatesStoredPosition = 0xF6,
    DesignatesAgentRef2 = 0xF7,
    DesignatesAgentRef1 = 0xF8,
    DesignatesPreviousStep = 0xF9,
    DesignatesCurrentStep = 0xFA,
    DesignatesFocus = 0xFB,
    DesignatesFocusPosition = 0xFC,
    DesignatesNextKey = 0xFD,
    DesignatesCurrentKey = 0xFE,
    DesignatesNone = 0xFF,
};

enum DesignatorSlot : u32
{
    SlotFocus = 0,
    SlotAgentRef1 = 1,
    SlotAgentRef2 = 2,
    SlotStoredPosition = 3,
};

union MotionStateBits
{
    u32 value;
    struct
    {
        u32 translationDone : 1;
        u32 rotationDone : 1;
        u32 unused2 : 1;
        u32 unused3 : 1;
        u32 unused4 : 1;
        u32 unused5 : 27;
    };
};
CHECK_SIZE(MotionStateBits, 4);

struct MotionState
{
    f32 duration;
    f32 inverseDuration;
    MotionStateBits bits;
    f32 speed;
    f32 chaseSpeed;
    u8 unused14[0xC];
    Vector4 velocity;
    Vector4 startVelocity;
    f32 turnSpeed;
    u8 unused44[0xC];
    Vector4 turn;

    static MotionState* Construct(MotionState* state) RETAIL(FUN_0020ee90);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0020eeb8);
    void Reset() RETAIL(FUN_0020eee0);
    void Stop() RETAIL(FUN_0020f0a0);
};
CHECK_OFFSET(MotionState, velocity, 0x20);
CHECK_OFFSET(MotionState, turnSpeed, 0x40);
CHECK_SIZE(MotionState, 0x60);

struct Translator
{
    Vector4 start;
    Vector4 target;
    Vector4 direction;
    u8 unused30[0x10];
    Vector4 wander;
    MotionState* motion;
    f32 distance;
    u8 unused58[8];

    static Translator* Construct(Translator* translator) RETAIL(FUN_0020edd0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0020edf8);
    void Reset() RETAIL(FUN_0020ee20);
};
CHECK_OFFSET(Translator, motion, 0x50);
CHECK_SIZE(Translator, 0x60);

struct Rotator
{
    MotionState* motion;
    u8 unused04[0xC];
    Vector4 start;
    Vector4 target;
    Vector4 unused30;

    static Rotator* Construct(Rotator* rotator) RETAIL(FUN_0020f9b8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0020f9e0);
    void Reset() RETAIL(FUN_0020fa08);
};
CHECK_SIZE(Rotator, 0x40);

union PhysicsBits
{
    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 negativeDeceleration : 1;
        u32 unused2 : 4;
        u32 unused6 : 26;
    };
};
CHECK_SIZE(PhysicsBits, 4);

struct Physics
{
    enum Kind : u32
    {
        KindSpring = 0,
        KindMade = 1,
        KindChase = 3,
    };

    u8 unused00[0x20];
    Vector4 velocity;
    Vector4 unused30;
    f32 parameters[4];
    MotionState* motion;
    u32 unused54;
    PhysicsBits bits;
    u32 unused5C;

    static Physics* Construct(Physics* physics) RETAIL(FUN_0020f878);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0020f8a0);
    void Reset() RETAIL(FUN_0020f8c8);
};
CHECK_OFFSET(Physics, parameters, 0x40);
CHECK_OFFSET(Physics, bits, 0x58);
CHECK_SIZE(Physics, 0x60);

enum PositionSpace : u32
{
    SpaceWorld = 0,
    SpaceStart = 1,
    SpaceOwn = 2,
    SpaceTarget = 3,
    SpaceTracked = 4,
    SpaceRigidBody = 5,
    SpaceNone = 6,
    SpaceStored = 7,
};

union MotionBlockMotion
{
    static constexpr u32 CycleShift = 3;
    static constexpr u32 CycleMask = 0x7;
    static constexpr u32 SignShift = 20;
    static constexpr u32 SignMask = 0x3;
    static constexpr u32 RandomPhaseXMask = 0x10000;

    u32 value;
    struct
    {
        u32 space : 3;
        u32 cycleX : 3;
        u32 cycleY : 3;
        u32 cycleZ : 3;
        u32 turns : 1;
        u32 fades : 1;
        u32 putsBackStuck : 1;
        u32 facesMove : 1;
        u32 randomPhaseX : 1;
        u32 randomPhaseY : 1;
        u32 randomPhaseZ : 1;
        u32 unused19 : 1;
        u32 signX : 2;
        u32 signY : 2;
        u32 signZ : 2;
        u32 roll : 2;
        u32 kind : 3;
        u32 unused31 : 1;
    };

    u32 CycleOf(u32 axis) const
    {
        return value >> (CycleShift + 3 * axis) & CycleMask;
    }

    u32 SignOf(u32 axis) const
    {
        return value >> (SignShift + 2 * axis) & SignMask;
    }

    bool StartsAtRandom(u32 axis) const
    {
        return (value & RandomPhaseXMask << axis) != 0;
    }
};
CHECK_SIZE(MotionBlockMotion, 4);

enum CycleSource : u32
{
    OwnCycles = 0,
    FocusCycles = 1,
    AttachedCycles = 2,
};

union MotionBlockFlags
{
    static constexpr u32 CyclesAboutXMask = 0x8;

    u32 value;
    struct
    {
        u32 cycleSource : 3;
        u32 cyclesAboutX : 1;
        u32 cyclesAboutY : 1;
        u32 cyclesAboutZ : 1;
        u32 spinsBySize : 1;
        u32 growsIn : 1;
        u32 hasCenterOfMass : 1;
        u32 facesTracked : 1;
        u32 uprightsLaunched : 1;
        u32 holdsTouched : 1;
        u32 holdsAgentRef1 : 1;
        u32 sticky : 1;
        u32 followedWhenTouched : 1;
        u32 keepsStepping : 1;
        u32 sendsTouches : 1;
        u32 unused17 : 15;
    };

    bool CyclesAbout(u32 axis) const
    {
        return (value & CyclesAboutXMask << axis) != 0;
    }
};
CHECK_SIZE(MotionBlockFlags, 4);

union MotionBlockBody
{
    static constexpr u32 HingesMask = 0x7;

    u32 value;
    struct
    {
        u32 hingeX : 1;
        u32 hingeY : 1;
        u32 hingeZ : 1;
        u32 noCollisions : 1;
        u32 slowedAxis : 2;
        u32 constraint : 4;
        u32 unused10 : 1;
        u32 substeps : 3;
        u32 pushedByVolumes : 1;
        u32 neverPutBack : 1;
        u32 pushable20 : 1;
        u32 pushable40 : 1;
        u32 limitsTurn : 1;
        u32 floats : 1;
        u32 unused20 : 12;
    };
};
CHECK_SIZE(MotionBlockBody, 4);

union CoverSearch
{
    u16 value;
    struct
    {
        u16 kind : 5;
        u16 unused5 : 11;
    };
};
CHECK_SIZE(CoverSearch, 2);

struct MotionBlock
{
    enum Cycle : u32
    {
        CycleSine = 1,
        CycleSquare = 2,
        CycleSquareToo = 3,
        CycleRandom = 4,
        CycleAngle = 5,
    };

    enum Sign : u32
    {
        SignNegative = 1,
        SignPositive = 2,
    };

    enum Kind : u32
    {
        KindCycles = 0,
        KindBody = 1,
        KindBall = 2,
        KindGrabber = 3,
        KindCover = 4,
    };

    enum Roll : u32
    {
        RollFaces = 0,
        RollY = 1,
        RollX = 2,
        RollSpin = 3,
    };

    enum Constraint : u32
    {
        ConstraintFixed = 1,
        ConstraintLine = 2,
        ConstraintPlane = 3,
    };

    enum GivenKind : u32
    {
        GivenHingeX = 4,
        GivenHingeY = 5,
        GivenHingeZ = 6,
        GivenOddConstraint = 7,
    };

    static constexpr u16 SearchInBox = 1;
    static constexpr u8 MoverOwnInstance = 0xFF;

    union
    {
        f32 values[15];
        struct
        {
            f32 cycleRates[3];
            f32 cycleRanges[3];
            f32 cyclePhases[3];
            f32 spinDegrees;
            f32 fadeRate;
            f32 duration;
            u8 mover;
        };
        struct
        {
            f32 drag;
            f32 slowing;
            f32 size;
            f32 gravity;
            f32 friction;
            f32 spinFriction;
            f32 restitution;
            f32 lengthDrag;
            f32 springDamping;
            f32 springStiffness;
            f32 springAcross;
            u8 unused2C[4];
            f32 centerOfMass[3];
        };
        struct
        {
            CoverSearch search;
            u8 unused02[2];
            f32 halfWidth;
            f32 halfHeight;
            f32 exposureWeight;
            f32 distanceWeight;
        };
    };
    f32 grabStrength;
    f32 holdStrength;
    f32 knockScale;
    f32 turnStrength;
    f32 constraint[4];
    MotionBlockBody body;
    f32 mass;
    f32 turnLimit;
    MotionBlockMotion motion;
    MotionBlockFlags flags;
    u32 stickyKinds;
    f32 stickyStrength;
    u32 touchMessage;
    u32 stickyMessage;
    u16 stickyObject;
    u8 unused82[2];
    struct ObjectNode* node;
};
CHECK_OFFSET(MotionBlock, cycleRanges, 0xC);
CHECK_OFFSET(MotionBlock, spinDegrees, 0x24);
CHECK_OFFSET(MotionBlock, mover, 0x30);
CHECK_OFFSET(MotionBlock, springAcross, 0x28);
CHECK_OFFSET(MotionBlock, centerOfMass, 0x30);
CHECK_OFFSET(MotionBlock, distanceWeight, 0x10);
CHECK_OFFSET(MotionBlock, grabStrength, 0x3C);
CHECK_OFFSET(MotionBlock, turnStrength, 0x48);
CHECK_OFFSET(MotionBlock, body, 0x5C);
CHECK_OFFSET(MotionBlock, mass, 0x60);
CHECK_OFFSET(MotionBlock, motion, 0x68);
CHECK_OFFSET(MotionBlock, touchMessage, 0x78);
CHECK_OFFSET(MotionBlock, flags, 0x6C);
CHECK_SIZE(MotionBlock, 0x88);

union TrajectoryBits
{
    u32 value;
    struct
    {
        u32 count : 16;
        u32 unused16 : 1;
        u32 madeBody : 1;
        u32 unused18 : 1;
        u32 unused19 : 1;
        u32 cycleSource : 3;
        u32 unused23 : 9;
    };
};
CHECK_SIZE(TrajectoryBits, 4);

struct Trajectory
{
    struct ObjectNode* node;
    u8 unused04[0xC];
    Vector4 move;
    Vector4 turn;
    s32 turnAngles[3];
    u8 unused3C[4];
    Vector4 lastPosition;
    Vector4 position;
    Vector4 rotation;
    s32 angles[3];
    u8 unused7C[4];
    Vector4 reach;
    union
    {
        f32 rollRate;
        f32 farDistance;
    };
    u8 unused94[0xC];
    Vector4 axisX;
    Vector4 axisZ;
    Vector4 axisY;
    struct AiPosition* cover;
    u32 unusedD4;
    struct Route* coverRoute;
    f32 coverScore;
    MotionBlock* followed;
    s32 cycles[3];
    s32 wobblePhases[3];
    f32 motionFloats[3];
    TrajectoryBits bits;
    u32 startTime;
};
CHECK_OFFSET(Trajectory, move, 0x10);
CHECK_OFFSET(Trajectory, turnAngles, 0x30);
CHECK_OFFSET(Trajectory, lastPosition, 0x40);
CHECK_OFFSET(Trajectory, reach, 0x80);
CHECK_OFFSET(Trajectory, rollRate, 0x90);
CHECK_OFFSET(Trajectory, axisX, 0xA0);
CHECK_OFFSET(Trajectory, cover, 0xD0);
CHECK_OFFSET(Trajectory, coverScore, 0xDC);
CHECK_OFFSET(Trajectory, followed, 0xE0);
CHECK_OFFSET(Trajectory, motionFloats, 0xFC);
CHECK_OFFSET(Trajectory, bits, 0x108);
CHECK_SIZE(Trajectory, 0x110);

union ParticleTrailsBits
{
    u32 value;
    struct
    {
        u32 count : 5;
        u32 measuresTurn : 1;
        u32 unused6 : 26;
    };
};
CHECK_SIZE(ParticleTrailsBits, 4);

struct ParticleTrails
{
    static constexpr u32 MostTrails = 8;

    struct TrailArguments* trails[MostTrails];
    s32 emitters[MostTrails];
    s32 times[MostTrails];
    ParticleTrailsBits bits;
    f32 strength;
    s32* time;

    static ParticleTrails* Construct(ParticleTrails* trails) RETAIL(FUN_00240240);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002402b8);
    u32 Add(const void* arguments) RETAIL(FUN_00240350);
    void RemoveKind(u32 kind) RETAIL(FUN_002404c8);
    u32 RemoveSlot(u32 index) RETAIL(FUN_00240568);
    void Reset() RETAIL(FUN_00240488);
    void ChangeChunk(struct ChunkData* from, struct ChunkLinkData* link) RETAIL(FUN_00240648);
};
CHECK_SIZE(ParticleTrails, 0x6C);

enum RigidBodyKind : u32
{
    BodyKindNone = 0,
    BodyKindPlain = 1,
    BodyKindUpright = 5,
    BodyKindSlide = 6,
    BodyKindAxisBox = 8,
    BodyKindSphere = 9,
    BodyKindCuboid = 10,
    BodyKindSimplex = 11,
    FirstPhysicsBodyKind = BodyKindSphere,
};

constexpr u32 RigidBodyMassProperty = 0;

enum RigidBodyLaunch : u32
{
    NoLaunch = 0,
    VerticalLaunch = 1,
};

union ObjectRigidBodyBits
{
    static constexpr u64 KindsMask = u64{0xFF} << 32;
    static constexpr u32 Launched = 2;

    u64 value;
    struct
    {
        u64 unused0 : 32;
        u64 motionKind : 4;
        u64 collisionKind : 4;
        u64 launch : 2;
        u64 noWorldCollisions : 2;
        u64 inFirstList : 1;
        u64 dragged : 1;
        u64 gripped : 1;
        u64 ownRestitution : 1;
        u64 sizeGiven : 1;
        u64 falls : 1;
        u64 unused50 : 1;
        u64 touchingInstance : 1;
        u64 touchingWorld : 1;
        u64 touching : 1;
        u64 releasedAtRest : 1;
        u64 immovable : 1;
        u64 moving : 1;
        u64 stopsAtRest : 1;
        u64 turning : 1;
        u64 steersItself : 1;
        u64 slopeLimited : 1;
        u64 ownNormalRate : 1;
        u64 ownLengthDrag : 1;
        u64 unused63 : 1;
    };
};
CHECK_SIZE(ObjectRigidBodyBits, 8);

enum MagnetWay : u32
{
    MagnetFromBody = 0,
    MagnetAlongZAxis = 1,
};

enum MagnetStrength : u32
{
    MagnetEven = 1,
    MagnetMode2 = 2,
};

union ObjectRigidBodyState
{
    static constexpr u32 MostSteps = 0xF;
    static constexpr u32 RideLostSteps = 5;

    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 onGround : 1;
        u32 unused2 : 1;
        u32 unused3 : 1;
        u32 followsSurface : 1;
        u32 againstWall : 1;
        u32 magnetStrength : 2;
        u32 magnetWay : 2;
        u32 outOfAction : 1;
        u32 launchSteps : 4;
        u32 rideSteps : 4;
        u32 unused19 : 1;
        u32 touchedMessageSurface : 1;
        u32 impulseCapped : 1;
        u32 impulseFixed : 1;
        u32 pushedByVolumes : 1;
        u32 touched : 1;
        u32 tellsWaterTouches : 1;
        u32 unused26 : 6;
    };
};
CHECK_SIZE(ObjectRigidBodyState, 4);

struct ObjectRigidBody
{
    static constexpr u16 NoFirstIndex = 0xFFFF;
    static constexpr u8 NoSecondIndex = 0xFF;
    static constexpr f32 RestingSpeedSquared = Rounded(0.001);

    u8 unused00[0x40];
    Vector4 contactNormal;
    Vector4 contactSum;
    f32 contactCount;
    u8 unused64[0x70 - 0x64];
    Vector4 ridePosition;
    ReferencedObject* object;
    struct MovementNode* rideMovement;
    ObjectRigidBodyBits bits;
    ObjectRigidBodyState state;
    struct ObjectNode* node;
    f32 sizes[2];
    f32 widthScale;
    f32 gravity;
    f32 drag;
    f32 lengthDrag;
    f32 friction;
    f32 restitution;
    f32 size;
    f32 impulseLength;
    f32 untouchedTime;
    f32 unusedC4;
    f32 grip;
    f32 unusedCC;
    struct CollisionCache* cache;
    DynamicBody* physicsBody;
    struct ChunkRigidBodies* chunkBodies;
    u16 firstIndex;
    u8 secondIndex;
};
CHECK_OFFSET(ObjectRigidBody, contactSum, 0x50);
CHECK_OFFSET(ObjectRigidBody, contactCount, 0x60);
CHECK_OFFSET(ObjectRigidBody, ridePosition, 0x70);
CHECK_OFFSET(ObjectRigidBody, rideMovement, 0x84);
CHECK_OFFSET(ObjectRigidBody, bits, 0x88);
CHECK_OFFSET(ObjectRigidBody, state, 0x90);
CHECK_OFFSET(ObjectRigidBody, node, 0x94);
CHECK_OFFSET(ObjectRigidBody, widthScale, 0xA0);
CHECK_OFFSET(ObjectRigidBody, gravity, 0xA4);
CHECK_OFFSET(ObjectRigidBody, impulseLength, 0xBC);
CHECK_OFFSET(ObjectRigidBody, grip, 0xC8);
CHECK_OFFSET(ObjectRigidBody, unusedCC, 0xCC);
CHECK_OFFSET(ObjectRigidBody, physicsBody, 0xD4);
CHECK_OFFSET(ObjectRigidBody, secondIndex, 0xDE);
CHECK_SIZE(ObjectRigidBody, 0xE0);

struct ChunkRigidBodies
{
    static constexpr u16 MostBodies = 0xFF;

    u16 secondCount;
    u16 firstCount;
    ObjectRigidBody* first[256];
    ObjectRigidBody* second[255];
};
CHECK_SIZE(ChunkRigidBodies, 0x800);

union HeadTrackingSettingsBits
{
    u32 value;
    struct
    {
        u32 joint : 8;
        u32 secondJoint : 8;
        u32 exitPoint : 8;
        u32 steering : 2;
        u32 ignoresNoises : 1;
        u32 unused27 : 1;
        u32 unused28 : 4;
    };
};
CHECK_SIZE(HeadTrackingSettingsBits, 4);

struct HeadTrackingSettings
{
    enum Steering : u32
    {
        SteersInstance = 1,
        SteersFacing = 2,
    };

    u32 unused00;
    f32 range;
    f32 stiffness;
    s32 negativePitch;
    s32 positivePitch;
    s32 yawLimit;
    f32 direction[3];
    u32 unused24[6];
    HeadTrackingSettingsBits bits;
    f32 damping;
    u32 unseenLimit;
};
CHECK_OFFSET(HeadTrackingSettings, bits, 0x3C);
CHECK_SIZE(HeadTrackingSettings, 0x48);

union HeadTrackingState
{
    static constexpr u32 LimitsMask = 0x1F000000;

    u32 value;
    struct
    {
        u32 joint : 8;
        u32 secondJoint : 8;
        u32 exitPoint : 8;
        u32 limited : 1;
        u32 yawBelow : 1;
        u32 yawAbove : 1;
        u32 pitchBelow : 1;
        u32 pitchAbove : 1;
        u32 returning : 1;
        u32 hooked : 1;
        u32 unused31 : 1;
    };
};
CHECK_SIZE(HeadTrackingState, 4);

union HeadTrackingFlags
{
    u64 value;
    struct
    {
        u64 unused0 : 1;
        u64 tracking : 1;
        u64 stops : 1;
        u64 hasTarget : 1;
        u64 agentTurns : 1;
        u64 ignoredByLook : 1;
        u64 unused6 : 58;
    };
};
CHECK_SIZE(HeadTrackingFlags, 8);

struct HeadTracking
{
    const GccVTableEntry* vtable;
    struct ObjectNode* node;
    f32 pitch;
    f32 yaw;
    f32 pitchSpeed;
    f32 yawSpeed;
    f32 maxPitch;
    f32 minPitch;
    f32 maxYaw;
    s32 pitchAngle;
    s32 yawAngle;
    s32 rollAngle;
    u8 unused30[0x10];
    Matrix4x4 matrix;
    Vector4 direction;
    Vector4 unused90;
    HeadTrackingState bits;
    f32 stiffness;
    f32 damping;
    u32 unusedAC;
    Reference* target;
    Reference* remembered;
    Reference* last;
    const HeadTrackingSettings* settings;
    u32 time;
    f32 unusedC4;
    f32 weight;
    f32 rememberedWeight;
    HeadTrackingFlags flags;

    static HeadTracking* ConstructTurner(HeadTracking* tracking, struct ObjectNode* node) RETAIL(FUN_00236d00);
    static HeadTracking* Construct(HeadTracking* tracking, struct ObjectNode* node) RETAIL(FUN_00237288);
    u32 PoseJoint(struct JointAnimator* animator, Matrix4x4* jointMatrix) RETAIL(FUN_00237138);
};
CHECK_OFFSET(HeadTracking, pitchAngle, 0x24);
CHECK_OFFSET(HeadTracking, matrix, 0x40);
CHECK_OFFSET(HeadTracking, bits, 0xA0);
CHECK_OFFSET(HeadTracking, stiffness, 0xA4);
CHECK_OFFSET(HeadTracking, damping, 0xA8);
CHECK_OFFSET(HeadTracking, settings, 0xBC);
CHECK_OFFSET(HeadTracking, weight, 0xC8);
CHECK_SIZE(HeadTracking, 0xE0);
CHECK_OFFSET(HeadTracking, target, 0xB0);
CHECK_OFFSET(HeadTracking, flags, 0xD0);

union PerceptionSenseBits
{
    u32 value;
    struct
    {
        u32 kind : 3;
        u32 noticesPlayer : 1;
        u32 unused4 : 28;
    };
};
CHECK_SIZE(PerceptionSenseBits, 4);

struct PerceptionSense
{
    enum Kind : u32
    {
        KindInstances = 0,
        KindRising = 1,
        KindSpeed = 2,
        KindUnused = 3,
    };

    static constexpr f32 DecayShare = Rounded(0.3);

    PerceptionSenseBits bits;
    f32 divisor;
    u32 kinds;
    u16 objects[8];
    u8 objectCount;
    u8 unused1D[3];
    f32 radius;
    f32 falloff;
    f32 decay;
    f32 interval;
    f32 lowest;
    f32 highest;
    f32 speedScale;
    f32 attentionWeight;
};
CHECK_OFFSET(PerceptionSense, objectCount, 0x1C);
CHECK_OFFSET(PerceptionSense, radius, 0x20);
CHECK_OFFSET(PerceptionSense, interval, 0x2C);
CHECK_OFFSET(PerceptionSense, attentionWeight, 0x3C);

union PerceptionBits
{
    u64 value;
    struct
    {
        u64 count : 4;
        u64 unused4 : 60;
    };
};
CHECK_SIZE(PerceptionBits, 8);

struct Perception
{
    static constexpr u32 MostSenses = 8;

    PerceptionSense* senses[MostSenses];
    f32 levels[MostSenses];
    u8 on[MostSenses];
    u32 times[MostSenses];
    u8 unused68[8];
    Vector4 direction;
    PerceptionBits bits;
    u8 unused88[8];
};
CHECK_OFFSET(Perception, on, 0x40);
CHECK_OFFSET(Perception, times, 0x48);
CHECK_OFFSET(Perception, direction, 0x70);
CHECK_OFFSET(Perception, bits, 0x80);
CHECK_SIZE(Perception, 0x90);

union WaypointFlags
{
    u8 value;
    struct
    {
        u8 backwards : 1;
        u8 stopped : 1;
        u8 unused2 : 1;
        u8 wrapped : 1;
        u8 unused4 : 4;
    };
};
CHECK_SIZE(WaypointFlags, 1);

struct Waypoints
{
    static constexpr u8 NoKey = 0xFF;
    static constexpr u8 NoRouteStep = 0xFF;

    PointerArray<LayoutPosition> positions;
    PointerArray<LayoutPath> paths;
    Vector4 pathDirection;
    f32 pathParameter;
    Route* route;
    AiPath* routePath;
    u8 routeIndex;
    u8 unused3D[3];
    WaypointFlags flags;
    u8 keyCount;
    u8 pathCount;
    u8 pathIndex;
    u8 key;
    u8 firstKey;
    u8 lastKey;
    u8 unused47;
    u8 unused48[8];

    static Waypoints* Construct(Waypoints* waypoints) RETAIL(FUN_0020f0f0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0020f160);
    void Reset() RETAIL(FUN_0020f1d0);
    void AddPosition(LayoutPosition* position) RETAIL(FUN_0020f448);
    void AddPath(LayoutPath* path) RETAIL(FUN_0020f360);
    void NextKey() RETAIL(FUN_0020f5b0);
    void PreviousKey() RETAIL(FUN_0020f5f8);
    void SetRoute(Route* route) RETAIL(FUN_0020f2d8);
    void ReleaseRoute() RETAIL(FUN_0020f758);
    void ClearRoute() RETAIL(FUN_0020f268);
    void NextRouteStep() RETAIL(FUN_0020f6d0);
    void PreviousRouteStep() RETAIL(FUN_0020f640);
    void RestartRoute() RETAIL(FUN_0020f6b0);
};
CHECK_OFFSET(Waypoints, route, 0x34);
CHECK_OFFSET(Waypoints, flags, 0x40);
CHECK_SIZE(Waypoints, 0x50);

union ObjectNodeFlags
{
    static constexpr u32 FocusMask = 0x3;

    u32 value;
    struct
    {
        u32 focusInstance : 1;
        u32 focusPosition : 1;
        u32 falls : 1;
        u32 updated : 1;
        u32 unused4 : 1;
        u32 handledEvent : 1;
        u32 riding : 1;
        u32 unused7 : 1;
        u32 keepsParticles : 1;
        u32 keepsTrajectory : 1;
        u32 unused10 : 1;
        u32 unused11 : 1;
        u32 unused12 : 1;
        u32 storedPosition : 1;
        u32 seeksContact : 1;
        u32 searchEnded : 1;
        u32 foundCover : 1;
        u32 noCover : 1;
        u32 movesStoredPlace : 1;
        u32 unused19 : 1;
        u32 keepsAgentRef2 : 1;
        u32 unused21 : 1;
        u32 keepsPerception : 1;
        u32 pinned : 1;
        u32 moves : 1;
        u32 accelerates : 1;
        u32 unused26 : 6;
    };
};
CHECK_SIZE(ObjectNodeFlags, 4);

struct ObjectNodeBase : GameNode
{
    enum Slot : u32
    {
        ReleasePartsUnlessUnloadingSlot = 11,
        SetAgentSlot = 12,
        ResetSlot = 13,
        TakesPacketsSlot = 15,
        UnpinCollisionSlot = 16,
        PinCollisionSlot = 17,
        StartBehaviourSlot = 18,
        TriggerMessageSlot = 19,
        DoNothingSlot = 20,
        StopRunnersSlot = 21,
        RunnerFinishedSlot = 22,
        AddParticleTrailSlot = 23,
        DestroyParticleTrailsSlot = 24,
        CustomSlotSlot = 25,
        LaunchSlot = 26,
        PushSlot = 27,
        CollidedSlot = 28,
        LandedSlot = 29,
        LandedHardSlot = 30,
        ScrapedSlot = 31,
        BumpedSlot = 32,
        ForgetDesignatorSlot = 34,
        ReleasePartsSlot = 35,
        GetDesignatorSlot = 36,
        GetDesignatorPositionSlot = 37,
        SetDesignatorPositionSlot = 38,
        SetDesignatorSlot = 39,
        HasNoTrackedSoundSlot = 40,
        CodeModelKindSlot = 41,
        PacketEndedSlot = 42,
        PacketStartedSlot = 43,
        StopSoundSlot = 44,
    };

    static constexpr u8 NoRank = 0xFF;

    u8 unused18[8];
    Vector4 middle;
    union
    {
        InstanceContext* focusInstance;
        Vector4 focusPosition;
    };
    InstancePlacement information;
    InstancePlacement* ownInformation;
    InstancePlacement* informationPointer;
    GameObject* object;
    u16 ownObjectId;
    u8 unused7E[2];
    PropertyHolder* properties;
    Agent* agent;
    ObjectNodeFlags flags;
    u8 rank;
    u8 unused8D;
    u16 message;
    InstanceContext* messageSender;
    u32 messageTime;
    GameNode* sourceNode;
    u32 unused9C;
    BehaviourRunner* runners[2];
    u32 unusedA8;
    InstanceContext* tracked;
    Vector4 frameStart;
    Vector4 frameMove;

    static ObjectNodeBase* Construct(ObjectNodeBase* node, struct ChunkEntry* chunk, u32 unused) RETAIL(FUN_0023e970);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0023ea28);
    void Reset() RETAIL(FUN_0023d238);
    void SetAgent(Agent* agent) RETAIL(FUN_0023d460);
    void ClearMessages() RETAIL(FUN_0023d328);
    u32 MessageWithin(const u32* time, f32 seconds) RETAIL_N32(SecondsSinceUserMessage);
    u32 MessageWithin(u32 message, const u32* time, f32 seconds) RETAIL_N32(UserMessageWithinSeconds);
    void DestroyRunners() RETAIL(FUN_0023eaa8);
    void DestroyPrototype(u32 destroyFlags) RETAIL(FUN_0023d290);
    static ObjectNodeBase* ConstructPrototype(ObjectNodeBase* node) RETAIL(FUN_0023d150);
    static ObjectNodeBase* ConstructPrototype(ObjectNodeBase* node, struct ChunkEntry* chunk) RETAIL(FUN_0023d1b8);
    void Bumped(InstanceContext* other, const Vector4* motion, const Vector4* normal) RETAIL(FUN_0023d490);

    void HandleEvent(Reference** event) RETAIL(FUN_0022ef00);
    u32 StartBehaviour(ScriptStarter* starter, InstanceContext* originator, u32 force, u32 slot) RETAIL(FUN_0023eb88);
    void OnTriggerMessage(u32 message) RETAIL(FUN_002346b8);
    void StopRunners(u32 release) RETAIL(FUN_0023ec28);
    GameObject* OwnObject() RETAIL(FUN_0023d3a8);

    u32 Kind() RETAIL(GetNodeIndex_0023C7A8);
    void Removed() RETAIL(FUN_0023c850);
    void Sleep() RETAIL(FUN_0023c7b0);
    void RunnerFinished() RETAIL(FUN_0023c7e8);
    u32 AddParticleTrail() RETAIL(FUN_0023c7f0);
    void DestroyParticleTrails() RETAIL(FUN_0023c7f8);
    void Launch() RETAIL(FUN_0023c808);
    void Push() RETAIL(FUN_0023c810);
    u32 Collided() RETAIL(FUN_0023c818);
    u32 Landed() RETAIL(FUN_0023c820);
    u32 LandedHard() RETAIL(FUN_0023c828);
    u32 Scraped() RETAIL(FUN_0023c830);
    void UnusedDoNothing() RETAIL(FUN_0023c838);
    void ForgetDesignator() RETAIL(FUN_0023c840);
    void ReleaseParts() RETAIL(FUN_0023c848);
    u32 GetDesignator() RETAIL(FUN_0023c8e8);
    u32 GetDesignatorPosition() RETAIL(FUN_0023c8f0);
    u32 SetDesignatorPosition() RETAIL(FUN_0023c8f8);
    u32 SetDesignator() RETAIL(FUN_0023c900);
    u32 HasNoTrackedSound() RETAIL(FUN_0023c908);
    u32 CodeModelKind() RETAIL(FUN_0023c930);
    u32 PrototypeStartBehaviour() RETAIL(FUN_0023c7c8);
    void PrototypeOnTriggerMessage() RETAIL(FUN_0023c7d0);
    void PrototypeStopRunners() RETAIL(FUN_0023c7e0);

    PropertyHolder* PacketProperties();
    InstanceContext* AwakeFocus();
};
CHECK_OFFSET(ObjectNodeBase, focusPosition, 0x30);
CHECK_OFFSET(ObjectNodeBase, object, 0x78);
CHECK_OFFSET(ObjectNodeBase, flags, 0x88);
CHECK_OFFSET(ObjectNodeBase, runners, 0xA0);
CHECK_SIZE(ObjectNodeBase, 0xD0);

union ObjectNodeReactions
{
    u64 value;
    struct
    {
        u64 splashTime : 32;
        u64 knockCountdown : 8;
        u64 passesNoises : 1;
        u64 noContactSounds : 1;
        u64 noiseMessage : 16;
        u64 unused58 : 6;
    };
};
CHECK_SIZE(ObjectNodeReactions, 8);

struct ObjectNode : ObjectNodeBase
{
    static constexpr u32 ClassId = 0x180D;
    static constexpr u8 NoContactSoundSlot = 0xFF;
    static constexpr s32 NoSurface = -1;

    Vector4 keyRotation;
    Vector4 storedPosition;
    ObjectPlace* storedPlace;
    f32 rollRadius;
    Translator* translator;
    Rotator* rotator;
    Physics* physics;
    ParticleTrails* particleTrails;
    Trajectory* trajectory;
    HeadTracking* headTracking;
    Perception* perception;
    NodeController* controller;
    InstanceContext* agentRef1;
    InstanceContext* agentRef2;
    MotionBlock* motionBlock;
    Waypoints* waypoints;
    MotionState* motion;
    ObjectRigidBody* rigidBody;
    s32 surface;
    s32 waterSurface;
    u8 unused138[8];
    Vector4 waterPoint;
    ObjectNodeReactions reactions;
    u8 playingSound;
    u8 unused159[7];
    u8 trackedSound;
    u8 unused161[3];
    s32 unused164;
    u8 contactSoundFirst;
    u8 contactSoundLast;
    u8 unused16A[2];
    f32 contactSoundValue;
    u32 lastContactTime;
    f32 countedValue;
    u8 unused178[8];

    static ObjectNode* Construct(ObjectNode* node, struct ChunkEntry* chunk, u32 waypoints, u32 unused) RETAIL(InitInstanceNodeType0);
    void Initialise(u32 waypoints) RETAIL(FUN_0022f2e8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0023d5e8);
    void ForgetStoredPosition() RETAIL(FUN_0023e7a0);
    ObjectRigidBody* RigidBody() RETAIL(FUN_0023e608);
    void ReleasePartsUnlessUnloading() RETAIL(FUN_0023d668);
    void DestroyController() RETAIL(FUN_0023e4a8);

    void SetOwner(InstanceContext* instance) RETAIL(FUN_0023d750);
    void LeftChunk(u32 why) RETAIL(FUN_0023d300);
    void Removed() RETAIL(FUN_0023d6a0);
    u32 ItemType() RETAIL(FUN_0023c7a0);
    u32 UnusedTakesPackets() RETAIL(FUN_0023c940);
    u32 TakesPackets() RETAIL(FUN_0023c948);
    u32 UnpinCollision() RETAIL(FUN_0023c7b8);
    u32 PinCollision() RETAIL(FUN_0023c7c0);
    void DoNothing() RETAIL(FUN_0023c7d8);
    u32 CustomSlot() RETAIL(FUN_0023c800);
    void UnusedDoNothing() RETAIL(FUN_0023ddd0);
    u32 HasNoTrackedSound() RETAIL(FUN_0023c998);
    u32 CodeModelKind() RETAIL(FUN_0023c950);
    void PacketStarted() RETAIL(FUN_0023e118);
    void StopSound() RETAIL(FUN_0023dc68);

    void Reset() RETAIL(FUN_0022fbf0);
    void PacketEnded(BehaviourRunner* runner) RETAIL(FUN_0023e040);
    void ResetRunners() RETAIL(FUN_0023eb00);
    void ReleaseTrajectory() RETAIL(FUN_0023e510);
    void ReleaseRigidBody() RETAIL(FUN_0023e668);
    void ReleaseAttachments() RETAIL(FUN_0023e7f0);
    void ReleasePerception() RETAIL(FUN_0023e238);
    void ReleaseStoredPlace() RETAIL(FUN_0023e7b8);
    void ReleaseHeadTracking() RETAIL(FUN_0023e270);
    void ReleaseMotionBlock() RETAIL(FUN_0023e560);
    u32 CanChangeChunk(struct ChunkData* from, struct ChunkLinkData* link) RETAIL(FUN_0023d7f0);
    void Restart(TimeClock* clock, u32 word) RETAIL(FUN_0022fd38);
    u32 Collided(void* other, const Vector4* point, const Vector4* impulse) RETAIL(FUN_0023d970);
    void HitWhileMoving(void* other, const Vector4* point, const Vector4* impulse) RETAIL(FUN_0023dcb0);
    void FollowMotionBlock(MotionBlock* block, TimeClock* clock) RETAIL(FUN_0023e308);
    void MotionBlockTouched(InstanceContext* other) RETAIL(FUN_0023bd30);
    u32 Landed(CollisionSurface* surface, const Vector4* point, const Vector4* velocity) RETAIL(OnRigidBodyLanded);
    void TouchedWater(const struct CollisionHit* hit, const Vector4* position) RETAIL(OnRigidBodyTouchedWater);
    u32 AddParticleTrail(const void* arguments) RETAIL(CreateInstanceParticle);
    void DestroyParticleTrails() RETAIL(DestroyInstanceParticles);
    InstanceContext* GetDesignator(u32 designator) RETAIL(FUN_00233e90);
    u32 GetDesignatorPosition(u32 designator, Vector4* position) RETAIL(FUN_00233fa0);
    u32 SetDesignatorPosition(u32 designator, const Vector4* position) RETAIL(FUN_002341a8);

    u32 LandedHard(CollisionSurface* surface, const Vector4* point, const Vector4* velocity) RETAIL(OnRigidBodyLandedHard);
    u32 Scraped(CollisionSurface* surface, const Vector4* point, const Vector4* velocity) RETAIL(OnRigidBodyScraped);
    void RunnerFinished() RETAIL(FUN_0023dfb0);
    void ForgetDesignator(u32 designator) RETAIL(FUN_0023e720);
    void ReleaseParts() RETAIL(FUN_0023d6c8);
    u32 SetDesignator(u32 designator, InstanceContext* instance) RETAIL(FUN_0023e868);

    u32 Update(TimeClock* clock) RETAIL(UpdateNode_0022FEE8);

    Translator* MakeTranslator();
    Rotator* MakeRotator();
    Physics* MakePhysics();
};
CHECK_OFFSET(ObjectNode, translator, 0xF8);
CHECK_OFFSET(ObjectNode, waypoints, 0x124);
CHECK_OFFSET(ObjectNode, motion, 0x128);
CHECK_SIZE(ObjectNode, 0x180);

extern "C"
{
    u32 IsWithinAiPosition(const AiPosition* position, GameNode* node) RETAIL(FUN_0022c760);
    void ThrowOverHeight(f32 gravity, f32 height, const Vector4* from, const Vector4* to, Vector4* velocity)
        RETAIL_N32(FUN_0022c870);
    void ThrowInTime(f32 gravity, f32 seconds, const Vector4* from, const Vector4* to, Vector4* velocity)
        RETAIL_N32(FUN_0022c9a0);
    f32 TurnFacingToward(f32 share, f32 upShare, InstanceContext* instance, const Vector4* target) RETAIL_N32(FUN_0022d0e0);
    void DesignatedPosition(Vector4* position, u32 space, BehaviourRunner* runner, const Vector4* offset, u32 designator,
                            u32 receiver, u32 unused = 0) RETAIL(FUN_0022d9e8);
    ObjectPlace* SpaceOfRequest(BehaviourRunner* runner, u32 space, u32 target, u32 receiver, u32 flag) RETAIL(FUN_0022e0b8);
    void SnapInstanceRotationX(f32 step, InstanceContext* instance) RETAIL_N32(FUN_0022e410);
    void SnapInstanceRotationY(f32 step, InstanceContext* instance) RETAIL_N32(FUN_0022e598);
    void SnapInstanceRotationZ(f32 step, InstanceContext* instance) RETAIL_N32(FUN_0022e730);
    void SpinAlongMove(f32 unused, f32 degreesPerUnit, ObjectNode* node, const Vector4* moved, u32 bySize)
        RETAIL_N32(FUN_0022ec40);
    void NotifyInstancesWithin(f32 radius, ObjectNode* node) RETAIL_N32(FUN_0022f018);
    void EnteredWater(ObjectNode* node, CollisionSurface* surface, const Vector4* normal) RETAIL(FUN_0022f6a8);
    void MovedInWater(ObjectNode* node, CollisionSurface* surface, const Vector4* normal) RETAIL(FUN_0022f9b0);
    void PlayContactSound(f32 strength, ObjectNode* node) RETAIL_N32(FUN_00230a28);
    void SetSoundObject(ObjectNodeBase* node, const GameObject* object) RETAIL(FUN_0023d390);
    void SetStoredPlace(ObjectNode* node, ObjectPlace* place) RETAIL(FUN_0023d8f8);
    void SetStoredPosition(ObjectNode* node, const Vector4* position) RETAIL(FUN_0023d958);
    void FollowOwnMotionBlock(ObjectNode* node) RETAIL(FUN_0023ddd8);
    void KnockNode(f32 strength, ObjectNode* node) RETAIL_N32(FUN_0023de38);
    void AddPerception(ObjectNode* node, const void* arguments) RETAIL(FUN_0023e178);
    void StopNodeSounds(ObjectNode* node) RETAIL(FUN_0023e2c0);
    void CreateHeadTracking(ObjectNode* node, const void* arguments, TimeClock* clock) RETAIL(FUN_0023e398);
    void SetContactSounds(f32 value, ObjectNode* node, u32 first, u32 last) RETAIL_N32(FUN_0023e650);
    void StopNodeMotion(ObjectNode* node) RETAIL(FUN_0023e6d8);
    ObjectNode* PacketNodeOf(InstanceContext* instance) RETAIL(FUN_0023e918);
    void* ConstructHeadTrackingSettings(void* settings) RETAIL(FUN_0023ecb0);
    void DestroyHeadTrackingSettings(void* settings, u32 destroyFlags) RETAIL(FUN_0023eda8);
    void SenseSpeed(const void* sense, TimeClock* clock, ObjectNode* node, f32* level) RETAIL(FUN_0023eec0);
    void SenseRising(const void* sense, TimeClock* clock, ObjectNode* node, f32* level) RETAIL(FUN_0023efa0);
    u32 SenseNoticesObject(const void* sense, u32 objectId) RETAIL(FUN_0023eff0);
    void SetTrailSystem(TrailArguments* trail, u32 system) RETAIL(FUN_0023f038);
    void DestroyTrailArguments(TrailArguments* trail, u32 destroyFlags) RETAIL(FUN_0023f040);
    void SetTrailPosition(u32* settings, const Vector4* position) RETAIL(FUN_0023f068);
    s32 UpdateTrail(TrailArguments* trail, ObjectNode* node, s32 emitter) RETAIL(FUN_0023f088);
    u32 TrailOnItsSurface(const TrailArguments* trail, ObjectNode* node) RETAIL(FUN_0023f1a8);
    s32 StartTrail(const TrailArguments* trail, u32 system, u32 unused, ObjectNode* node) RETAIL(FUN_0023f1d8);
    s32 StopTrail(TrailArguments* trail, s32 emitter) RETAIL(FUN_0023f290);
    MotionBlock* ConstructMotionBlock(void* memory, u32 cycling, u32 cover) RETAIL(FUN_0023f2c0);
    void DestroyMotionBlock(MotionBlock* block, u32 destroyFlags) RETAIL(FUN_0023f318);
    void SetUpMotionBlock(MotionBlock* block, u32 fallingX, u32 fallingY, u32 fallingZ, f32 duration, f32 startX, f32 startY,
                          f32 startZ) RETAIL_N32(FUN_0023f340);
    void SetMotionBlockConstraint(MotionBlock* block, u32 kind, const Vector4* vector) RETAIL(FUN_0023f570);
    void SetMotionBlockTurnLimit(f32 limit, MotionBlock* block) RETAIL_N32(FUN_0023f638);
    f32 MotionBlockFadeRate(f32 duration, u32 turns, f32 x, f32 y, f32 z) RETAIL_N32(FUN_0023f650);
    f32 MotionBlockCycleX(MotionBlock* block, const s32* angle, f32 range) RETAIL_N32(FUN_0023f6b0);
    f32 MotionBlockCycleY(MotionBlock* block, const s32* angle, f32 range) RETAIL_N32(FUN_0023f7c0);
    f32 MotionBlockCycleZ(MotionBlock* block, const s32* angle, f32 range) RETAIL_N32(FUN_0023f8d0);
    void MakeMotionBlockNormal(MotionBlock* block) RETAIL(FUN_0023f9e0);
    void StopMotionBlockSticking(MotionBlock* block, u32 keepStuck) RETAIL(FUN_0023fa10);
    void SetMotionBlockKind(MotionBlock* block, u32 kind) RETAIL(FUN_0023fa70);
    void MakePlainMotionBlock(MotionBlock* block) RETAIL(FUN_0023fa98);
    void MakeCoverMotionBlock(MotionBlock* block) RETAIL(FUN_0023fb20);
    void ResetHeadTurns(HeadTracking* tracking) RETAIL(FUN_0023fb80);
    void DestroyHeadTurner(HeadTracking* tracking, u32 destroyFlags) RETAIL(FUN_0023fbc8);
    void HookHeadTracking(HeadTracking* tracking, OgiAnimator* animator) RETAIL(FUN_0023fbf8);
    void UnhookHeadTracking(HeadTracking* tracking, OgiAnimator* animator) RETAIL(FUN_0023fc60);
    void StopHeadTracking(HeadTracking* tracking) RETAIL(FUN_0023fdd0);
    u32 AddSense(void* perception, const void* sense) RETAIL(FUN_0023fe08);
    void ConstructPerception(void* perception) RETAIL(FUN_0023fea8);
    u32 SetPerceptionWeight(f32 weight, void* perception, u32 slot) RETAIL_N32(FUN_0023ff38);
    u32 PerceptionValue(void* perception, u32 slot, f32* value) RETAIL(FUN_0023ffb0);
    u32 AddPerceptionWeight(f32 weight, void* perception, u32 slot) RETAIL_N32(FUN_00240010);
    u32 FindSense(void* perception, u32 kind, u32* index) RETAIL(FUN_002400a0);
    u32 HasSense(void* perception, u32 kind) RETAIL(FUN_002400f8);
    void TurnSenseOff(void* perception, u32 kind) RETAIL(FUN_00240150);
    void TurnSenseOn(void* perception, u32 kind) RETAIL(FUN_002401c8);
    void StartCoverSearch(Trajectory* trajectory, ObjectNode* node) RETAIL(FUN_00240730);
    void StartGrabber(Trajectory* trajectory, ObjectNode* node) RETAIL(FUN_00240790);
    void StartBall(Trajectory* trajectory, ObjectNode* node) RETAIL(FUN_00240880);
    void SlowBodyAlongAxis(f32 share, Trajectory* unused, DynamicBody* body, u32 axis) RETAIL_N32(FUN_00240948);
    void GrabTouched(f32 strength, Trajectory* trajectory, ObjectNode* node, InstanceContext* touched) RETAIL_N32(FUN_00240a78);
    void HoldWithAttachments(f32 strength, Trajectory* trajectory, ObjectNode* node) RETAIL_N32(FUN_00240b68);
}

CHECK_OFFSET(MotionState, bits, 0x8);
CHECK_OFFSET(MotionState, speed, 0xc);
CHECK_OFFSET(MotionState, chaseSpeed, 0x10);
CHECK_OFFSET(MotionState, startVelocity, 0x30);
CHECK_OFFSET(MotionState, turn, 0x50);
CHECK_OFFSET(Translator, target, 0x10);
CHECK_OFFSET(Translator, direction, 0x20);
CHECK_OFFSET(Translator, wander, 0x40);
CHECK_OFFSET(Translator, distance, 0x54);
CHECK_OFFSET(Rotator, start, 0x10);
CHECK_OFFSET(Rotator, target, 0x20);
CHECK_OFFSET(Physics, velocity, 0x20);
CHECK_OFFSET(Trajectory, position, 0x50);
CHECK_OFFSET(Trajectory, rotation, 0x60);
CHECK_OFFSET(Trajectory, angles, 0x70);
CHECK_OFFSET(Trajectory, wobblePhases, 0xF0);
CHECK_OFFSET(ParticleTrails, bits, 0x60);
CHECK_OFFSET(HeadTracking, target, 0xb0);
CHECK_OFFSET(Waypoints, paths, 0x10);
CHECK_OFFSET(Waypoints, pathDirection, 0x20);
CHECK_OFFSET(Waypoints, pathParameter, 0x30);
CHECK_OFFSET(Waypoints, routePath, 0x38);
CHECK_OFFSET(Waypoints, routeIndex, 0x3c);
CHECK_OFFSET(Waypoints, keyCount, 0x41);
CHECK_OFFSET(Waypoints, pathIndex, 0x43);
CHECK_OFFSET(Waypoints, key, 0x44);
CHECK_OFFSET(Waypoints, lastKey, 0x46);
CHECK_OFFSET(ObjectNodeBase, middle, 0x20);
CHECK_OFFSET(ObjectNodeBase, information, 0x40);
CHECK_OFFSET(ObjectNodeBase, ownInformation, 0x70);
CHECK_OFFSET(ObjectNodeBase, informationPointer, 0x74);
CHECK_OFFSET(ObjectNodeBase, ownObjectId, 0x7c);
CHECK_OFFSET(ObjectNodeBase, properties, 0x80);
CHECK_OFFSET(ObjectNodeBase, agent, 0x84);
CHECK_OFFSET(ObjectNodeBase, rank, 0x8c);
CHECK_OFFSET(ObjectNodeBase, message, 0x8e);
CHECK_OFFSET(ObjectNodeBase, messageSender, 0x90);
CHECK_OFFSET(ObjectNodeBase, messageTime, 0x94);
CHECK_OFFSET(ObjectNodeBase, sourceNode, 0x98);
CHECK_OFFSET(ObjectNodeBase, tracked, 0xac);
CHECK_OFFSET(ObjectNodeBase, frameStart, 0xb0);
CHECK_OFFSET(ObjectNodeBase, frameMove, 0xc0);
CHECK_OFFSET(ObjectNode, keyRotation, 0xd0);
CHECK_OFFSET(ObjectNode, storedPosition, 0xe0);
CHECK_OFFSET(ObjectNode, storedPlace, 0xf0);
CHECK_OFFSET(ObjectNode, rollRadius, 0xf4);
CHECK_OFFSET(ObjectNode, rotator, 0xfc);
CHECK_OFFSET(ObjectNode, physics, 0x100);
CHECK_OFFSET(ObjectNode, particleTrails, 0x104);
CHECK_OFFSET(ObjectNode, trajectory, 0x108);
CHECK_OFFSET(ObjectNode, headTracking, 0x10c);
CHECK_OFFSET(ObjectNode, perception, 0x110);
CHECK_OFFSET(ObjectNode, controller, 0x114);
CHECK_OFFSET(ObjectNode, agentRef1, 0x118);
CHECK_OFFSET(ObjectNode, agentRef2, 0x11c);
CHECK_OFFSET(ObjectNode, motionBlock, 0x120);
CHECK_OFFSET(ObjectNode, rigidBody, 0x12c);
CHECK_OFFSET(ObjectNode, surface, 0x130);
CHECK_OFFSET(ObjectNode, waterSurface, 0x134);
CHECK_OFFSET(ObjectNode, waterPoint, 0x140);
CHECK_OFFSET(ObjectNode, reactions, 0x150);
CHECK_OFFSET(ObjectNode, playingSound, 0x158);
CHECK_OFFSET(ObjectNode, trackedSound, 0x160);
CHECK_OFFSET(ObjectNode, unused164, 0x164);
CHECK_OFFSET(ObjectNode, contactSoundFirst, 0x168);
CHECK_OFFSET(ObjectNode, contactSoundLast, 0x169);
CHECK_OFFSET(ObjectNode, contactSoundValue, 0x16C);
CHECK_OFFSET(ObjectNode, lastContactTime, 0x170);
CHECK_OFFSET(ObjectNode, countedValue, 0x174);

constexpr f32 DefaultLaunchGravity = 30.0f;
constexpr f32 LaunchWithDefaultGravity = -1.0f;

extern "C"
{
    u16 SoundOfSlot(struct ObjectNode* node, u32 slot) RETAIL(GetSoundID);
    void PlaySlotSound(struct ObjectNode* node, u32 slot, u32 tracked) RETAIL(FUN_0021eaa0);
    u32 JointPosition(InstanceContext* instance, u32 joint, Vector4* position, const Vector4* offset) RETAIL(FUN_0022e190);
    GameObject* SourceObject(GameNode* node) RETAIL(GetGameObjectAddress_FromInstance_);
    PropertyHolder* GetPropsHolderFromInstanceNode(GameNode* node) RETAIL(GetPropsHolderFromInstanceNode);

    void KeyRotation(const LayoutPosition* from, const LayoutPosition* to, Vector4* rotation) RETAIL(FUN_0020f7b0);
    void StartPacketMotion(BehaviourRunner* runner, TimeClock* clock) RETAIL(FUN_0020cd10);
    void SetTranslationTarget(Translator* translator, BehaviourRunner* runner, LayoutPosition* key, AiPosition* step,
                              InstanceContext* instance, Vector4* position) RETAIL(FUN_0020a728);
    void SetRotationTarget(Rotator* rotator, BehaviourRunner* runner, LayoutPosition* key, AiPosition* step, InstanceContext* instance)
        RETAIL(FUN_0020c2a0);
    void SetUpProjectile(f32 power, Physics* physics, ControlPacket* packet, PropertyHolder* properties, Vector4* direction)
        RETAIL_N32(FUN_0020be50);
    void PacketFrame(BehaviourRunner* runner, TimeClock* clock) RETAIL(FUN_0020e258);
    void CheckPacketEnd(BehaviourRunner* runner, TimeClock* clock, u32 unused, InstanceContext* leftover) RETAIL(FUN_0020eab8);
    u32 LeftSyncState(GameNode* node, u32 state) RETAIL(FUN_002347b0);
    void HoldTrajectory(Trajectory* trajectory, ObjectNode* node) RETAIL(FUN_0023b8d0);
    void FollowTarget(Translator* translator, BehaviourRunner* runner, ObjectNode* node) RETAIL(FUN_0020b130);
    u32 StepInterpolation(ObjectNode* node, BehaviourRunner* runner) RETAIL(FUN_00232e30);
    u32 StepAcceleratedInterpolation(ObjectNode* node, BehaviourRunner* runner) RETAIL(FUN_002331c0);
    void SmoothVelocity(f32 t, MotionState* motion, const Translator* translator) RETAIL_N32(FUN_0020efb8);
    u32 StepRotation(ObjectNode* node, BehaviourRunner* runner) RETAIL(FUN_00233500);
    u32 StepAcceleratedRotation(ObjectNode* node, BehaviourRunner* runner) RETAIL(FUN_00233668);
    f32 AcceleratedFraction(ObjectNode* node, ControlPacket* packet, f32 seconds) RETAIL_N32(FUN_00233768);
    u32 StepTranslation(ObjectNode* node, BehaviourRunner* runner, TimeClock* clock) RETAIL(FUN_00231050);
    void RollAlongX(f32 radius, ObjectNode* node, Vector4* moved) RETAIL_N32(FUN_0022ea88);
    void RollAlongY(f32 radius, ObjectNode* node, Vector4* moved) RETAIL_N32(FUN_0022e8c8);
    void MoveInstance(ObjectNode* node, ControlPacket* packet, const Vector4* position) RETAIL(FUN_0023ca10);
    void TurnInstance(ObjectNode* node, ControlPacket* packet, const Vector4* rotation) RETAIL(FUN_0023cbf8);
    void StepSpringPhysics(f32 elapsed, f32 damping, Physics* physics, const Vector4* force) RETAIL_N32(FUN_0020c0b0);
    u32 StepSpring(f32 elapsed, ObjectNode* node, BehaviourRunner* runner, ControlPacket* packet) RETAIL_N32(FUN_002329f0);
    u32 StepProjectile(f32 elapsed, ObjectNode* node, BehaviourRunner* runner, ControlPacket* packet) RETAIL_N32(FUN_00232728);
    u32 StepGroundChase(f32 elapsed, ObjectNode* node, BehaviourRunner* runner) RETAIL_N32(FUN_00231160);
    f32 TurnSlowedSpeed(f32 turn, Physics* physics, MotionState* motion) RETAIL_N32(FUN_0020f950);
    constexpr f32 SteerMostLean = 90.0f;
    f32 SteerTowards(f32 share, f32 lean, f32 mostLean, InstanceContext* instance, const Vector4* target) RETAIL_N32(FUN_0022d4f8);
    f32 SteerBodyTowards(f32 share, f32 lean, InstanceContext* instance, const Vector4* target, u32 facingOnly) RETAIL_N32(FUN_0022cac0);
    void RightRigidBody(f32 elapsed, ObjectRigidBody* body, Vector4* up) RETAIL_N32(FUN_0024b808);
    void HoldRigidBodyMove(ObjectRigidBody* body, Vector4* move) RETAIL(FUN_00254940);
    u32 StepAirChase(f32 elapsed, ObjectNode* node, BehaviourRunner* runner) RETAIL_N32(FUN_00231580);
    u32 StepRiddenAirChase(f32 elapsed, ObjectNode* node, BehaviourRunner* runner) RETAIL_N32(FUN_00231840);
    u32 StepClimbingChase(f32 elapsed, ObjectNode* node, BehaviourRunner* runner) RETAIL_N32(FUN_00231cc8);
    void StepParticleTrails(ParticleTrails* trails, TimeClock* clock, ObjectNode* node) RETAIL(FUN_002403d8);
    void StepTrajectory(Trajectory* trajectory, TimeClock* clock, ObjectNode* node) RETAIL(FUN_00238ed8);
    void RestartTrajectory(Trajectory* trajectory) RETAIL(FUN_0023a290);
    void TrajectoryFrame(Trajectory* trajectory, ObjectNode* node) RETAIL(FUN_0023ae68);
    void StepHeadTracking(HeadTracking* tracking, TimeClock* clock, ObjectNode* node) RETAIL(FUN_00237448);
    void StepPerception(void* perception, TimeClock* clock, ObjectNode* node) RETAIL(FUN_00238050);
    Trajectory* ConstructTrajectory(Trajectory* trajectory) RETAIL(FUN_00238318);
    void StartFollowing(Trajectory* trajectory, MotionBlock* block, TimeClock* clock, ObjectNode* node) RETAIL(FUN_00238370);
    void GatherCoverPositions(Trajectory* trajectory, ObjectNode* node) RETAIL(FUN_00238708);
    void SetUpTrajectoryBody(Trajectory* trajectory, ObjectRigidBody* body) RETAIL(FUN_00238aa8);
    void UpdateParticleTrails(ParticleTrails* trails, void* node) RETAIL(FUN_002381a8);
    void SenseInstances(const void* sense, TimeClock* unused, ObjectNode* node, f32* level, Vector4* direction)
        RETAIL(FUN_00234ac8);
    u32 NoticedInstances(const void* sense, ObjectNode* node, InstanceContext** noticed) RETAIL(FUN_002349c0);
    u32 InstancesInSenseRange(const void* sense, ObjectNode* node, InstanceContext** found, u32 kinds) RETAIL(FUN_002348b8);
    f32 InstanceAttention(const void* sense, ObjectNode* node, InstanceContext* instance) RETAIL(FUN_00234e70);
    s32 StepTrail(struct TrailArguments* trail, TimeClock* clock, ObjectNode* node, s32 emitter) RETAIL(FUN_002352b0);
    void LeaveTrailDecals(const struct TrailArguments* trail, const Matrix4x4* frame, struct ChunkData* chunk)
        RETAIL(FUN_00236090);
    u32 TrailAnimationRestarted(const struct TrailArguments* trail, TimeClock* clock, ObjectNode* node) RETAIL(FUN_00236220);
    void SetUpHeadTracking(HeadTracking* tracking, const HeadTrackingSettings* settings, TimeClock* clock, ObjectNode* node)
        RETAIL(FUN_002372f8);
    void StartHeadTracking(HeadTracking* tracking, ObjectNode* node) RETAIL(FUN_00237cc0);
    u32 TurnHead(HeadTracking* tracking, InstanceContext* instance, const Vector4* target) RETAIL(FUN_00236de8);
    u32 HeadTrackingIdle(HeadTracking* tracking, TimeClock* clock, InstanceContext* instance) RETAIL(FUN_00237a60);
    void LetGoOfHeadTarget(HeadTracking* tracking, u32 stops) RETAIL(FUN_00237a70);
    void HearNoise(HeadTracking* tracking, const struct NoiseEvent* noise, ObjectNode* node) RETAIL(FUN_00237b10);
    f32 StepCycleX(f32 elapsed, f32 amplitude, const MotionBlock* block, s32* angle) RETAIL_N32(FUN_00236418);
    f32 StepCycleY(f32 elapsed, f32 amplitude, const MotionBlock* block, s32* angle) RETAIL_N32(FUN_002365a0);
    f32 StepCycleZ(f32 elapsed, f32 amplitude, const MotionBlock* block, s32* angle) RETAIL_N32(FUN_00236728);
    s32* CycleStart(s32* angle, MotionBlock* unused, u32 cycle, u32 falling, f32 value, f32 range) RETAIL_N32(FUN_002362a8);
    u32 SticksToMotionBlock(const MotionBlock* block, InstanceContext* instance) RETAIL(FUN_00236a48);
    void StickToMotionBlock(MotionBlock* block, InstanceContext* instance) RETAIL(FUN_002368b0);
    void ResetMotionBlock(MotionBlock* block) RETAIL(FUN_00236ab8);
    void MakeCyclingMotionBlock(MotionBlock* block) RETAIL(FUN_00236bd0);
    void StepMovement(ObjectNode* node, TimeClock* clock) RETAIL(FUN_00230e58);
    void StepRigidBody(ObjectRigidBody* body, TimeClock* clock, Vector4* move) RETAIL(FUN_0024bca0);
    void CollideRigidBodyWithInstances(ObjectRigidBody* body, Vector4* sphere) RETAIL(FUN_00247490);
    void CollideRigidBodyWithWorld(ObjectRigidBody* body) RETAIL(FUN_00249510);
    u32 CollideRigidBodies(ObjectRigidBody* body, const Vector4* sphere, const Vector4* otherSphere, ObjectRigidBody* other)
        RETAIL(FUN_002498c8);
    void ReleaseRigidBodyAtRest(ObjectNode* node) RETAIL(FUN_0023df20);
    void LetGoOfTrajectory(Trajectory* trajectory, ObjectNode* node) RETAIL(FUN_002409b0);
    void DestroyTrajectory(Trajectory* trajectory, u32 destroyFlags) RETAIL(FUN_002406d8);
    void LetGoOfHeadTracking(HeadTracking* tracking, ObjectNode* node) RETAIL(FUN_0023fd38);
    void DestroyHeadTracking(HeadTracking* tracking, u32 destroyFlags) RETAIL(FUN_0023fcd0);
    void DestroyRigidBody(ObjectRigidBody* body, u32 destroyFlags) RETAIL(FUN_00254030);
    ChunkRigidBodies* ChunkRigidBodiesOf(struct ChunkData* chunk) RETAIL(FUN_001f2480);
    u32 TakeFirstRigidBody(ChunkRigidBodies* bodies, ObjectRigidBody* body) RETAIL(FUN_00252ce0);
    u32 TakeSecondRigidBody(ChunkRigidBodies* bodies, ObjectRigidBody* body) RETAIL(FUN_00252e68);
    u32 PutFirstRigidBody(ChunkRigidBodies* bodies, ObjectRigidBody* body) RETAIL(FUN_00252c88);
    u32 PutSecondRigidBody(ChunkRigidBodies* bodies, ObjectRigidBody* body) RETAIL(FUN_00252e10);
    ChunkRigidBodies* ConstructChunkRigidBodies(void* memory) RETAIL(FUN_00252bd0);
    void CollideChunkRigidBodies(ChunkRigidBodies* bodies) RETAIL(FUN_002433e8);
    void DestroyChunkRigidBodies(ChunkRigidBodies* bodies, u32 destroyFlags) RETAIL(FUN_00252be0);
    void ReleaseChunkRigidBodies(ChunkRigidBodies* bodies) RETAIL(FUN_00252d50);
    void ReleaseAttachmentsNode(void* attachments, u32 update, u32 remove, u32 clearsLeftOut) RETAIL(FUN_00196ec8);
    void TrackHead(f32 weight, HeadTracking* tracking, InstanceContext* target, ObjectNode* node, u32 remembered)
        RETAIL_N32(FUN_00237db0);
    void LaunchNode(f32 gravity, ObjectNode* node, const Vector4* velocity) RETAIL_N32(FUN_0022f440);
    void LaunchWithMotion(f32 spinY, f32 spinX, ObjectNode* node, MotionBlock* motion, const Vector4* velocity)
        RETAIL_N32(FUN_00233988);
    void LaunchPhysicsBody(f32 spinY, f32 spinX, ObjectNode* node, const Vector4* velocity) RETAIL_N32(FUN_00233d68);
    ObjectRigidBody* ConstructRigidBody(void* memory, ObjectNode* node) RETAIL(FUN_002465a0);
    void SetRigidBodyGravity(f32 gravity, ObjectRigidBody* body) RETAIL_N32(FUN_002541e0);
    void ListRigidBodyFirst(ObjectRigidBody* body, u32 kind) RETAIL(FUN_00246c10);
    void ListRigidBodySecond(ObjectRigidBody* body, u32 kind) RETAIL(FUN_00246f70);
    void ForgetFirstIndex(ObjectRigidBody* body) RETAIL(FUN_00254150);
    void ForgetSecondIndex(ObjectRigidBody* body) RETAIL(FUN_00254190);
    void DeactivateRigidBody(ObjectRigidBody* body) RETAIL(FUN_00254088);
    void StopRigidBody(ObjectRigidBody* body) RETAIL(FUN_002541b8);
    void StopRigidBodyCollisions(ObjectRigidBody* body) RETAIL(FUN_002544f8);
    void ReleasePhysicsBody(ObjectRigidBody* body) RETAIL(FUN_002545c8);
    void ClearRigidBodyGravity(ObjectRigidBody* body) RETAIL(FUN_00254260);
    void SetRigidBodyRestitution(f32 value, ObjectRigidBody* body) RETAIL_N32(FUN_002542a0);
    void SetRigidBodyDrag(f32 value, ObjectRigidBody* body) RETAIL_N32(FUN_002542e0);
    void SetRigidBodyLengthDrag(f32 value, ObjectRigidBody* body) RETAIL_N32(FUN_00254310);
    void SetRigidBodyFriction(f32 value, ObjectRigidBody* body) RETAIL_N32(FUN_00254340);
    void SetRigidBodySpinFriction(f32 value, ObjectRigidBody* body) RETAIL_N32(FUN_00254380);
    void SetRigidBodyMass(f32 mass, ObjectRigidBody* body) RETAIL_N32(FUN_002543a8);
    void SetRigidBodyCenterOfMass(ObjectRigidBody* body, const Vector4* center) RETAIL(FUN_002546f0);
    void RevertColliderMotion(ObjectRigidBody* body) RETAIL(FUN_002546a0);
    void SendImpact(f32 radius, f32 strength, InstanceContext* source, const Vector4* position) RETAIL_N32(FUN_0020a358);
    void CopyKeys(Waypoints* waypoints, const Waypoints* other) RETAIL(FUN_0020b3f0);
    void CopyPaths(Waypoints* waypoints, const Waypoints* other) RETAIL(FUN_0020b5a0);
    void RouteStepPosition(Waypoints* waypoints, Vector4* position, ObjectNode* node, u32 current, f32 corner, f32 toward,
                           f32 scatter, f32 sideways, f32 lift) RETAIL_N32(FUN_0020b6e8);
    void PushNode(f32 strength, ObjectNode* node, InstanceContext* other) RETAIL_N32(FUN_00230428);
    void PushRigidBody(ObjectRigidBody* body, const Vector4* impulse, const Vector4* point) RETAIL(FUN_0024c3f0);
    void PlaySurfaceContact(f32 intensity, ObjectNode* node, CollisionSurface* surface, u32 kind, const Vector4* point,
                            const Vector4* velocity) RETAIL_N32(PlaySurfaceContact);
    void PlaySurfaceContactHard(f32 intensity, ObjectNode* node, CollisionSurface* surface, u32 kind, const Vector4* point,
                                const Vector4* velocity) RETAIL_N32(PlaySurfaceContactHard);
    extern BehaviourRunner* g_CurrentRunner RETAIL(G_CurrentScriptCall);
    extern const GccVTableEntry g_NodePrototypeVTable[] RETAIL(InstanceNodePrototype_Methods);
    extern const GccVTableEntry g_ObjectNodeBaseVTable[] RETAIL(D_00301058);
    extern const GccVTableEntry g_ObjectNodeVTable[] RETAIL(InstanceNodeType0_Methods);
    extern u8 g_UnloadingEverything RETAIL(D_00309FF3);
    void MatrixFacingFrom(InstanceContext* from, InstanceContext* to, Matrix4x4* matrix) RETAIL(FUN_0022e2d0);
    u32 ExitPointPlace(InstanceContext* instance, u32 slot, Vector4* position, Vector4* direction) RETAIL(FUN_0023d090);
    void CopyVelocity(ObjectNode* node, Vector4* velocity) RETAIL(FUN_0023d8e0);
}

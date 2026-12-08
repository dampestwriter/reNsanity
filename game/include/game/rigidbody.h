#pragma once

#include "common.h"
#include "game/instances.h"
#include "game/math.h"

struct CollisionCache;
struct CollisionHull;
struct CollisionSurface;
struct RigidBody;

union BodyConstraintFlags
{
    u32 value;
    struct
    {
        u32 hinge : 1;
        u32 unused1 : 3;
        u32 fixed : 1;
        u32 onLine : 1;
        u32 onPlane : 1;
        u32 unused7 : 1;
        u32 limited : 1;
        u32 unused9 : 23;
    };
};
CHECK_SIZE(BodyConstraintFlags, 4);

struct BodyConstraint
{
    BodyConstraintFlags flags;
    u8 unused04[0xC];
    Vector4 hingeLocalAxis;
    Vector4 hingeAxis;
    f32 limit;
    u8 unused34[0xC];
    Vector4 hinge[2];
    Vector4 limitCenter;
    Vector4 fixedPosition;
    Vector4 linePoint;
    Vector4 lineDirection;
    Vector4 plane;
    RigidBody* body;
    u8 unusedB4[0xC];
};
CHECK_OFFSET(BodyConstraint, hinge, 0x40);
CHECK_OFFSET(BodyConstraint, body, 0xB0);
CHECK_SIZE(BodyConstraint, 0xC0);

union RigidBodyFlags
{
    u32 value;
    struct
    {
        u32 velocityStale : 1;
        u32 rotationStale : 1;
        u32 touchedWorld : 1;
        u32 leftOut : 1;
        u32 touchedBody : 1;
        u32 pushable : 2;
        u32 heldAtRest : 1;
        u32 unused8 : 24;
    };
};
CHECK_SIZE(RigidBodyFlags, 4);

struct RigidBody : GameNode
{
    static constexpr u32 ClassId = MovementNode::ClassId;

    RigidBodyFlags bodyFlags;
    f32 mass;
    f32 inverseMass;
    f32 maxSpeed;
    f32 maxSpin;
    u8 unused2C[4];
    Vector4 inertia;
    Vector4 inverseInertia;
    Vector4 restInverseInertia;
    f32 knockScale;
    s32 substeps;
    u8 unused68[8];
    Vector4 momentum;
    Vector4 rotation;
    Vector4 angularMomentum;
    InstanceContext* lastTouched;
    InstanceContext* ignoredInstance;
    u8 unusedA8[8];
    Matrix4x4 matrix;
    Matrix4x4 inverseMatrix;
    Vector4 rotationRate;
    Vector4 angularVelocity;
    Vector4 velocity;
    Vector4 lastVelocity;
    Matrix4x4 worldInverseInertia;
    Vector4 recentTurn;
    Vector4 force;
    Vector4 torque;
    Vector4 stepForce;
    Vector4 stepTorque;
    Vector4 unused200;
    f32 waterLevel;
    f32 impulseTotal;
    u8 unused218[8];
    BodyConstraint constraint;

    static RigidBody* Construct(RigidBody* body) RETAIL(FUN_002898e8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00291ab0);
    u32 CanChangeChunk() RETAIL(FUN_002918a0);
    u32 Kind() RETAIL(FUN_00291878);
    u32 Update() RETAIL(FUN_00291aa8);
    u32 GetClassId() RETAIL(FUN_00291880);

    void UpdateState() RETAIL(FUN_00289368);
    void ApplyConstraint() RETAIL(FUN_002897b0);
    void SetMassAndSize(f32 mass, f32 x, f32 y, f32 z) RETAIL_N32(FUN_00289e88);
    void WorldInertia(Matrix4x4* out) RETAIL(FUN_00289b90);
    void VelocityAt(const Vector4* point, Vector4* out) RETAIL(FUN_00289c60);
    void SetAngularVelocity(const Vector4* angularVelocity) RETAIL(FUN_00289d80);
    void Damp(f32 amount, f32 share) RETAIL_N32(FUN_00289fc0);
    void Step(f32 seconds) RETAIL_N32(FUN_0028a160);
    void ApplyImpulse(const Vector4* impulse, const Vector4* point) RETAIL(FUN_0028a518);
    void AddForce(const Vector4* force, const Vector4* point) RETAIL(FUN_0028a760);
    void AddStepForce(const Vector4* force, const Vector4* point) RETAIL(FUN_0028a8a8);
    void Spring(f32 length, f32 stiffness, f32 damping, const Vector4* target, const Vector4* localPoint, u32 pullOnly)
        RETAIL_N32(FUN_0028a9f0);
    void LevelSpring(f32 stiffness, f32 damping, f32 across, const Vector4* target, const Vector4* localPoint)
        RETAIL_N32(FUN_0028ad48);
    void AddLocalForce(const Vector4* force, const Vector4* localPoint) RETAIL(FUN_00292108);
    f32 ImpulseResponse(const Vector4* localPoint, const Vector4* normal) RETAIL(FUN_0028b0b8);
    f32 PointImpulse(f32 restitution, f32 softness, const Vector4* localPoint, const Vector4* normal) RETAIL_N32(FUN_0028b228);
    f32 TwoBodyImpulse(f32 restitution, f32 softness, const Vector4* localPoint, RigidBody* other, const Vector4* otherLocalPoint,
                       const Vector4* normal) RETAIL_N32(FUN_0028b3c0);
    f32 MovingPointImpulse(f32 restitution, f32 softness, const Vector4* localPoint, const Vector4* pointVelocity,
                           const Vector4* normal) RETAIL_N32(FUN_0028b690);
    void AngularFriction(f32 along, f32 across, const Vector4* impulse, const Vector4* target) RETAIL_N32(FUN_0028ba78);

    void StartRide() RETAIL(FUN_00291ad8);
    void ReleaseRide() RETAIL(FUN_00291b60);
    void Stop() RETAIL(FUN_00291bf0);
    void ClearForces() RETAIL(FUN_00291c40);
    void SetMatrix(const Matrix4x4* placed) RETAIL(FUN_00291cb8);
    void SetPosition(const Vector4* position) RETAIL(FUN_00291d08);
    void MoveBy(const Vector4* offset) RETAIL(FUN_00291d58);
    void SetTurn(const Matrix4x4* turned) RETAIL(FUN_00291de0);
    void SetVelocity(const Vector4* moving) RETAIL(FUN_00291e28);
    void Slow(f32 share, f32 seconds) RETAIL_N32(FUN_00291ea8);
    void SlowAlongX(f32 share, f32 seconds) RETAIL_N32(FUN_00291f38);
    void SlowAlongY(f32 share, f32 seconds) RETAIL_N32(FUN_00291fd0);
    void SlowAlongZ(f32 share, f32 seconds) RETAIL_N32(FUN_00292068);
};
CHECK_OFFSET(RigidBody, bodyFlags, 0x18);
CHECK_OFFSET(RigidBody, momentum, 0x70);
CHECK_OFFSET(RigidBody, matrix, 0xB0);
CHECK_OFFSET(RigidBody, worldInverseInertia, 0x170);
CHECK_OFFSET(RigidBody, waterLevel, 0x210);
CHECK_OFFSET(RigidBody, constraint, 0x220);
CHECK_SIZE(RigidBody, 0x2E0);

extern "C"
{
    extern const GccVTableEntry g_RigidBodyVTable[] RETAIL(D_00305608);

    void ConstrainPosition(BodyConstraint* constraint, Vector4* position) RETAIL(FUN_00288c88);
    void ConstrainVelocity(BodyConstraint* constraint, Vector4* velocity) RETAIL(FUN_00288e08);
    void ConstrainRotation(BodyConstraint* constraint, Vector4* rotation) RETAIL(FUN_00288f50);
    void LimitRotation(BodyConstraint* constraint, Vector4* rotation) RETAIL(FUN_00289190);
    void SetHinge(BodyConstraint* constraint, const Vector4* localAxis, const Vector4* axis) RETAIL(FUN_00288950);
    void SetLocalHinge(BodyConstraint* constraint, const Vector4* localAxis) RETAIL(FUN_002918c0);
    void SetRotationLimit(f32 limit, BodyConstraint* constraint) RETAIL_N32(FUN_00291910);
    void FixHere(BodyConstraint* constraint) RETAIL(FUN_00291960);
    void FixAt(BodyConstraint* constraint, const Vector4* position) RETAIL(FUN_00291980);
    void KeepOnLine(BodyConstraint* constraint, const Vector4* direction) RETAIL(FUN_002919a0);
    void KeepOnPlaneThrough(BodyConstraint* constraint, const Vector4* normal) RETAIL(FUN_00291a38);
    void KeepOnPlane(BodyConstraint* constraint, const Vector4* plane) RETAIL(FUN_00291a78);
}

union DynamicBodyBits
{
    enum Mask : u32
    {
        PlacesInstance = 0x1,
    };

    u32 value;
    struct
    {
        u32 placesInstance : 1;
        u32 noCollisions : 1;
        u32 tellsLanding : 1;
        u32 landed : 1;
        u32 landedHard : 1;
        u32 scraped : 1;
        u32 placesPositionOnly : 1;
        u32 unused7 : 25;
    };
};
CHECK_SIZE(DynamicBodyBits, 4);

struct DynamicBody : RigidBody
{
    enum Slots : u32
    {
        FloatSlot = 11,
        CollideWithWorldSlot = 12,
        CollideWithInstancesSlot = 13,
        CollideSlot = 14,
        IsSphereSlot = 15,
        TouchesBoxSlot = 16,
        SetCenterOfMassSlot = 17,
    };

    DynamicBodyBits bits;
    InstanceContext* instance;
    u8 unused2E8[8];
    Vector4 centerOfMass;
    CollisionCache* cache;
    u8 restingFrames;
    u8 unused305[3];
    f32 restitution;
    f32 softness;
    f32 friction;
    f32 spinFriction;
    f32 rollFriction;
    f32 drag;
    f32 lengthDrag;
    f32 buoyancy;
    s16 slot;
    u8 unused32A[2];
    f32 unused32C;
    u32 collisionMask;
    u8 unused334[0xC];
    Vector4 limitedPushes;
    Vector4 pushes;
    f32 pushedLength;
    void (*contactCallback)(const struct CollisionHit* hit, void* argument);
    void* contactArgument;
    void (*touchCallback)(InstanceContext* other, u32 hull, void* argument);
    void* touchArgument;
    u8 unused374[0xC];

    static DynamicBody* Construct(DynamicBody* body) RETAIL(FUN_0028be00);
    u32 CanChangeChunk(struct ChunkData* from, struct ChunkLinkData* link) RETAIL(FUN_0028def0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00292300);
    void SetOwner(InstanceContext* owner) RETAIL(FUN_00292240);
    void Float() RETAIL(FUN_00292238);
    void SetCenterOfMass(const Vector4* center) RETAIL(FUN_0028bf48);
    u32 SurfaceContact(const Vector4* localPoint, const Vector4* normal, CollisionSurface* surface, Vector4* impulseOut)
        RETAIL(FUN_0028c040);
    u32 BodyContact(const Vector4* point, const Vector4* normal, DynamicBody* other) RETAIL(FUN_0028c668);
    u32 MovingPointContact(const Vector4* point, const Vector4* normal, const Vector4* pointVelocity, const Vector4* spinTarget,
                           Vector4* impulseOut) RETAIL(FUN_0028cbb0);
    u32 InstanceContact(const Vector4* localPoint, const Vector4* normal, CollisionSurface* surface, InstanceContext* other)
        RETAIL(FUN_0028cf90);
    void MoveTo(InstanceContext* instance, u32 withMotion) RETAIL(FUN_0028d6e0);
    void PlaceInstance() RETAIL(FUN_0028d490);
    void StepDamping(f32 seconds) RETAIL_N32(FUN_0028da10);
    void PushOut(const Vector4* push, u32 limited) RETAIL(FUN_0028db88);
    void LimitedPush(const Vector4* push) RETAIL(FUN_0028dca8);

    CollisionCache* Cache() RETAIL(FUN_002922a0);
    void SetCacheMask(u32 mask) RETAIL(FUN_00292468);
    void SetRestitution(f32 value) RETAIL_N32(FUN_00292378);
    void SetSoftness(f32 value) RETAIL_N32(FUN_00292380);
    void SetFriction(f32 value) RETAIL_N32(FUN_00292390);
    void SetSpinAndRollFriction(f32 spin, f32 roll) RETAIL_N32(FUN_00292398);
    void SetInstancePosition(const Vector4* position) RETAIL(FUN_002923b8);
};
CHECK_OFFSET(DynamicBody, centerOfMass, 0x2F0);
CHECK_OFFSET(DynamicBody, restitution, 0x308);
CHECK_OFFSET(DynamicBody, slot, 0x328);
CHECK_OFFSET(DynamicBody, collisionMask, 0x330);
CHECK_OFFSET(DynamicBody, touchCallback, 0x36C);
CHECK_SIZE(DynamicBody, 0x380);

struct SphereBody : DynamicBody
{
    f32 radius;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    u8 ellipsoid;
    u8 unused391[0xF];

    void Destroy(u32 destroyFlags) RETAIL(FUN_00292a68);
    u32 Collide(DynamicBody* other) RETAIL(FUN_00292ae0);
    u32 CollideWithWorld() RETAIL(FUN_0028e140);
    void CollideWithInstances() RETAIL(FUN_0028efd8);
    u32 TouchHulls(InstanceContext* other) RETAIL(FUN_0028f428);
    u32 IsSphere() RETAIL(FUN_002924c0);
    u32 TouchesBox(const Box* box) RETAIL(FUN_002924c8);
    void SetEllipsoid(f32 x, f32 y, f32 z) RETAIL_N32(FUN_00292ba0);
};
CHECK_OFFSET(SphereBody, radius, 0x380);
CHECK_SIZE(SphereBody, 0x3A0);

struct HullBody : DynamicBody
{
    CollisionHull* hulls;
    s32 hullCount;
    u8 unused388[8];

    void Destroy(u32 destroyFlags) RETAIL(FUN_00292c28);
    u32 Collide(DynamicBody* other) RETAIL(FUN_00292d40);
    u32 IsSphere() RETAIL(FUN_002924d8);
    u32 TouchesBox(const Box* box) RETAIL(FUN_00292de0);
    void SetCenterOfMass(const Vector4* center) RETAIL(FUN_00292d08);
    void CopyHulls(ObjectCollision* collision) RETAIL(FUN_0028f590);
    u32 CollideWithWorld() RETAIL(FUN_0028f728);
    void Float(f32 waterLevel) RETAIL_N32(FUN_0028fb00);
    void CollideWithInstances() RETAIL(FUN_0028fc50);
    u32 TouchInstanceHulls(InstanceContext* other) RETAIL(FUN_0028fec0);
};
CHECK_OFFSET(HullBody, hulls, 0x380);
CHECK_SIZE(HullBody, 0x390);

struct EllipsoidPair
{
    f32 radii[3];
    f32 inverseRadii[3];
    f32 squares[3];
    f32 inverseSquares[3];
    f32 otherRadii[3];
    f32 otherInverseRadii[3];
    f32 otherSquares[3];
    f32 otherInverseSquares[3];
    f32 inverseProducts[3];
    f32 otherProducts[3];
    f32 inverseVolume;
    f32 otherVolume;
    f32 distanceSquared;
    u8 unused84[0xC];
    Vector4 direction;
    Vector4 point;
    Vector4 cosines[3];
    u8 unusedE0[0x10];
    f32 sum;
    u8 unusedF4[0xC];
    Matrix4x4 first;
    f32 otherSum;
    u8 unused144[0xC];
    Matrix4x4 second;
};
CHECK_OFFSET(EllipsoidPair, direction, 0x90);
CHECK_OFFSET(EllipsoidPair, cosines, 0xB0);
CHECK_OFFSET(EllipsoidPair, first, 0x100);
CHECK_OFFSET(EllipsoidPair, second, 0x150);
CHECK_SIZE(EllipsoidPair, 0x190);

struct PhysicsWorld
{
    static constexpr s32 Slots = 200;

    DynamicBody** bodies;
    s32 capacity;
    s16* freeSlots;
    s32 freeCapacity;
    s32 used;
};
CHECK_SIZE(PhysicsWorld, 0x14);

extern "C"
{
    extern const GccVTableEntry g_DynamicBodyVTable[] RETAIL(D_00305570);
    extern const GccVTableEntry g_SphereBodyVTable[] RETAIL(D_003054D8);
    extern const GccVTableEntry g_HullBodyVTable[] RETAIL(D_00305440);
    extern PhysicsWorld* g_PhysicsWorld RETAIL(UnkStruct_0x14_HasSomeDataPTRs);

    PhysicsWorld* ConstructPhysicsWorld(PhysicsWorld* world) RETAIL(FUN_00292e00);
    DynamicBody* AddPhysicsBody(PhysicsWorld* world, InstanceContext* instance, u32 sphere) RETAIL(FUN_00290880);
    void RemovePhysicsBody(PhysicsWorld* world, DynamicBody* body) RETAIL(FUN_00292e90);
    void StepPhysicsWorld(PhysicsWorld* world) RETAIL(FUN_002909c8);
    void VelocitiesBetween(f32 seconds, const Matrix4x4* before, const Matrix4x4* now, const Vector4* point, Vector4* velocity,
                           Vector4* angularVelocity) RETAIL_N32(FUN_0028b878);
    u32 CollideEllipsoids(SphereBody* body, SphereBody* other) RETAIL(FUN_0028ea70);
    u32 CollideSpheres(SphereBody* body, SphereBody* other) RETAIL(FUN_0028e798);
    u32 CollideSphereWithHulls(SphereBody* sphere, DynamicBody* other) RETAIL(FUN_0028edb0);
    u32 CollideHullBodies(HullBody* body, DynamicBody* other) RETAIL(FUN_00290320);
    u32 SphereTouchesHull(SphereBody* sphere, const Matrix4x4* matrix, const Matrix4x4* hullMatrix, const CollisionHull* hull,
                          Vector4* push, Vector4* point, Vector4* normal) RETAIL(FUN_0028f158);
    f32 InverseLengthKeepingSquare(const Vector4* vector, f32* lengthSquared) RETAIL(FUN_00291800);
    extern u32 g_RigidBodyStatic RETAIL(D_0030AA68);
    void InitRigidBodyStatics(u32 initialise, u32 priority) RETAIL(FUN_002917d0);
    void ConstructRigidBodyModule() RETAIL(FUN_00293320);
    u32 EllipsoidsMeet(EllipsoidPair* pair, Vector4* separation, Vector4* other, const Matrix4x4* matrix, const Vector4* radii,
                       const Matrix4x4* otherMatrix, const Vector4* otherRadii) RETAIL(FUN_00290f28);
    void EllipsoidProducts(EllipsoidPair* pair) RETAIL(FUN_00292500);
    void EllipsoidMatrices(EllipsoidPair* pair, const Matrix4x4* matrix, const Matrix4x4* otherMatrix) RETAIL(FUN_00292598);
    f32 EllipsoidValue(EllipsoidPair* pair, f32 along) RETAIL_N32(FUN_00290d38);
    f32 NegativeEllipsoidValue(EllipsoidPair* pair, f32 along) RETAIL_N32(FUN_002924e0);
    u32 EllipsoidsApart(EllipsoidPair* pair, Vector4* separation, Vector4* other, const Matrix4x4* matrix,
                        const Matrix4x4* otherMatrix, u32 noDirection) RETAIL(FUN_002913a8);
}

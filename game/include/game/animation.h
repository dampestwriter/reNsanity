#pragma once

#include "abi.h"
#include "common.h"
#include "game/hull.h"
#include "game/math.h"
#include "game/string.h"

class Stream;
struct BlendSkin;
struct ChunkData;
struct ChunkLights;
struct RigidModel;
struct Skin;
struct ChunkLinkData;
struct AnimationStatus;
struct JointAnimation;
struct TimeClock;

union JointDetail
{
    u8 value;
    struct
    {
        u8 unused0 : 4;
        u8 level : 4;
    };
};
CHECK_SIZE(JointDetail, 1);

struct OgiJoint
{
    Vector4 bindPosition;
    Vector4 bindRotation;
    Vector4 worldPosition;
    Vector4 unusedRotation;
    Vector4 additionalRotation;
    u8 id;
    u8 index;
    u8 parent;
    JointDetail detail;
    u8 unused54[0x60 - 0x54];
};
CHECK_OFFSET(OgiJoint, additionalRotation, 0x40);
CHECK_OFFSET(OgiJoint, index, 0x51);
CHECK_SIZE(OgiJoint, 0x60);

union JointAnimatorFlags
{
    u32 value;
    struct
    {
        u32 hasRotation : 1;
        u32 hasTranslation : 1;
        u32 hasScale : 1;
        u32 independentScaling : 1;
        u32 noParent : 1;
        u32 done : 1;
        u32 unused6 : 26;
    };
};
CHECK_SIZE(JointAnimatorFlags, 4);

struct JointAnimator
{
    JointAnimatorFlags flags;
    OgiJoint* joint;
    JointAnimation* animation;
    u32 unused0C;
    Vector4 rotation;
    Vector4 translation;
    Vector4 scale;
};
CHECK_OFFSET(JointAnimator, rotation, 0x10);
CHECK_SIZE(JointAnimator, 0x40);

struct TrackReader
{
    u16 statics;
    u16 unused02;
    const s16* staticValues;
    const s16* current;
    const s16* next;
};
CHECK_SIZE(TrackReader, 0x10);

union JointTrackFlags
{
    u16 value;
    struct
    {
        u16 unused0 : 4;
        u16 unused4 : 4;
        u16 channels : 4;
        u16 additionalRotation : 1;
        u16 independentScaling : 1;
        u16 unused14 : 2;
    };
};
CHECK_SIZE(JointTrackFlags, 2);

struct JointTrackSettings
{
    JointTrackFlags flags;
    u16 statics;
    u16 staticIndex;
    u16 frameIndex;
};
CHECK_SIZE(JointTrackSettings, 8);

union AnimationLayout
{
    u32 value;
    struct
    {
        u32 joints : 7;
        u32 channels : 4;
        u32 staticValues : 11;
        u32 frameValues : 10;
    };
};
CHECK_SIZE(AnimationLayout, 4);

struct AnimationDataInformation
{
    AnimationLayout layout;
    u16 frames;
    u16 unused06;
    s32 diskHandle;
};
CHECK_SIZE(AnimationDataInformation, 0xC);

struct AnimationData
{
    AnimationDataInformation* information;
    const JointTrackSettings* settings;
    const s16* statics;
    const s16* current;
    const s16* next;
};
CHECK_SIZE(AnimationData, 0x14);

struct AnimationDataSource
{
    AnimationLayout layout;
    u16 frames;
    s32 diskHandle;
};
CHECK_SIZE(AnimationDataSource, 0xC);

union GameAnimationBits
{
    u32 value;
    struct
    {
        u32 hasMain : 1;
        u32 hasBlendShapes : 1;
        u32 frames : 16;
        u32 rate : 5;
        u32 unused23 : 9;
    };
};
CHECK_SIZE(GameAnimationBits, 4);

constexpr u16 NoAnimationId = 0xFFFF;

struct GameAnimation
{
    u32 resourceBits;
    u32 id;
    GameAnimationBits bits;
    AnimationDataInformation main;
    AnimationDataInformation blendShapes;
};
CHECK_OFFSET(GameAnimation, main, 0xC);
CHECK_SIZE(GameAnimation, 0x24);

union AnimationSettingsBits
{
    u32 value;
    struct
    {
        u32 loops : 1;
        u32 queued : 1;
        u32 backward : 1;
        u32 continues : 1;
        u32 startsPartWay : 1;
        u32 queuedAlways : 1;
        u32 unused6 : 26;
    };
};
CHECK_SIZE(AnimationSettingsBits, 4);

struct AnimationSettings
{
    AnimationSettingsBits bits;
    f32 start;
    GameAnimation* animation;
    s32 blendTime;
    s32 length;
};
CHECK_SIZE(AnimationSettings, 0x14);

union AnimationStatusBits
{
    u32 value;
    struct
    {
        u32 started : 1;
        u32 ended : 1;
        u32 loops : 1;
        u32 reversed : 1;
        u32 blendsIn : 1;
        u32 frames : 16;
        u32 startsPartWay : 1;
        u32 unused22 : 10;
    };
};
CHECK_SIZE(AnimationStatusBits, 4);

struct AnimationStatus
{
    AnimationStatusBits bits;
    AnimationData* main;
    AnimationData* blendShapes;
    f32 start;
    s32 began;
    s32 length;
    s32 time;
    f32 frameShare;
    s32 blendStart;
    s32 blendTime;
    f32 weight;
    AnimationStatus* next;
};
CHECK_OFFSET(AnimationStatus, frameShare, 0x1C);
CHECK_SIZE(AnimationStatus, 0x30);

struct AnimationChain
{
    AnimationChain* next;
    AnimationStatus* main;
    AnimationStatus* blendShapes;
};
CHECK_SIZE(AnimationChain, 0xC);

struct JointCallback
{
    JointCallback* next;
    void* object;
};

union JointAnimationBits
{
    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 childCount : 5;
        u32 unused6 : 26;
    };
};
CHECK_SIZE(JointAnimationBits, 4);

struct JointAnimation
{
    static constexpr u32 MostChildren = 12;

    Matrix4x4 transform;
    Vector4 scale;
    JointAnimationBits bits;
    OgiJoint* joint;
    JointCallback* callbacks;
    AnimationChain* chain;
    JointAnimation* parent;
    JointAnimation* children[MostChildren];
    u8 unused94[0xA0 - 0x94];
};
CHECK_OFFSET(JointAnimation, scale, 0x40);
CHECK_OFFSET(JointAnimation, children, 0x64);
CHECK_SIZE(JointAnimation, 0xA0);

struct JointMatrices
{
    union
    {
        u32 detailWord;
        struct
        {
            u8 detail;
            u8 unused01[3];
        };
    };
    u32 frame;
    Matrix4x4* start;
    Matrix4x4* end;
};
CHECK_SIZE(JointMatrices, 0x10);

template <typename T>
struct SizedArray
{
    T* data;
    s32 size;
};

struct OgiExitPoint
{
    Matrix4x4 matrix;
    u8 joint;
    u8 id;
    u8 unused42[0x50 - 0x42];
};
CHECK_SIZE(OgiExitPoint, 0x50);

union ExitPointBits
{
    u32 value;
    struct
    {
        u32 outdated : 1;
        u32 jointsMoved : 1;
        u32 normalizes : 1;
        u32 unused3 : 29;
    };
};
CHECK_SIZE(ExitPointBits, 4);

struct ExitPointAnimation
{
    Matrix4x4 matrix;
    ExitPointBits bits;
    void* place;
    OgiExitPoint* exitPoint;
    JointAnimation* joint;
};
CHECK_SIZE(ExitPointAnimation, 0x50);

constexpr u16 NoModelId = 0xFFFF;

struct GameOGI
{
    static constexpr u8 NoJoint = 0xFF;
    static constexpr u8 NoExitPoint = 0xFF;

    u32 resourceBits;
    u32 id;
    u8 unused08[0x10 - 0x8];
    u8 unused10[0x10];
    Box bounds;
    union
    {
        u32 countWords[4];
        struct
        {
            u8 jointCount;
            u8 exitPointCount;
            u8 reactJointCount;
            u8 unused43[2];
            u8 rigidModelCount;
            u8 hasSkin;
            u8 hasBlendSkin;
            u8 hullCount;
            u8 unused49[0x50 - 0x49];
        };
    };
    String name;
    u8* rigidModelJoints;
    Matrix4x4* jointMatrices;
    u32* rigidModelIds;
    u32 skinId;
    u32 blendSkinId;
    OgiJoint* joints;
    OgiExitPoint* exitPoints;
    Skin* skin;
    BlendSkin* blendSkin;
    RigidModel** rigidModels;
    CollisionHull* hulls;
    u8* hullJoints;
    u8 unused8C[0x90 - 0x8C];
};
CHECK_OFFSET(GameOGI, jointCount, 0x40);
CHECK_OFFSET(GameOGI, joints, 0x70);
CHECK_SIZE(GameOGI, 0x90);

struct BlendShapeWeights
{
    static constexpr u32 RingFloats = 1000;

    u8 count;
    u8 index;
    f32* room;
    f32* current;
    f32* next;
};
CHECK_SIZE(BlendShapeWeights, 0x10);

union OgiAnimatorBits
{
    u32 value;
    struct
    {
        u32 animated : 1;
        u32 unused1 : 8;
        u32 unused9 : 23;
    };
};
CHECK_SIZE(OgiAnimatorBits, 4);

struct OgiAnimator
{
    static constexpr u8 RootJoint = 0xFF;

    OgiAnimatorBits bits;
    GameOGI* ogi;
    JointAnimation* root;
    void* place;
    SizedArray<ExitPointAnimation*>* exitPoints;
    SizedArray<JointAnimation*>* reactJoints;
    SizedArray<JointAnimation*>* joints;
    SizedArray<JointCallback*>* callbacks;
    JointMatrices matrices;
    BlendShapeWeights blendShapes;
};
CHECK_OFFSET(OgiAnimator, matrices, 0x20);
CHECK_SIZE(OgiAnimator, 0x40);

u32 AnimationDataSize(const AnimationDataInformation* information);
void ReadAnimationData(AnimationDataInformation* information, Stream* stream);
void FindFrames(AnimationData* data, u32 frame, u32 next);

extern "C"
{

    void ScaleJoint(f32 share, JointAnimator* animator, const Vector4* scale) RETAIL_N32(ScaleJoint);
    void TranslateJoint(f32 share, JointAnimator* animator, const Vector4* translation) RETAIL_N32(TranslateJoint);
    void ReadJointAngle(TrackReader* reader, f32* now, f32* next) RETAIL(AnimateJointRotation);
    void RotateJoint(f32 share, JointAnimator* animator, const Vector4* to, Vector4* out);
    void DoAnimation(f32 weight, JointAnimator* animator, AnimationChain* chain) RETAIL_N32(DoAnimation);
    void AnimateJoint(f32 weight, f32 frameShare, JointAnimator* animator, const AnimationData* data) RETAIL_N32(AnimateJoint);
    void CreateJointTransform(JointAnimator* animator, JointAnimation* parent, u32 markDone, Matrix4x4* out) RETAIL(CreateJointTransform);
    void TransformJoints(JointAnimation* joint, AnimationChain* chain, JointAnimation* parent, JointMatrices* matrices) RETAIL(TransformJoints);
    void ClearJointAnimator(JointAnimator* animator) RETAIL(FUN_00298518);
    JointAnimation* GetJointAnimationFromParentJoint(JointAnimation* parent, OgiJoint* joint) RETAIL(GetJointAnimationFromParentJoint);
    void SetJointAnimations(OgiAnimator* animator, u32 jointCount) RETAIL(SetJointAnimations);
    extern f32 g_BlendShapeRing[BlendShapeWeights::RingFloats] RETAIL(G_BLEND_SHAPE_FLOATS);
    extern f32* g_BlendShapeRingNext RETAIL(G_BLEND_SHAPE_FLOATS_ALLOCATOR);
    void BlendShapesFrame(f32 weight, f32 frameShare, BlendShapeWeights* weights, const AnimationData* data) RETAIL_N32(FUN_002941b0);
    void FacialAnimation(OgiAnimator* animator, BlendShapeWeights* weights) RETAIL(FacialAnimation);
    void ProcessAnimationData(OgiAnimator* animator, JointMatrices* matrices, BlendShapeWeights* weights) RETAIL(ProcessAnimationData);
    f32 CalculateProgress(const AnimationChain* chain) RETAIL(CalculateProgress);
    void ProgressAnimation(AnimationStatus* status, s32 now, u32 main) RETAIL(ProgressAnimation);
    void SetAnimationData(AnimationStatus* status, u32 main) RETAIL(SetAnimationData);
    void DestroyAnimationStatus(AnimationStatus* status, u32 destroyFlags) RETAIL(FUN_002980d0);
    void ClearAnimationStatuses(AnimationChain* chain, u32 main) RETAIL(FUN_00298038);
    void ContinueAnimationStatus(AnimationStatus* status, const AnimationStatus* from) RETAIL(FUN_00298138);
    u32 SameAnimations(const AnimationStatus* status, const AnimationStatus* other) RETAIL(FUN_002981d0);
    JointMatrices* ConstructJointMatrices(JointMatrices* matrices) RETAIL(FUN_00298248);
    void DestroyJointMatrices(JointMatrices* matrices, u32 destroyFlags) RETAIL(FUN_00298260);
    void StartJointMatrices(JointMatrices* matrices, const GameOGI* ogi) RETAIL(FUN_00298288);
    BlendShapeWeights* ConstructBlendShapeWeights(BlendShapeWeights* weights) RETAIL(FUN_002982d8);
    void DestroyBlendShapeWeights(BlendShapeWeights* weights, u32 destroyFlags) RETAIL(FUN_002982f8);
    void ResetBlendShapeWeights(BlendShapeWeights* weights) RETAIL(FUN_00298320);
    u32 ForgetJointMatrices(OgiAnimator* animator) RETAIL(FUN_00297d90);
    void ProgressAnimationChain(AnimationChain* chain, u32 main, s32 now) RETAIL(FUN_00293b50);
    void ProgressJointChains(JointAnimation* joint, s32 now, u32 detail, AnimationChain* parentChain) RETAIL(FUN_002951d8);
    void ProgressAnimator(OgiAnimator* animator, s32 now, u32 detail) RETAIL(FUN_00298ff0);
    f32 GetAnimationProgress(const OgiAnimator* animator, u32 joint) RETAIL(GetAnimationProgress);
    void CopyJointMatrices(const JointAnimation* joint, JointMatrices* matrices) RETAIL(FUN_002988c8);
    void CopyAnimatorMatrices(const OgiAnimator* animator, JointMatrices* matrices) RETAIL(FUN_00298f18);
    JointAnimation* FindChildJoint(JointAnimation* joint, u32 id, u32 deep) RETAIL(FUN_002987f8);
    AnimationSettings* ConstructAnimationSettings(f32 speed, AnimationSettings* settings, GameAnimation* animation) RETAIL_N32(FUN_00297f98);
    void DestroyAnimationSettings(AnimationSettings* settings, u32 destroyFlags) RETAIL(FUN_00298010);
    AnimationStatus* ConstructAnimationStatus(AnimationStatus* status, GameAnimation* animation, s32 length, s32 blendTime) RETAIL(FUN_00293f18);
    void PlayAnimationOnChain(AnimationChain* chain, u32 main, const AnimationSettings* settings, u32 queues) RETAIL(FUN_00293960);
    u32 GetJointIndexByID(const GameOGI* ogi, u32 id) RETAIL(GetJointIndexByID);
    void DestroyJointTree(JointAnimation* joint, u32 destroyFlags) RETAIL(FUN_00294fb0);
    void ClearReactJoints(OgiAnimator* animator) RETAIL(FUN_002989c0);
    void ClearJointCallbacks(OgiAnimator* animator) RETAIL(FUN_00298a28);
    void BindExitPoints(OgiAnimator* animator) RETAIL(FUN_00295600);
    void SetAnimatorOgi(OgiAnimator* animator, GameOGI* ogi, u32 reactJoints, u32 exitPoints) RETAIL(FUN_00295af8);
    OgiAnimator* ConstructOgiAnimatorBase(OgiAnimator* animator, GameOGI* ogi, u32 reactJoints, u32 exitPoints) RETAIL(FUN_00298a80);
    OgiAnimator* InitOgiAnimatorService(OgiAnimator* animator, GameOGI* ogi, u32 reactJoints, u32 exitPoints) RETAIL(InitOgiAnimatorService);
    void ReleaseAnimatorOgi(OgiAnimator* animator) RETAIL(FUN_00297d68);
    void DestroyOgiAnimator(OgiAnimator* animator, u32 destroyFlags) RETAIL(FUN_002957a8);
    void DeleteOgiAnimator(OgiAnimator* animator);
    void RestartOgiAnimations(GameOGI* ogi) RETAIL(FUN_00299330);
    void SetAnimatorPlace(OgiAnimator* animator, void* place) RETAIL(FUN_00295978);
    u32 RemoveJointCallback(OgiAnimator* animator, u32 joint, void* object) RETAIL(FUN_00295a50);
    u32 MoveAnimatorThroughLink(OgiAnimator* animator, ChunkData* data, const ChunkLinkData* link) RETAIL(FUN_00295fd0);
    void UpdateExitPoints(OgiAnimator* animator, u32 moved) RETAIL(FUN_00295ee8);
    u32 AnimateOgi(OgiAnimator* animator, const GameOGI* ogi, const TimeClock* clock, u32 animate, u32 detail) RETAIL(FUN_00297e68);
    u32 ReuseJointMatrices(OgiAnimator* animator, const GameOGI* ogi, u32 animate, u32 detail) RETAIL(FUN_00297da8);
    ExitPointAnimation* UpdateExitPointMatrix(ExitPointAnimation* animation) RETAIL(FUN_002943c8);
    void ClearExitPointLinks(ExitPointAnimation* animation) RETAIL(FUN_00298350);
    void PlayOgiAnimation(OgiAnimator* animator, const AnimationSettings* settings, u32 joint) RETAIL(FUN_00298ca8);
    void StopOgiAnimation(OgiAnimator* animator, s32 blendTime, u32 joint) RETAIL(FUN_00298d70);
    u32 AddJointCallback(OgiAnimator* animator, u32 joint, void* object) RETAIL(FUN_00298bd0);
    void DestroyJointCallbacks(JointCallback* callback, u32 destroyFlags) RETAIL(FUN_00298798);
    void AddJointRotation(JointAnimator* animator, const Vector4* rotation) RETAIL(FUN_00298520);
    u32 CopyJointTransform(const OgiAnimator* animator, u32 index, Matrix4x4* out) RETAIL(CopyJointTransform);
    void AttachToModelAnimator(void* object, struct InstanceContext* instance) RETAIL(FUN_00299060);
    void DetachFromModelAnimator(void* object, struct InstanceContext* instance) RETAIL(FUN_002990b8);
    GameOGI* InitOGI(GameOGI* ogi) RETAIL(InitOGI);
    GameAnimation* InitAnimation(GameAnimation* animation) RETAIL(InitAnimation);
    void ReadAnimation(GameAnimation* animation, Stream* stream) RETAIL(ReadAnimation);
    void DestroyAnimation(GameAnimation* animation, u32 destroyFlags) RETAIL(FUN_00299550);
    AnimationDataInformation* CopyAnimationData(AnimationDataInformation* information, const AnimationDataSource* source)
        RETAIL(FUN_00299b20);
    GameAnimation* MakeAnimation(GameAnimation* animation, const AnimationDataSource* main,
                                 const AnimationDataSource* blendShapes) RETAIL(FUN_00299490);
    void ReadJoint(OgiJoint* joint, Stream* stream) RETAIL(ReadJoint);
    void ReadOgi(GameOGI* ogi, Stream* stream) RETAIL(ReadOgi);
    void DestroyOgi(GameOGI* ogi, u32 destroyFlags) RETAIL(FUN_002960e0);
    void DrawOgi(GameOGI* ogi, const Matrix4x4* matrix, JointMatrices* joints, const BlendShapeWeights* blendShapes,
                 const ChunkLights* lights, u32 mode) RETAIL(SetupOGIRender);
    void DrawOgiRigidModels(GameOGI* ogi, const Matrix4x4* matrix, const ChunkLights* lights, u32 mode) RETAIL(FUN_00299280);
}

#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/animation.h"
#include "game/archive.h"
#include "game/math.h"

class CutsceneCameraRig;
struct AnimationData;
struct DynamicAnimationData;
struct InstanceContext;
struct TimeClock;
struct VideoController;

struct CutsceneInstanceTrack
{
    u16 model;
    bool hasBlendShapes;
    u8 unused03;
    AnimationDataInformation values;
    AnimationDataSource joints;
    AnimationDataSource blendShapes;
    AnimationDataInformation endValues;
    AnimationDataSource unused34;
    AnimationDataSource unused40;
};
CHECK_OFFSET(CutsceneInstanceTrack, joints, 0x10);
CHECK_OFFSET(CutsceneInstanceTrack, endValues, 0x28);
CHECK_SIZE(CutsceneInstanceTrack, 0x4C);

struct CutsceneEmitterTrack
{
    u16 unused00;
    bool unused02;
    u8 unused03;
    AnimationDataInformation values;
    AnimationDataInformation endValues;
};
CHECK_SIZE(CutsceneEmitterTrack, 0x1C);

struct CutsceneSoundTrack
{
    u16 sound;
    u8 unused02;
    u8 unused03;
    AnimationDataInformation values;
    AnimationDataInformation endValues;
};
CHECK_SIZE(CutsceneSoundTrack, 0x1C);

struct CutsceneCameraTrack
{
    u8 shotCount;
    AnimationDataInformation* shots;
    AnimationDataInformation endValues;
    AnimationDataInformation cuts;
};
CHECK_OFFSET(CutsceneCameraTrack, cuts, 0x14);
CHECK_SIZE(CutsceneCameraTrack, 0x20);

struct Cutscene
{
    static constexpr u32 PartFrames = 150;
    static constexpr u32 FramesPerSecond = 25;
    static constexpr u16 EndFrame = 0xFFFF;
    static constexpr u16 NoNumber = 0xFFFF;

    u16 frames;
    u16 partFrames;
    u16 number;
    u16 part;
    u16 unused08;
    u8 instanceTrackCount;
    u8 soundTrackCount;
    u8 emitterTrackCount;
    u8 unused0D[3];
    u32 unused10[4];
    CutsceneCameraTrack camera;
    u8 unused40[0x5C - 0x40];
    CutsceneInstanceTrack* instanceTracks;
    CutsceneSoundTrack* soundTracks;
    CutsceneEmitterTrack* emitterTracks;
};
CHECK_OFFSET(Cutscene, camera, 0x20);
CHECK_OFFSET(Cutscene, instanceTracks, 0x5C);
CHECK_SIZE(Cutscene, 0x68);

class CutsceneReader : public SectionReader
{
public:
    VideoController* controller;
    s32 number;
    s32 part;
    Cutscene* cutscene;

    void Destroy(u32 destroyFlags) RETAIL(FUN_0029e3f8);
    void Read(u8* data, u32 size, ReaderStack* readers) RETAIL(LoadCutscene);
    void Missing(u8* data, u32 size, ReaderStack* readers) RETAIL(FUN_0029e590);
};
CHECK_SIZE(CutsceneReader, 0x14);

union PlayedInstanceTrackBits
{
    u64 value;
    struct
    {
        u64 given : 1;
        u64 unused1 : 63;
    };
};
CHECK_SIZE(PlayedInstanceTrackBits, 8);

struct PlayedInstanceTrack
{
    InstanceContext* instance;
    const CutsceneInstanceTrack* track;
    DynamicAnimationData* values;
    GameAnimation* animation;
    PlayedInstanceTrackBits bits;
    u8 unused18[8];
    Vector4 rotation;
    Vector4 position;
};
CHECK_OFFSET(PlayedInstanceTrack, bits, 0x10);
CHECK_OFFSET(PlayedInstanceTrack, position, 0x30);
CHECK_SIZE(PlayedInstanceTrack, 0x40);

struct PlayedEmitterTrack
{
    s32 emitter;
    const CutsceneEmitterTrack* track;
    DynamicAnimationData* values;
    s32 angles[3];
    u8 unused18[8];
    Vector4 position;
};
CHECK_OFFSET(PlayedEmitterTrack, angles, 0xC);
CHECK_OFFSET(PlayedEmitterTrack, position, 0x20);
CHECK_SIZE(PlayedEmitterTrack, 0x30);

struct PlayedSoundTrack
{
    s32 unused00;
    const CutsceneSoundTrack* track;
    DynamicAnimationData* values;
    u32 unused0C;
    Vector4 position;
    f32 volume;
    u8 unused24[0xC];
};
CHECK_OFFSET(PlayedSoundTrack, position, 0x10);
CHECK_OFFSET(PlayedSoundTrack, volume, 0x20);
CHECK_SIZE(PlayedSoundTrack, 0x30);

struct PlayedCameraTrack
{
    u32 unused00;
    const CutsceneCameraTrack* track;
    DynamicAnimationData* values;
    AnimationData* cuts;
    u32 unused10;
    CutsceneCameraRig* camera;
    u8 shot;
    u8 cutting;
    u8 unused1A[2];
};
CHECK_OFFSET(PlayedCameraTrack, camera, 0x14);
CHECK_SIZE(PlayedCameraTrack, 0x1C);

extern "C"
{
    extern const GccVTableEntry g_CutsceneReaderVTable[] RETAIL(CutsceneReader_Methods);

    VideoController* ConstructVideoController(void* controller, void* resourceManager, u32 clockIndex) RETAIL(FUN_0029a7e8);
    u32 StartReadCutscene(VideoController* controller, TimeClock* clock) RETAIL(FUN_0029aa10);
    void LoadCutscenePart(VideoController* controller, Cutscene* cutscene, s32 number, s32 part) RETAIL(FUN_0029abb8);
    void StopCutscene(VideoController* controller) RETAIL(FUN_0029acf8);
    void TakeCutsceneInstances(VideoController* controller) RETAIL(FUN_0029aea8);
    void TakeOverInstance(VideoController* controller, InstanceContext* instance) RETAIL(FUN_0029afd8);
    void UpdatePlayingCutscene(VideoController* controller) RETAIL(FUN_0029b128);
    void UpdateQueuedCutscene(VideoController* controller) RETAIL(FUN_0029b2a0);
    u32 AdvanceCutscene(VideoController* controller, TimeClock* clock) RETAIL(FUN_0029b438);
    void NextCutscenePart(VideoController* controller) RETAIL(FUN_0029b508);
    void PlayInstanceTrackAnimation(PlayedInstanceTrack* played, const CutsceneInstanceTrack* track) RETAIL(FUN_0029b888);

    void PlayInstanceTrackFrame(f32 share, PlayedInstanceTrack* played, const CutsceneInstanceTrack* track, u16 frame,
                                const Matrix4x4* origin) RETAIL_N32(FUN_0029b990);
    void PlayEmitterTrackFrame(f32 share, PlayedEmitterTrack* played, const CutsceneEmitterTrack* track, u16 frame,
                               const Matrix4x4* origin) RETAIL_N32(FUN_0029c340);
    void PlaySoundTrackFrame(f32 share, PlayedSoundTrack* played, const CutsceneSoundTrack* track, u16 frame,
                             const Matrix4x4* origin) RETAIL_N32(FUN_0029c870);
    void PlayCameraTrackFrame(f32 share, PlayedCameraTrack* played, const CutsceneCameraTrack* track, u16 frame,
                              const Matrix4x4* origin) RETAIL_N32(FUN_0029a068);
}

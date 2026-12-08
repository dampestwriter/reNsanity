#pragma once

#include "common.h"
#include "game/cutscenes.h"

class Stream;
struct GameObject;
struct InstanceContext;
struct TimeClock;
struct VideoController;

extern "C"
{
    Cutscene* ConstructCutscene(Cutscene* cutscene) RETAIL(FUN_0029f580);
    void DestroyCutscene(Cutscene* cutscene, u32 destroyFlags) RETAIL(FUN_0029ddb0);
    void DestroyCameraTrack(CutsceneCameraTrack* track, u32 destroyFlags) RETAIL(FUN_0029ccf0);
    void DestroyInstanceTrack(CutsceneInstanceTrack* track, u32 destroyFlags) RETAIL(FUN_0029e428);
    void ReadCutscene(Cutscene* cutscene, Stream* stream) RETAIL(ReadCutscene);
    void MakeCutsceneTracks(Cutscene* cutscene, u8 instanceTracks, u8 soundTracks, u8 emitterTracks) RETAIL(FUN_0029df50);
    void ReadCameraTrack(CutsceneCameraTrack* track, Stream* stream) RETAIL(FUN_0029cde8);
    void ReadInstanceTrack(CutsceneInstanceTrack* track, Stream* stream) RETAIL(FUN_0029d200);
    void ReadEmitterTrack(CutsceneEmitterTrack* track, Stream* stream) RETAIL(FUN_0029d898);
    void ReadSoundTrack(CutsceneSoundTrack* track, Stream* stream) RETAIL(FUN_0029db18);
    void CutscenePartRead(VideoController* controller, Cutscene* cutscene) RETAIL(FUN_0029eac8);

    void InitCutsceneModule(u32 initialise, u32 priority) RETAIL(FUN_0029e340);
    void ConstructCutsceneModule() RETAIL(FUN_0029f600);

    u32 QueueObjectMovie(VideoController* controller, GameObject* object, InstanceContext* instance, s32 number)
        RETAIL(FUN_0029e5f8);
    u32 QueueMovie(VideoController* controller, s32 track, TimeClock* clock, u32 loops) RETAIL(FUN_0029e790);
    u32 VideoReady(VideoController* controller) RETAIL(FUN_0029e8a8);
    u32 StartQueuedMovie(VideoController* controller, TimeClock* clock) RETAIL(FUN_0029e8e0);
    void StopScriptMovie(VideoController* controller) RETAIL(FUN_0029ea38);
    u32 CutsceneSeen(VideoController* controller) RETAIL(FUN_0029e9e0);
    void StopCutsceneMusic(VideoController* controller) RETAIL(FUN_0029ebe8);

    InstanceContext* ModelInstance(VideoController* controller, u16 model) RETAIL(FUN_0029ec08);
    void SetVideoModelInstance(VideoController* controller, u32 model, InstanceContext* instance) RETAIL(FUN_0029f1e0);
    void GiveBackInstances(VideoController* controller) RETAIL(FUN_0029ecf8);
    void GiveBackInstance(VideoController* controller, InstanceContext* instance) RETAIL(FUN_0029ed70);
    void DrawSkipHint(VideoController* controller) RETAIL(FUN_0029ede8);
    void DrawDiscError(VideoController* controller) RETAIL(FUN_0029ee60);
    void UpdateIdleCutscene(VideoController* controller) RETAIL(FUN_0029edd8);
    void UpdateReadyCutscene(VideoController* controller) RETAIL(FUN_0029ede0);
    void UpdatePausedCutscene(VideoController* controller) RETAIL(FUN_0029ef00);
    void UpdateFinishedCutscene(VideoController* controller) RETAIL(FUN_0029ef30);
    void PlayInstanceTracks(VideoController* controller) RETAIL(FUN_0029ef38);
    void PlayEmitterTracks(VideoController* controller) RETAIL(FUN_0029eff8);
    void PlaySoundTracks(VideoController* controller) RETAIL(FUN_0029f0c8);
    void PlayCameraTrack(VideoController* controller) RETAIL(FUN_0029f198);

    void ConstructCameraTrack(PlayedCameraTrack* track) RETAIL(FUN_0029e388);
    void NextShot(PlayedCameraTrack* track) RETAIL(FUN_0029e3b0);
    PlayedInstanceTrack* ConstructInstanceTrack(PlayedInstanceTrack* track) RETAIL(FUN_0029f280);
    void ResetInstanceTrack(PlayedInstanceTrack* track) RETAIL(FUN_0029f2a8);
    void ReleaseInstanceTrack(PlayedInstanceTrack* track) RETAIL(FUN_0029f328);
    void SetTrackInstance(PlayedInstanceTrack* track, InstanceContext* instance, u32 given) RETAIL(FUN_0029f3f0);
    PlayedEmitterTrack* ConstructEmitterTrack(PlayedEmitterTrack* track) RETAIL(FUN_0029f410);
    void ReleaseEmitterTrack(PlayedEmitterTrack* track) RETAIL(FUN_0029f488);
    PlayedSoundTrack* ConstructSoundTrack(PlayedSoundTrack* track) RETAIL(FUN_0029f4d0);
    void ResetSoundTrack(PlayedSoundTrack* track) RETAIL(FUN_0029f500);
    void ReleaseSoundTrack(PlayedSoundTrack* track) RETAIL(FUN_0029f570);
}

#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"
#include "game/string.h"
#include "platform/audio.h"

class Stream;
struct FileStream;
struct SoundBankFiles;
struct TimeClock;
struct Matrix4x4;
struct Vector4;
struct ChunkData;
struct InstanceContext;
struct Reference;
struct DeletionQueue;

enum VolumeGroup : s32
{
    EffectsGroup = 0,
    SecondEffectsGroup = 1,
    MusicGroup = 2,
    MovieGroup = 3,
    VolumeGroupCount = 4,
};

enum ReverbMode : s32
{
    ReverbOff = 0,
    ReverbRoom = 1,
    ReverbStudioA = 2,
    ReverbStudioB = 3,
    ReverbStudioC = 4,
    ReverbHall = 5,
    ReverbSpace = 6,
    ReverbEcho = 7,
    ReverbDelay = 8,
    ReverbPipe = 9,
};

enum MusicSlot : u32
{
    MainMusicSlot = 0,
    ContextMusicSlot = 1,
    SpareMusicSlot = 2,
    MusicSlotCount = 4,
};

enum StereoMode : u32
{
    StereoOff = 0,
    StereoSides = 1,
    StereoProLogic2 = 2,
};

constexpr f32 DefaultSoundRange = 60.0f;
constexpr f32 LoudestLevel = 1.5f;
constexpr f32 OwnScale = -1.0f;
constexpr s32 SoundCoreCount = Platform::Audio::Cores;

union GameSoundFlags
{
    u8 value;
    struct
    {
        u8 loaded : 1;
        u8 unused1 : 7;
    };
};
CHECK_SIZE(GameSoundFlags, 1);

constexpr u16 NoSoundId = 0xFFFF;

struct GameSound
{
    u32 resourceBits;
    u32 soundId;
    GameSoundFlags flags;
    u8 unused09[3];
    String name;
    u16 basePitch;
    u16 parameter1;
    u16 unused1C;
    u16 unused1E;
    u16 unused20;
    u16 unused22;
    s32 size;
    s32 offset;

    static GameSound* ConstructEmpty(GameSound* sound) RETAIL(FUN_001e5410);
    static GameSound* Construct(GameSound* sound, Stream* stream) RETAIL(FUN_001e5498);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001e5528);
    void Read(Stream* stream) RETAIL(FUN_001e5580);
};
CHECK_SIZE(GameSound, 0x2C);

struct SoundTable
{
    u32 bits;
    GameSound** sounds;
    u16* order;
    u32 unused0C;
    DeletionQueue* queue;
    const GccVTableEntry* vtable;

    static SoundTable* Construct(SoundTable* table, u32 count) RETAIL(FUN_00269b28);
};
CHECK_SIZE(SoundTable, 0x18);

union MusicRequestBits
{
    u32 value;
    struct
    {
        u32 track : 16;
        u32 group : 3;
        u32 startsAtOnce : 1;
        u32 loops : 1;
        u32 unused21 : 11;
    };
};
CHECK_SIZE(MusicRequestBits, 4);

struct MusicRequest
{
    MusicRequestBits bits;
    f32 left;
    f32 right;
    f32 fadeTime;
};
CHECK_SIZE(MusicRequest, 0x10);

union SoundVoiceBits
{
    u32 value;
    struct
    {
        u32 number : 5;
        u32 takenByMusic : 1;
        u32 playing : 1;
        u32 secondCore : 1;
        u32 reverbSend : 1;
        u32 use : 5;
        u32 released : 1;
        u32 unused15 : 17;
    };
};
CHECK_SIZE(SoundVoiceBits, 4);

struct SoundVoice
{
    enum Use : u32
    {
        UseNone = 0,
        UseInstanceSound = 1,
        UseMusic = 2,
    };

    SoundVoiceBits bits;
    f32 pitchScale;
    f32 volume;
    s32 frames;
    s32 left;
    s32 right;
    s32 pitch;
    f32 lastAngle;
};
CHECK_SIZE(SoundVoice, 0x20);

union SoundCoreBits
{
    u32 value;
    struct
    {
        u32 number : 16;
        u32 reverbDelay : 7;
        u32 reverbFeedback : 7;
        u32 unused30 : 2;
    };
};
CHECK_SIZE(SoundCoreBits, 4);

struct SoundCore
{
    static constexpr u32 VoiceCount = 24;

    s32 reverbMode;
    SoundCoreBits bits;
    s32 reverbVolumeLeft;
    s32 reverbVolumeRight;
    s32 reverbDepthLeft;
    s32 reverbDepthRight;
    s32 reverbIdleFrames;
    u32 voicesInUse;
    SoundVoice voices[VoiceCount];
};
CHECK_SIZE(SoundCore, 0x320);

union MusicPlayerBits
{
    u32 value;
    struct
    {
        u32 interleaved : 1;
        u32 state : 5;
        u32 group : 3;
        u32 startsAtOnce : 1;
        u32 stopsAfterFade : 1;
        u32 loops : 1;
        u32 unused12 : 20;
    };
};
CHECK_SIZE(MusicPlayerBits, 4);

struct MusicPlayer
{
    enum State : u32
    {
        WithoutBuffers = 0,
        Stopped = 1,
        Preparing = 2,
        Ready = 3,
        FadingIn = 4,
        Playing = 5,
        FadingOut = 6,
        Faded = 7,
        Stopping = 8,
        LentToMovie = 9,
    };

    MusicPlayerBits bits;
    f32 fadeTime;
    f32 targetLeft;
    f32 targetRight;
    f32 fromLeft;
    f32 fromRight;
    f32 left;
    f32 right;
    u32 track;
    u32 rate;
    SoundVoice* voices[2];
    FileStream* stream;
    FileStream* secondStream;
    u32 soundBuffer;
    u32 iopBuffer;
};
CHECK_SIZE(MusicPlayer, 0x40);

struct MusicSystem
{
    static constexpr u32 PlayerCount = 3;

    MusicPlayer* prepared[MusicSlotCount];
    MusicPlayer* playing[MusicSlotCount];
    MusicPlayer players[PlayerCount];
};
CHECK_SIZE(MusicSystem, 0xE0);

struct GroupVolume
{
    s16 right;
    s16 left;
};

struct MusicTrack
{
    enum Kind : s32
    {
        Mono = 0,
        Interleaved = 1,
        InVoiceBank = 2,
    };

    s32 kind;
    u32 size;
    u32 offset;
    u32 rate;
    u32 value;
};

struct SoundPoolHeader
{
    s16 capacity;
    s16 growth;
    s16 used;
    s16 freeHead;
    s16* links;
};

template <typename T>
struct SoundPool : SoundPoolHeader
{
    T* items;
    const GccVTableEntry* vtable;
};

template <typename T>
struct SoundPoolIterator
{
    const GccVTableEntry* vtable;
    s16 index;
    s16 position;
    SoundPool<T>* pool;
};

union InstanceSoundBits
{
    u32 value;
    struct
    {
        u32 repeats : 1;
        u32 group : 3;
        u32 voiceKind : 5;
        u32 state : 3;
        u32 notPlaced : 1;
        u32 unused13 : 19;
    };
};
CHECK_SIZE(InstanceSoundBits, 4);

constexpr u8 NoInstanceSound = 0xFF;

struct InstanceSound
{
    enum State : u32
    {
        StatePlaying = 1,
        StateWaiting = 2,
        StateDone = 3,
    };

    Reference* instance;
    SoundVoice* voice;
    GameSound* sound;
    f32 volume;
    f32 pitch;
    InstanceSoundBits bits;
    s32 frames;
};
CHECK_SIZE(InstanceSound, 0x1C);

union MusicEmitterBits
{
    u32 value;
    struct
    {
        u32 track : 16;
        u32 hasPlayer : 1;
        u32 loops : 1;
        u32 interleaved : 1;
        u32 unused19 : 13;
    };
};
CHECK_SIZE(MusicEmitterBits, 4);

struct MusicEmitter
{
    Reference* instance;
    MusicEmitterBits bits;
    MusicPlayer* player;
    f32 distance;
    f32 range;
    f32 volume;
    f32 lastAngle;
};
CHECK_SIZE(MusicEmitter, 0x1C);

enum CutsceneVolumeMode : s32
{
    OwnVolumes = 0,
    FadingToCutsceneVolumes = 1,
    CutsceneVolumes = 2,
    FadingFromCutsceneVolumes = 3,
};

struct HeardSound
{
    f32 left;
    f32 right;
    f32 pitch;
    f32 distance;
    f32 angle;
    f32 unused14[3];
};
CHECK_SIZE(HeardSound, 0x20);

extern "C"
{
    extern SoundPool<InstanceSound> g_InstanceSounds RETAIL(D_003B1B00);
    extern SoundPool<MusicEmitter> g_MusicEmitters RETAIL(D_003B1B18);
    SoundPool<InstanceSound>* ConstructInstanceSounds(SoundPool<InstanceSound>* pool, s32 capacity) RETAIL(FUN_001e4f70);
    SoundPool<MusicEmitter>* ConstructMusicEmitters(SoundPool<MusicEmitter>* pool, s32 capacity) RETAIL(FUN_001e50a0);
    void DestroyMusicEmitters(SoundPool<MusicEmitter>* pool, u32 destroyFlags) RETAIL(FUN_001e8d88);
    void DestroyInstanceSounds(SoundPool<InstanceSound>* pool, u32 destroyFlags) RETAIL(FUN_001e8e38);
    void GrowMusicEmitters(SoundPool<MusicEmitter>* pool) RETAIL(FUN_001e4a70);
    void CopyMusicEmitters(SoundPool<MusicEmitter>* pool, const MusicEmitter* from) RETAIL(FUN_001e48f0);
    void GrowInstanceSounds(SoundPool<InstanceSound>* pool) RETAIL(FUN_001e4d50);
    InstanceSound* AssignInstanceSound(InstanceSound* to, const InstanceSound* from) RETAIL(FUN_001e4c30);
    s32 AllocateMusicEmitter(SoundPool<MusicEmitter>* pool) RETAIL(FUN_001e8ae0);
    s32 AllocateInstanceSound(SoundPool<InstanceSound>* pool) RETAIL(FUN_001e8bf8);
    void FreeInstanceSound(SoundPoolHeader* pool, s32 index) RETAIL(FUN_001e8ab8);
    void FreeMusicEmitter(SoundPoolHeader* pool, s32 index) RETAIL(FUN_001e8b58);
    void ClearMusicEmitters(SoundPoolHeader* pool) RETAIL(FUN_001e8b80);
    void ClearInstanceSounds(SoundPoolHeader* pool) RETAIL(FUN_001e8c70);
    void MusicEmitterIteratorDestroy(SoundPoolIterator<MusicEmitter>* iterator, u32 destroyFlags) RETAIL(FUN_001e5ad8);
    void MusicEmitterIteratorBaseDestroy(SoundPoolIterator<MusicEmitter>* iterator, u32 destroyFlags) RETAIL(FUN_001e5b08);
    void MusicEmitterIteratorFirst(SoundPoolIterator<MusicEmitter>* iterator) RETAIL(func_001E5B38);
    bool MusicEmitterIteratorDone(const SoundPoolIterator<MusicEmitter>* iterator) RETAIL(FUN_001e8ce8);
    MusicEmitter* MusicEmitterIteratorCurrent(const SoundPoolIterator<MusicEmitter>* iterator) RETAIL(FUN_001e5bb0);
    void MusicEmitterIteratorNext(SoundPoolIterator<MusicEmitter>* iterator) RETAIL(FUN_001e5bd0);
    SoundPoolIterator<MusicEmitter>* MusicEmitterIteratorAssign(SoundPoolIterator<MusicEmitter>* iterator,
                                                                const SoundPoolIterator<MusicEmitter>* from) RETAIL(func_001E8D00);
    s32 MusicEmitterIteratorIndex(const SoundPoolIterator<MusicEmitter>* iterator) RETAIL(FUN_001e8d20);
    s32 MusicEmitterIteratorCount(const SoundPoolIterator<MusicEmitter>* iterator) RETAIL(FUN_001e8d28);
    void InstanceSoundIteratorDestroy(SoundPoolIterator<InstanceSound>* iterator, u32 destroyFlags) RETAIL(FUN_001e56e0);
    void InstanceSoundIteratorBaseDestroy(SoundPoolIterator<InstanceSound>* iterator, u32 destroyFlags) RETAIL(FUN_001e5710);
    void InstanceSoundIteratorFirst(SoundPoolIterator<InstanceSound>* iterator) RETAIL(func_001E5740);
    bool InstanceSoundIteratorDone(const SoundPoolIterator<InstanceSound>* iterator) RETAIL(FUN_001e8d38);
    InstanceSound* InstanceSoundIteratorCurrent(const SoundPoolIterator<InstanceSound>* iterator) RETAIL(FUN_001e57b8);
    void InstanceSoundIteratorNext(SoundPoolIterator<InstanceSound>* iterator) RETAIL(FUN_001e57d8);
    SoundPoolIterator<InstanceSound>* InstanceSoundIteratorAssign(SoundPoolIterator<InstanceSound>* iterator,
                                                                  const SoundPoolIterator<InstanceSound>* from) RETAIL(func_001E8D50);
    s32 InstanceSoundIteratorIndex(const SoundPoolIterator<InstanceSound>* iterator) RETAIL(FUN_001e8d70);
    s32 InstanceSoundIteratorCount(const SoundPoolIterator<InstanceSound>* iterator) RETAIL(FUN_001e8d78);

    GameSound* MakeSoundItem(void* builder, u32 classId) RETAIL(FUN_001e5638);
    void DestroySoundItemBuilder(void* builder, u32 destroyFlags) RETAIL(FUN_001e5608);

    void InitSoundStatics(s32 initialise, s32 priority) RETAIL(FUN_001e51d0);
    void SoundStaticInit() RETAIL(FUN_001e8ee8);

    s32 PlaySoundAtPosition(f32 volume, f32 pitch, GameSound* sound, u32 group, ChunkData* chunk, const Vector4* position,
                            s32 voiceKind, s32 last) RETAIL_N32(FUN_001df3c8);
    u32 PlayInstanceSoundAt(f32 volume, f32 pitch, GameSound* sound, u32 group, InstanceContext* instance, s32 voiceKind,
                            s32 last) RETAIL_N32(FUN_001dee98);
    u32 PlayInstanceSound(f32 volume, f32 pitch, GameSound* sound, u32 group, InstanceContext* instance, s32 voiceKind)
        RETAIL_N32(FUN_001df178);
    u32 PlayInstanceSoundById(f32 volume, f32 pitch, u32 id, u32 group, InstanceContext* instance, s32 voiceKind, s32 last)
        RETAIL_N32(FUN_001e5c68);
    u32 PlayUnplacedSoundById(f32 volume, f32 pitch, u32 id, u32 group, InstanceContext* instance, s32 voiceKind)
        RETAIL_N32(FUN_001e5e78);
    u32 PlaySoundByIdAt(f32 volume, f32 pitch, u16 id, s32 group, ChunkData* chunk, const Vector4* position, s32 voiceKind,
                        s32 last) RETAIL_N32(PlaySound_);
    void StopInstanceSound(s32 index) RETAIL(FUN_001e5858);
    void SetInstanceSoundVolume(f32 volume, s32 index) RETAIL_N32(FUN_001e58f8);
    void SetInstanceSoundPitch(f32 pitch, s32 index) RETAIL_N32(FUN_001e5950);
    u32 UpdateVoiceAt(SoundVoice* voice, GameSound* sound, const Vector4* position) RETAIL(FUN_001e6298);
    u32 SoundAtPlace(f32 volume, f32 range, f32 lastAngle, s32 pitch, const Vector4* position, f32* out)
        RETAIL_N32(FUN_001e0a20);
    void UpdateInstanceSounds() RETAIL(FUN_001dd730);
    void UpdateMusicEmitters() RETAIL(FUN_001de488);
    void StopMusicEmitters() RETAIL(FUN_001dea10);
    u32 AddMusicEmitter(f32 range, InstanceContext* instance, const MusicRequest* request) RETAIL_N32(FUN_001de2a0);
    u32 ChunkToListener(struct ChunkMatrixCache* cache, ChunkData* chunk, const Matrix4x4* view, Matrix4x4* out) RETAIL(FUN_001dd640);

    extern SoundCore g_SoundCores[SoundCoreCount] RETAIL(D_003B14C0);
    extern Reference* g_SoundListener RETAIL(D_0030A8A0);
    extern MusicSystem* g_Music RETAIL(G_UnkStructOfSize_0xe0);
    extern GroupVolume g_GroupVolumes[VolumeGroupCount] RETAIL(D_003D6F20);
    extern u8 g_SoundLentToMovie RETAIL(D_00309E5C);
    extern f32 g_PitchScale RETAIL(D_00309E74);
    extern u32 g_MusicStereo RETAIL(D_00309E68);
    extern f32 g_GroupFadeTime RETAIL(D_00309E60);
    extern f32 g_GroupFade RETAIL(D_00309E64);
    extern f32 g_SoundRange RETAIL(D_0030AC94);
    extern s32 g_FramesSinceKeepAlive RETAIL(D_0030A898);
    extern u8 g_MusicRequestPending RETAIL(D_00309E80);
    extern u32 g_PendingMusicSlot RETAIL(D_00309E7C);
    extern const MusicRequest g_PendingMusicRequest RETAIL(D_002E7918);
    extern u8 g_MusicSlotsPending[MusicSlotCount] RETAIL(D_0030AC90);

    s32 VoiceNumber(const SoundVoice* voice);
    u32 SoundGroupOf(s32 group) RETAIL(FUN_001e6580);

    void SetReverbVolume(f32 left, f32 right, SoundCore* core) RETAIL_N32(FUN_001e60b0);
    void SetReverbDepth(f32 left, f32 right, SoundCore* core) RETAIL_N32(FUN_001e6108);
    void SetReverb(SoundCore* core, s32 mode, u32 delay, u32 feedback) RETAIL(FUN_001e6138);
    void SetReverbFromSettings(SoundCore* core, const u8* settings) RETAIL(FUN_001df8f0);
    SoundVoice* FindFreeVoice(s32 reverbMode, s32 steal) RETAIL(FUN_001dff30);
    void MuteVoice(SoundVoice* voice) RETAIL(FUN_001e6398);
    void ReleaseVoice(SoundVoice* voice) RETAIL(FUN_001e68c0);
    SoundVoice* VoiceOfNumber(u32 number) RETAIL(FUN_001e6988);
    void UpdateSoundCore(SoundCore* core) RETAIL(FUN_001df7b0);
    s32 UseReverb(const struct ReverbSettings* settings) RETAIL(FUN_001e0368);
    s32 ListenerVoiceKind() RETAIL(FUN_0022f208);
    void UpdateCutsceneVolumes(f32 time) RETAIL(FUN_001df670);
    void CreateMusic() RETAIL(FUN_001e6880);
    void LendMusicPlayer(MusicPlayer* player, u32 lend) RETAIL(FUN_001e6cd0);
    s32 ApplyMusicVolume(MusicPlayer* player) RETAIL(FUN_001e6e10);
    void FadeMusicOut(f32 time, MusicPlayer* player, u32 stops) RETAIL_N32(FUN_001e6c20);
    void FadeMusicTo(f32 left, f32 right, f32 time, MusicPlayer* player) RETAIL_N32(FUN_001e6e30);
    MusicPlayer* ConstructMusicPlayer(MusicPlayer* player) RETAIL(FUN_001e6c90);
    u32 FadeMusic(f32 time, MusicPlayer* player) RETAIL_N32(FUN_001e0fd0);
    void ReadSoundParameters(u16* parameters, Stream* stream) RETAIL(FUN_001e6b58);
    f32 RemainingShare(f32 part, f32 whole, f32 total) RETAIL(FUN_001e5c50);
    void ClearReverbs() RETAIL(FUN_001e6a98);
    void RestoreReverbs() RETAIL(FUN_001e6ac0);

    u32 UpdateVoice(SoundVoice* voice) RETAIL(FUN_001e63e0);
    s32 SetVoicePitch(SoundVoice* voice, s32 pitch) RETAIL(FUN_001e6498);
    s32 SetVoiceVolume(f32 left, f32 right, SoundVoice* voice) RETAIL_N32(FUN_001e64f0);
    void SetVoiceReverb(SoundVoice* voice, s32 on) RETAIL(FUN_001e6620);
    s32 PlaySoundOnVoice(f32 volume, f32 pitchScale, SoundVoice* voice, GameSound* sound, u32 group, s32 last)
        RETAIL_N32(FUN_001dfa38);
    u32 PlaySound(f32 volume, f32 pitchScale, GameSound* sound, s32 group, s32 voiceKind, s32 last) RETAIL_N32(FUN_001e5d98);
    void FadeSoundGroups(f32 time) RETAIL(FUN_001e68a8);
    GameSound* SoundById(u16 id) RETAIL(GetSoundAddress);
    u32 PlaySoundById(f32 volume, f32 pitchScale, u32 id, s32 group, s32 voiceKind, s32 last) RETAIL_N32(FUN_001e5d10);
    s32 PlaySoundAt(f32 volume, f32 pitchScale, SoundVoice* voice, GameSound* sound, u32 group, const Vector4* position, s32 last)
        RETAIL_N32(FUN_001dfbc0);
    void FreeSoundSamples(u32 unused, u32 sound) RETAIL(FUN_001e6b38);

    void PauseSound() RETAIL(FUN_001e65e0);
    void ResumeSound() RETAIL(FUN_001e6600);
    void ResetSound() RETAIL(FUN_001e66a8);
    void SetGroupVolume(f32 left, f32 right, s32 group) RETAIL_N32(FUN_001e6778);
    void StopAllSound() RETAIL(FUN_001e0560);
    u32 UpdateSound(s32 paused, TimeClock* clock) RETAIL(FUN_001e0768);
    MusicSystem* ConstructMusic(MusicSystem* music) RETAIL(FUN_001dfde8);

    s32 PlayMusicRequest(u32 slot, const MusicRequest* request) RETAIL(FUN_001ddff0);
    extern u8 g_AlphaPresetsBlock[] RETAIL(G_AlphaRegPresets);
    constexpr u32 PendingMusicRequestsOffset = 0x30;
    constexpr u32 GroupScalesOffset = 0x70;
    u32 PlayPreparedMusic(f32 left, f32 right, f32 fadeTime, s32 slot) RETAIL_N32(FUN_001e59b0);
    u32 FadeOutMusicSlot(f32 time, s32 slot) RETAIL_N32(FUN_001e5a20);
    u32 MusicSlotPrepared(s32 slot) RETAIL(FUN_001e5a68);
    u32 MusicSlotPlaying(s32 slot) RETAIL(FUN_001e5aa0);
    MusicPlayer* TakeMusicPlayer(f32 distance) RETAIL(FUN_001debc0);
    void UpdatePlayingSounds(f32 time, bool paused) RETAIL_N32(FUN_001dddd0);
    struct MusicTrack* FindMusicTrack(SoundBankFiles* bank, u32 track) RETAIL(FUN_002addb0);
    extern SoundBankFiles g_MusicBank RETAIL(D_0030A8A8);
    extern SoundBankFiles g_VoiceBank RETAIL(D_0030A8B0);
    void SetMusicBank(const char* name) RETAIL(FUN_001e6a10);
    void SetVoiceBank(const char* name) RETAIL(FUN_001e6a70);
    void CreateMusicBuffers(MusicPlayer* player, SoundBankFiles* bank) RETAIL(FUN_001e6d48);
    void StartMusic(MusicPlayer* player, SoundBankFiles* bank, const u32* request) RETAIL(FUN_001e10f8);
    s32 PlayMusic(f32 left, f32 right, f32 fadeTime, MusicPlayer* player) RETAIL_N32(FUN_001e6fc0);
    void StopMusic(MusicPlayer* player) RETAIL(FUN_001e7060);
    s32 SetMusicPitch(f32 scale, MusicPlayer* player) RETAIL_N32(FUN_001e6e78);
    s32 SetMusicVolume(f32 left, f32 right, MusicPlayer* player) RETAIL_N32(FUN_001e14b8);
    bool UpdateMusic(f32 time, MusicPlayer* player, s32 paused) RETAIL_N32(FUN_001e1730);
    void* LendMusicBuffer() RETAIL(FUN_001e0940);
    void ReclaimMusicBuffers() RETAIL(FUN_001e69c0);
    f32 GroupVolumeLevel(s32 group) RETAIL(FUN_001e6838);
    void SetMusicStereo(u32 mode) RETAIL(FUN_001e6920);
    extern s32 g_CutsceneVolumeMode RETAIL(D_00309E6C);
    extern f32 g_CutsceneVolumeFade RETAIL(D_00309E70);
    void FadeToCutsceneVolumes() RETAIL(FUN_001e6068);
    void FadeFromCutsceneVolumes() RETAIL(FUN_001e6080);
}

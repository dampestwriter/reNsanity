#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/array.h"
#include "game/clock.h"
#include "game/cutscenes.h"
#include "game/font.h"
#include "game/math.h"
#include "game/pads.h"
#include "game/string.h"

struct RenderTargetDescription
{
    struct GameRendererController* controller;
    s32 offsetX;
    s32 offsetY;
    s32 width;
    s32 height;
    u32 clearColor;
    s32 displayWidth;
    s32 displayHeight;
    Matrix4x4 clipToScreen;
    s32 x;
    s32 y;
    u8* packet;
    u32 unused6C;

    static RenderTargetDescription* Construct(RenderTargetDescription* description, struct GameRendererController* controller)
        RETAIL(FUN_001a2458);
    static RenderTargetDescription* Copy(RenderTargetDescription* description, const RenderTargetDescription* other)
        RETAIL(FUN_001a24b0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001a2528);
};
CHECK_SIZE(RenderTargetDescription, 0x70);

class Font;
struct FontTexts;
struct QueuedShape;
struct GameRendererController;
struct RenderView;

union RendererFlags
{
    u32 value;
    struct
    {
        u32 draws : 1;
        u32 unused1 : 3;
        u32 clearsColour : 1;
        u32 clearsDepth : 1;
        u32 unused6 : 26;
    };

    enum Mask : u32
    {
        Draws = 0x1,
        ClearsColour = 0x10,
        ClearsDepth = 0x20,
    };
};
CHECK_SIZE(RendererFlags, 4);

struct Renderer
{
    static constexpr u32 OverlayLayers = 6;

    GameRendererController* controller;
    RenderView* view;
    RenderTargetDescription* target;
    RendererFlags flags;
    u32 colour;
    u32 unused14;
    PointerArray<FontTexts> texts;
    Font* font;
    Vector2 textScale;
    TextAlignment textAlignment;
    QueuedShape* layers[OverlayLayers];
    QueuedShape* layerEnds[OverlayLayers];

    static Renderer* Construct(Renderer* renderer, struct GameRendererController* controller,
                               const RenderTargetDescription* target) RETAIL(FUN_001a09b0);
};
CHECK_OFFSET(Renderer, layerEnds, 0x50);
CHECK_SIZE(Renderer, 0x68);

struct RendererPool
{
    s16 capacity;
    s16 growth;
    s16 used;
    s16 freeHead;
    s16* links;
    Renderer** items;
    const GccVTableEntry* vtable;
};
CHECK_SIZE(RendererPool, 0x14);

extern "C"
{
    RendererPool* RendererPoolConstruct(RendererPool* pool) RETAIL(FUN_001a6040);
    void RendererPoolDestroy(RendererPool* pool, u32 destroyFlags) RETAIL(FUN_001a26e0);
    void RendererPoolGrow(RendererPool* pool) RETAIL(FUN_0019fd50);
    s32 RendererPoolTake(RendererPool* pool) RETAIL(FUN_001a6600);
    s32 RendererPoolAdd(RendererPool* pool, Renderer* const* renderer) RETAIL(FUN_001a5fa8);
    Renderer** RendererPoolFirst(RendererPool* pool) RETAIL(FUN_001a6078);
}

struct RendererWalk
{
    const GccVTableEntry* vtable;
    s16 index;
    s16 passed;
    RendererPool* pool;

    void Destroy(u32 destroyFlags) RETAIL(FUN_001a10e8);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_001a1118);
    void First() RETAIL(FUN_001a1148);
    u32 IsDone() RETAIL(FUN_001a11c0);
    Renderer** Current() RETAIL(FUN_001a1258);
    void Next() RETAIL(FUN_001a11d8);
    RendererWalk* Assign(const RendererWalk* other) RETAIL(FUN_001a2910);
    s32 Index() RETAIL(FUN_001a2930);
    s32 Count() RETAIL(FUN_001a2938);
};
CHECK_SIZE(RendererWalk, 0xC);

extern "C"
{
    extern const GccVTableEntry g_RendererWalkVTable[] RETAIL(RendererUtil_Methods);
    extern const GccVTableEntry g_RendererWalkBaseVTable[] RETAIL(D_002F6360);
}

struct GameRendererController
{
    enum Slot : u32
    {
        BeginFrameSlot = 3,
        UpdateSlot = 4,
        BeforeDrawingSlot = 5,
        AfterDrawingSlot = 6,
        DrawRendererScenesSlot = 8,
        AfterGameRenderSlot = 9,
        FinishSceneSlot = 10,
        SetScreenOffsetSlot = 12,
        RenderSlot = 13,
        PresentSlot = 14,
        CreateRendererSlot = 18,
    };

    RendererPool renderers;
    Vector2 screenOffset;
    const GccVTableEntry* vtable;

    static GameRendererController* Construct(void* memory, s32 width, s32 height, bool pal) RETAIL(InitRenderer_);
    static GameRendererController* ConstructBase(GameRendererController* controller) RETAIL(FUN_001a10b0);
    void BaseDestroy(u32 destroyFlags) RETAIL(FUN_0019d088);
    void Destroy(u32 destroyFlags) RETAIL(FUN_001a0598);
    u32 None2() RETAIL(FUN_001a05c0);
    void ClearFrames() RETAIL(FUN_0019d250);
    void StepAnimations(TimeClock* clock) RETAIL(FUN_001a05c8);
    void CountCameraRenderers() RETAIL(FUN_0019d3f0);
    void DrawScenes() RETAIL(FUN_0019d578);
    void DrawOverlays() RETAIL(FUN_0019d6e0);
    void FinishSceneWithEffects() RETAIL(FUN_001a0608);
    void PresentOverlay() RETAIL(FUN_001a1270);
    void BaseSetScreenOffset(const Vector2* offset) RETAIL(FUN_0019d840);
    void MoveScreen(const Vector2* offset) RETAIL(FUN_001a06d0);
    Renderer* MakeRenderer(RenderTargetDescription* description, u32 unused) RETAIL(FUN_001a03f0);
    void Nothing5() RETAIL(FUN_001a00e0);
    void Nothing6() RETAIL(FUN_001a00e8);
    void Nothing15() RETAIL(FUN_001a06a0);
    void Nothing16() RETAIL(FUN_001a06a8);
    void Nothing17() RETAIL(FUN_001a06b0);
    void Nothing19() RETAIL(FUN_001a06b8);
    void Nothing20() RETAIL(FUN_001a06c0);
    void Nothing21() RETAIL(FUN_001a06c8);
    void BaseNothing10() RETAIL(FUN_001a00d0);
    void BaseNothing14() RETAIL(FUN_001a00d8);

    void BeginFrame()
    {
        CallVirtual<void>(this, vtable, BeginFrameSlot);
    }

    void Update(TimeClock* clocks)
    {
        CallVirtual<void>(this, vtable, UpdateSlot, clocks);
    }

    void EndFrame()
    {
        CallVirtual<void>(this, vtable, BeforeDrawingSlot);
    }

    void AfterEndFrame()
    {
        CallVirtual<void>(this, vtable, AfterDrawingSlot);
    }

    void DrawRendererScenes()
    {
        CallVirtual<void>(this, vtable, DrawRendererScenesSlot);
    }

    void AfterGameRender()
    {
        CallVirtual<void>(this, vtable, AfterGameRenderSlot);
    }

    void FinishScene(u32 effects)
    {
        CallVirtual<void>(this, vtable, FinishSceneSlot, effects);
    }

    void SetScreenOffset(const Vector2* offset)
    {
        CallVirtual<void>(this, vtable, SetScreenOffsetSlot, offset);
    }

    void Render()
    {
        CallVirtual<void>(this, vtable, RenderSlot);
    }

    void Present(bool withoutSending)
    {
        CallVirtual<void>(this, vtable, PresentSlot, withoutSending);
    }

    void PresentFrame() RETAIL(Render);
    void PresentFrameUnlessHeld(bool held) RETAIL(FUN_001a0540);
    void EndScene(u32 effects) RETAIL(FUN_001a0638);

    Renderer* CreateRenderer(RenderTargetDescription* description, u32 unused)
    {
        return CallVirtual<Renderer*>(this, vtable, CreateRendererSlot, description, unused);
    }
};
CHECK_OFFSET(GameRendererController, vtable, 0x1C);

union VideoControllerBits
{
    u32 value;
    struct
    {
        u32 unused0 : 1;
        u32 relative : 1;
        u32 unused2 : 5;
        u32 nextPartRead : 1;
        u32 firstPartRead : 1;
        u32 waitingForMusic : 1;
        u32 stopped : 1;
        u32 skippable : 1;
        u32 musicOnly : 1;
        u32 musicAsked : 1;
        u32 unused14 : 18;
    };

    enum Mask : u32
    {
        Relative = 0x2,
        ConstructorCleared = 0x3FFF,
    };
};
CHECK_SIZE(VideoControllerBits, 4);

struct VideoController
{
    enum State : u32
    {
        StateIdle = 0,
        StateQueued = 1,
        StateReady = 2,
        StatePlaying = 3,
        StatePaused = 4,
        StateFinished = 5,
    };

    static constexpr u32 ModelCount = 15;
    static constexpr u32 TrackCount = 32;
    static constexpr u32 DiscErrorFrames = 13;

    void* resourceManager;
    VideoControllerBits bits;
    u32 state;
    u32 pausedState;
    u32 waitedFrames;
    struct GameObject* object;
    InstanceContext* instance;
    u32 unused1C;
    Matrix4x4 origin;
    struct ChunkData* chunk;
    TimeClock* clock;
    String skipHint;
    String discErrorTitle;
    u16 models[ModelCount];
    InstanceContext* modelInstances[ModelCount];
    u32 unusedDC;
    u16 modelCount;
    u8 clockIndex;
    PlayedCameraTrack cameraTrack;
    PlayedInstanceTrack instanceTracks[TrackCount];
    PlayedEmitterTrack emitterTracks[TrackCount];
    PlayedSoundTrack soundTracks[TrackCount];
    s32 currentPart;
    u32 readPart;
    Cutscene* cutscene;
    Cutscene* unused150C;
    Cutscene* nextPart;
    void* unused1514;
    u32 startTime;
    u32 now;
    u16 part;
    u16 frame;
    u16 partFrame;
    f32 frameShare;
    u8 unused152C[0x15B0 - 0x152C];

    void Pause() RETAIL(FUN_0029eed8);
    void Resume() RETAIL(FUN_0029eef0);
    void Update() RETAIL(FUN_0029ec60);
    void Skip() RETAIL(FUN_0029b658);
    void Reset() RETAIL(FUN_0029e5a0);
};
CHECK_OFFSET(VideoController, origin, 0x20);
CHECK_OFFSET(VideoController, skipHint, 0x68);
CHECK_OFFSET(VideoController, models, 0x80);
CHECK_OFFSET(VideoController, modelInstances, 0xA0);
CHECK_OFFSET(VideoController, modelCount, 0xE0);
CHECK_OFFSET(VideoController, cameraTrack, 0xE4);
CHECK_OFFSET(VideoController, instanceTracks, 0x100);
CHECK_OFFSET(VideoController, emitterTracks, 0x900);
CHECK_OFFSET(VideoController, soundTracks, 0xF00);
CHECK_OFFSET(VideoController, currentPart, 0x1500);
CHECK_OFFSET(VideoController, startTime, 0x1518);
CHECK_OFFSET(VideoController, frameShare, 0x1528);
CHECK_SIZE(VideoController, 0x15B0);

union SaveCodeBits
{
    u32 value;
    struct
    {
        u32 operation : 4;
        u32 asked : 4;
        u32 screen : 8;
        u32 answer : 4;
        u32 chosen : 4;
        u32 targetSlot : 4;
        u32 saveDue : 1;
        u32 savingDue : 1;
        u32 unused30 : 2;
    };
};
CHECK_SIZE(SaveCodeBits, 4);

union SaveCodeResults
{
    u32 value;
    struct
    {
        u32 slot : 4;
        u32 flagged : 1;
        u32 fresh : 1;
        u32 unused6 : 26;
    };
};
CHECK_SIZE(SaveCodeResults, 4);

struct SaveCode
{
    enum Slot : u32
    {
        AskSlot = 1,
        ShowChoicesSlot = 2,
        ShowSlotsSlot = 3,
        OperationDoneSlot = 4,
        WaitingSlot = 5,
        FinishSlot = 6,
        UpdateSlot = 8,
        RenderSlot = 9,
    };

    enum Answer : u32
    {
        AnswerNone = 0,
        AnswerFirst = 1,
        AnswerBack = 2,
        AnswerThird = 3,
    };

    SaveCodeBits bits;
    SaveCodeResults results;
    String name;
    class SaveDevice* device;
    const GccVTableEntry* vtable;

    static SaveCode* Construct(SaveCode* code, const char* name, SaveDevice* device) RETAIL(FUN_002a7eb8);
    void OperationDone(u32 operation) RETAIL(FUN_002a1428);
    u32 Waiting(u32 screen) RETAIL(FUN_002a1910);
    void Finish(u32 flagged, u32 saveDue) RETAIL(FUN_002a7e58);
    void Frame(TimeClock* clock) RETAIL(FUN_002a1c58);
    void TakeAnswer() RETAIL(FUN_002a0fd0);
    const char* Message(s32 message) RETAIL(FUN_002a7fa8);
    void MessageText(s32 message, String* text) RETAIL(FUN_002a1fb0);

    void Update(TimeClock* clock)
    {
        CallVirtual<void>(this, vtable, UpdateSlot, clock);
    }

    void Render(Renderer* renderer)
    {
        CallVirtual<void>(this, vtable, RenderSlot, renderer);
    }
};
CHECK_SIZE(SaveCode, 0x1C);

class GameMovieController;
struct ChunkLoadingManager;
struct GameResources;

extern "C"
{
    extern GameRendererController* G_GameRendererController;
    extern GameTimeController* G_GameClockController;
    extern PadControllerInterface* G_GamePadController;
    extern GameMovieController* G_GameMovieController;
    extern VideoController* G_VideoController;
    extern SaveCode* g_SaveManager RETAIL(G_UnkStruct_5C0);
    extern Renderer* G_Renderer_;
    extern ChunkLoadingManager* G_ChunkLoadingManager_;
    extern GameResources* G_GameResourcesObjectPointer;

    extern s32 g_ScreenWidth RETAIL(D_00309AE4);
    extern s32 g_ScreenHeight RETAIL(D_00309AE8);
    extern bool g_Pal RETAIL(D_00309AEC);

    void CreateMusic() RETAIL(FUN_001e6880);

    u32 ResourcesStep(GameResources* resources) RETAIL(FUN_002651a0);
    void FlushGraphicsQueues();
}

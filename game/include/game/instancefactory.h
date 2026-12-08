#pragma once

#include "abi.h"
#include "common.h"
#include "game/array.h"
#include "gcc2.h"

struct ChunkEntry;
struct GameResources;
struct InstanceContext;
struct InstanceTemplate;

union InstanceFactoryFlags
{
    static constexpr u32 NoSubtype = 0xFF;

    u32 value;
    struct
    {
        u32 givesIds : 1;
        u32 unused1 : 1;
        u32 instanceProperties : 1;
        u32 givesFlagSlots : 1;
        u32 unused4 : 1;
        u32 subtype : 8;
        u32 unused13 : 19;
    };
};
CHECK_SIZE(InstanceFactoryFlags, 4);

struct InstanceFactory
{
    static constexpr u32 NotChunkOwn = 0x2000;

    u32 creationFlags;
    u32 clearedFlags;
    InstanceFactoryFlags flags;
    u16 unused0C;
    u16 unused0E;
    GameResources* resources;
    PointerArray<InstanceTemplate> templates;
    const GccVTableEntry* vtable;
    u8 unused28[0x34 - 0x28];

    void SetGivesIds() RETAIL(FUN_002627b0);
    void ClearGivesIds() RETAIL(FUN_002627c0);
    void ClearUnused1() RETAIL(FUN_002627d8);
    void SetInstanceProperties() RETAIL(FUN_002627f0);
    void SetGivesFlagSlots() RETAIL(FUN_00262808);
    void ClearGivesFlagSlots() RETAIL(FUN_00262818);
    void SetUnused4() RETAIL(FUN_00262830);
    void ClearUnused4() RETAIL(FUN_00262840);
};
CHECK_OFFSET(InstanceFactory, templates, 0x14);
CHECK_OFFSET(InstanceFactory, vtable, 0x24);
CHECK_SIZE(InstanceFactory, 0x34);

extern "C"
{
    extern InstanceFactory* g_InstanceFactory RETAIL(G_GameResourcesManager_);

    InstanceContext* CreateInstanceContext(InstanceFactory* factory, ChunkEntry* chunk, struct ObjectInstance* instance)
        RETAIL(CreateInstanceContext);
    InstanceContext* CreateInstance(InstanceFactory* factory, ChunkEntry* chunk, u32 objectId, const struct Vector4* position,
                                    const s32* angles) RETAIL(CreateInstance);
    InstanceContext* CreateInstanceFrom(InstanceFactory* factory, ChunkEntry* chunk, InstanceContext* source, u32 objectId,
                                        const struct Vector4* position, const s32* angles, u32 useObjectProperties)
        RETAIL(FUN_0025ecd0);
    struct GameNode* MakeObjectNode(InstanceFactory* factory, ChunkEntry* chunk, struct ObjectInstance* instance,
                                    InstanceContext* context, struct GameNode* modelNode) RETAIL(FUN_0025dfa0);
    InstanceContext* CreateTriggerContext(InstanceFactory* factory, ChunkEntry* chunk, class MessageTrigger* trigger) RETAIL(FUN_0025e558);
    InstanceContext* CreateCameraContext(InstanceFactory* factory, ChunkEntry* chunk, class CameraTrigger* camera) RETAIL(FUN_0025e888);
}

struct InstanceCreator
{
    struct ObjectInstance* instance;
    struct GameObject* object;
    InstanceContext* context;

    static InstanceCreator* Construct(InstanceCreator* creator, struct ObjectInstance* instance, GameResources* resources,
                                      InstanceContext* context) RETAIL(InitInstanceConstructor);
    void Destroy(u32 destroyFlags) RETAIL(DestroyInstanceConstructor);
};

extern "C"
{
    u32 BaseFactoryCanMake(InstanceFactory* factory) RETAIL(FUN_002623f8);
    struct GameNode* BaseFactoryTypeNode(InstanceFactory* factory) RETAIL(FUN_002624c8);
    struct GameNode* BaseFactoryObjectNode(InstanceFactory* factory, ChunkEntry* chunk) RETAIL(FUN_00262488);
    struct GameNode* MakeModelNode(InstanceFactory* factory, ChunkEntry* chunk, struct ObjectInstance* instance)
        RETAIL(GetOgiNodeFromInstance);
    struct TriggerNode* BaseFactoryTriggerNode(InstanceFactory* factory, ChunkEntry* chunk, class LayoutTrigger* trigger)
        RETAIL(FUN_002624d0);
    struct CameraNode* BaseFactoryCameraNode(InstanceFactory* factory, ChunkEntry* chunk, class CameraTrigger* camera)
        RETAIL(FUN_00262550);
    void GiveFactorySubtype(InstanceFactory* factory, ChunkEntry* chunk, class PropertyHolder* holder) RETAIL(FUN_00262728);
    InstanceContext* BaseFactoryStandIn(InstanceFactory* factory, ChunkEntry* chunk, struct GameObject* object,
                                        struct ObjectInstance* instance, InstanceContext* context) RETAIL(FUN_002625a0);
    void BaseFactoryDestroy(InstanceFactory* factory, u32 destroyFlags) RETAIL(FUN_002626c8);
    u32 GameFactoryCanMake(InstanceFactory* factory) RETAIL(FUN_0013f180);
    struct GameNode* MakeTypeNode(InstanceFactory* factory, ChunkEntry* chunk, struct ObjectInstance* instance,
                                  InstanceContext* context, struct GameNode* objectNode) RETAIL(GetNodeBasedOnInstanceType);
    struct GameNode* MakeAgentObjectNode(InstanceFactory* factory, ChunkEntry* chunk, struct GameObject* object)
        RETAIL(GetInstanceNodeFromObject);
    struct TriggerNode* GameFactoryTriggerNode(InstanceFactory* factory, ChunkEntry* chunk, class LayoutTrigger* trigger,
                                               InstanceContext* context) RETAIL(GetTriggerNode);
    struct CameraNode* GameFactoryCameraNode(InstanceFactory* factory, ChunkEntry* chunk, class CameraTrigger* camera,
                                             InstanceContext* context) RETAIL(FUN_0013f1b8);
    void GameFactoryDestroy(InstanceFactory* factory, u32 destroyFlags) RETAIL(FUN_0013f250);
    InstanceContext* GameFactoryStandIn(InstanceFactory* factory, ChunkEntry* chunk, struct GameObject* object,
                                        struct ObjectInstance* instance, InstanceContext* context) RETAIL(FUN_0012dee0);
    InstanceFactory* ConstructGameFactory(InstanceFactory* factory, GameResources* resources) RETAIL(FUN_0013f218);
    InstanceFactory* ConstructBaseFactory(InstanceFactory* factory, GameResources* resources) RETAIL(FUN_00262648);
}

extern "C"
{
    struct GameNode* MakeObjectModelNode(struct GameObject* object) RETAIL(GetOgiNodeFromObject);
    struct ModelNode* MakePlainModelNode(u16 model) RETAIL(FUN_002599b0);
    InstanceContext* MakeModelInstance(struct ChunkData* chunk, u16 model, const struct Matrix4x4* matrix) RETAIL(FUN_00259a48);
    InstanceContext* MakeCameraInstance(struct ChunkData* chunk, const struct Matrix4x4* matrix) RETAIL(FUN_00259ce0);
}

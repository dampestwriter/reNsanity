#pragma once

#include "abi.h"
#include "common.h"
#include "game/agentlab.h"
#include "game/properties.h"
#include "game/resources.h"
#include "game/string.h"

class Stream;
struct ScriptPack;

struct ResourceIdList
{
    static constexpr u32 BlockIds = 16;

    u32 countOrMore;
    u16 ids[BlockIds];

    void Read(Stream* stream) RETAIL(FUN_00262c98);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00262b08);
    void Add(const u16* id) RETAIL(FUN_00263b40);
};
CHECK_SIZE(ResourceIdList, 0x24);

struct ResourceIdIterator
{
    const GccVTableEntry* vtable;
    ResourceIdList* list;
    ResourceIdList* block;
    u32 index;

    void Destroy(u32 destroyFlags) RETAIL(FUN_00262bc8);
    void First() RETAIL(FUN_00262bf8);
    bool IsDone() RETAIL(FUN_00262c20);
    u16* Current() RETAIL(GetNextObjectElemIdAddress);
    void Next() RETAIL(FUN_00262c30);
    void DestroyBase(u32 destroyFlags) RETAIL(FUN_00262b98);
};
CHECK_SIZE(ResourceIdIterator, 0x10);

struct ResourceReferences
{
    static constexpr u32 KindCount = 7;

    u32 kinds;
    ResourceIdList* lists[KindCount];

    static void Construct(ResourceReferences* references, Stream* stream) RETAIL(ReadResourceReferences);
    static ResourceReferences* ConstructEmpty(ResourceReferences* references) RETAIL(FUN_00262ae0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025f640);
};
CHECK_SIZE(ResourceReferences, 0x20);

enum ResourceKind : u32
{
    ResourceObjects,
    ResourceModels,
    ResourceAnimations,
    ResourceCodeModels,
    ResourceScripts,
    ResourceUnused,
    ResourceSounds,
};

struct CodeModel
{
    enum Kind : u8
    {
        KindPickup = 0x11,
        KindProjectile = 0x12,
        KindNone = 0xFF,
    };

    static constexpr u8 NoSlot = 0xFF;

    u32 bits;
    u32 id;
    u8 kind;
    u8 slot;
    u8 packCount;
    u8 unused0B;
    ScriptPack* packs;
    ScriptCommand* command;
    u16* packIds;

    static CodeModel* Construct(CodeModel* model) RETAIL(FUN_00263840);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00263898);
    void Read(Stream* stream) RETAIL(ReadCodeModel);
};
CHECK_SIZE(CodeModel, 0x18);

struct ScriptPack
{
    u32 count;
    ScriptCommand* commands;

    void Run(void* node) RETAIL(ExecuteGameObjectAppendCommands);
};

template <typename T>
struct ObjectArray
{
    T* items;
    u32 count;
};

union ObjectHeader
{
    u32 words[3];
    struct
    {
        u32 exitPoints : 6;
        u32 reactJoints : 6;
        u32 subtype : 8;
        u32 type : 8;
        u32 hasProperties : 1;
        u32 readsProperties : 1;
        u32 readsReferences : 1;
        u32 unused31 : 1;
        u8 unused4;
        u8 behaviourSlots;
        u8 unused6;
        u8 triggerBehaviourCount;
        u8 soundSlots;
        u8 unused9[3];
    };
};
CHECK_SIZE(ObjectHeader, 0xC);

union TriggerBehaviour
{
    u32 value;
    struct
    {
        u32 message : 10;
        u32 starter : 14;
        u32 runner : 1;
        u32 unused25 : 7;
    };
};
CHECK_SIZE(TriggerBehaviour, 4);

constexpr u16 NoObjectId = 0xFFFF;
constexpr u16 AnyObjectId = 0xFFFF;

constexpr u16 NoSoundSlot = 0xFFFF;

struct GameObject
{
    enum Type : u32
    {
        TypeCharacter,
        TypePickup,
        TypeCrate,
        TypeCreature,
        TypeGenericObject,
        TypeGrabbable,
        TypePayGate,
        TypeGraple,
        TypeProjectile,
        TypeCount,
    };

    u32 bits;
    s32 id;
    ObjectHeader header;
    String name;
    PropertyList* properties;
    ResourceReferences* references;
    ScriptPack scripts;
    ObjectArray<TriggerBehaviour> triggerBehaviours;
    ObjectArray<u16> models;
    ObjectArray<u16> animations;
    ObjectArray<u16> behaviours;
    ObjectArray<u16> objects;
    ObjectArray<u16> sounds;

    static GameObject* Construct(GameObject* object, Stream* stream) RETAIL(CreateGameObject);
    static GameObject* ConstructEmpty(GameObject* object) RETAIL(FUN_0025d1e0);
    void Read(Stream* stream) RETAIL(ReadGameObject);
    void Destroy(u32 destroyFlags) RETAIL(FUN_0025d380);
};
CHECK_OFFSET(GameObject, header, 0x8);
CHECK_OFFSET(GameObject, name, 0x14);
CHECK_OFFSET(GameObject, scripts, 0x28);
CHECK_OFFSET(GameObject, sounds, 0x58);
CHECK_SIZE(GameObject, 0x60);

extern "C"
{
    u16* GetObjectModelId(u16* id, const GameObject* object, u32 slot) RETAIL(GetOgiID_FromScriptSlots);
    u16* GetObjectAnimationId(u16* id, const GameObject* object, u32 slot) RETAIL(GetAnimID_FromObject);
    u16* GetObjectBehaviourId(u16* id, const GameObject* object, u32 slot) RETAIL(GetScriptId_FromScriptSlot);
    u16* GetObjectSoundId(u16* id, const GameObject* object, u32 slot) RETAIL(GetSoundID_FromObject);
    void ReadObjectWord(u32* word, Stream* stream) RETAIL(FUN_00263a38);
    void ReadResourceId(u16* id, Stream* stream) RETAIL(FUN_00263ab0);
    const u32* GetObjectTriggerBehaviour(const GameObject* object, u32 index) RETAIL(GetTriggerReceiver);
    ScriptPack* ConstructScriptPack(ScriptPack* pack) RETAIL(InitGameObjectScriptAppend);
    void ReadScriptPack(ScriptPack* pack, Stream* stream) RETAIL(LoadScriptPack);
    void DestroyScriptPack(ScriptPack* pack, u32 destroyFlags) RETAIL(FUN_00251910);
    void LoadObjectResources(ResourceReferences* references, const u16* objectId, struct GameResources* resources)
        RETAIL(LoadObjectResources);
    void ReleaseObjectResources(ResourceReferences* references, const u16* objectId, struct GameResources* resources)
        RETAIL(FUN_00260310);
}

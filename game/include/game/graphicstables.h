#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/archive.h"
#include "game/readers.h"
#include "game/resources.h"
#include "game/string.h"

class Stream;
struct Material;
struct GameTexture;
struct RigidModelData;
struct RigidModel;
struct Skin;
struct BlendSkin;
struct Lod;
struct Sky;

struct MaterialResource
{
    ResourceHeader header;
    Material* material;
    u8 unused0C;
};
CHECK_SIZE(MaterialResource, 0x10);

struct TextureKind
{
    using Item = GameTexture;
};

struct MaterialKind
{
    using Item = MaterialResource;
};

struct ModelKind
{
    using Item = RigidModelData;
};

struct RigidModelKind
{
    using Item = RigidModel;
};

struct SkinKind
{
    using Item = Skin;
};

struct BlendSkinKind
{
    using Item = BlendSkin;
};

struct MeshKind
{
    using Item = RigidModel;
};

struct LodKind
{
    using Item = Lod;
};

struct SkyKind
{
    using Item = Sky;
};

struct PendingIds
{
    u32 count;
    u32 ids[0x1FF];
};
CHECK_SIZE(PendingIds, 0x800);

template <typename Kind>
struct GraphicsTable
{
    using Item = typename Kind::Item;

    struct Entry
    {
        Item* item;
        u32 id;
    };

    enum Slots : u32
    {
        MadeSlot = 1,
        DestroySlot = 2,
        AddReferenceSlot = 3,
        AcquireSlot = 4,
        ReleaseSlot = 5,
        ReleaseItemSlot = 6,
        ExistsSlot = 7,
        GetSlot = 8,
    };

    Entry* entries;
    u16 count;
    u16 capacity;
    u16 growth;
    u16 unused0A;
    PendingIds* pending;
    DeletionQueue* queue;
    const GccVTableEntry* vtable;
    String name;

    Entry* Find(u32 id);
    s32 Insert(Item* const* item, u32 id);
    void InsertAt(s32 index, Item* const* item, u32 id);
    void ReleaseAll();

    s32 AddReference(const u32* id, Item* item);
    Item* Acquire(const u32* id, bool* created);
    void Release(const u32* id);
    void ReleaseItem(Item* item);
    bool Exists(const u32* id);
    Item* Get(const u32* id);

    void Destroy(u32 flags);
    void DestroyNamed(u32 flags);
    void DestroyBase(u32 flags);

    void Construct(const char* folder);
    void ReleasePending();

private:
    s32 Search(u32 id) const;
    static bool DropReference(Item* item);
    void Forget(Item* item, u32 id);
};

using TextureTable = GraphicsTable<TextureKind>;
using MaterialTable = GraphicsTable<MaterialKind>;
using ModelTable = GraphicsTable<ModelKind>;
using RigidModelTable = GraphicsTable<RigidModelKind>;
using SkinTable = GraphicsTable<SkinKind>;
using BlendSkinTable = GraphicsTable<BlendSkinKind>;
using MeshTable = GraphicsTable<MeshKind>;
using LodTable = GraphicsTable<LodKind>;
using SkyTable = GraphicsTable<SkyKind>;
CHECK_OFFSET(TextureTable, pending, 0xC);
CHECK_OFFSET(TextureTable, queue, 0x10);
CHECK_OFFSET(TextureTable, vtable, 0x14);
CHECK_SIZE(TextureTable, 0x24);

template <typename Kind>
struct GraphicsKindReader : ItemInterface
{
    GraphicsTable<Kind>* table;

    void Destroy(u32 flags);
    void Unload();
    u32 Count();
    SectionReader* GetReader(s32 index, ItemHeader* header, s32* size);
    void Clear();
};

template <typename Kind>
struct GraphicsResourceReader : SectionReader
{
    typename Kind::Item* item;
    GraphicsTable<Kind>* table;

    void Destroy(u32 flags);
    void Read(u8* data, u32 size, ReaderStack* readers);
};

struct GraphicsItem : ItemInterface
{
    enum Subsections : u32
    {
        TextureSubsection,
        MaterialSubsection,
        ModelSubsection,
        RigidModelSubsection,
        SkinSubsection,
        BlendSkinSubsection,
        MeshSubsection,
        LodSubsection,
        SkySubsection,
        SubsectionCount,
    };

    GraphicsKindReader<MaterialKind> materials;
    GraphicsKindReader<TextureKind> textures;
    GraphicsKindReader<ModelKind> models;
    GraphicsKindReader<RigidModelKind> rigidModels;
    GraphicsKindReader<SkinKind> skins;
    GraphicsKindReader<BlendSkinKind> blendSkins;
    GraphicsKindReader<SkyKind> skies;
    GraphicsKindReader<MeshKind> meshes;
    GraphicsKindReader<LodKind> lods;
    PendingIds* pending[SubsectionCount];
};
CHECK_OFFSET(GraphicsItem, lods, 0x44);
CHECK_SIZE(GraphicsItem, 0x70);

struct GraphicsSubsectionReader : SectionReader
{
    u32 kind;
    u32 start;
    GraphicsItem* item;
};
CHECK_SIZE(GraphicsSubsectionReader, 0x10);

extern "C"
{
    extern TextureTable g_TextureTable RETAIL(G_TexturesTable_);
    extern MaterialTable g_MaterialTable RETAIL(G_MaterialsTables_);
    extern ModelTable g_ModelTable RETAIL(G_ModelsTable_);
    extern RigidModelTable g_RigidModelTable RETAIL(G_RigidModelsTable_);
    extern SkinTable g_SkinTable RETAIL(G_SkinsTable_);
    extern BlendSkinTable g_BlendSkinTable RETAIL(G_BlendSkinsTable_);
    extern MeshTable g_MeshTable RETAIL(G_MeshTable);
    extern LodTable g_LodTable RETAIL(G_LODsTable_);
    extern SkyTable g_SkyTable RETAIL(G_SkydomeTable_);

    void InitGraphicsResourceTables(s32 initialise, s32 priority) RETAIL(InitGraphicsResourceTables);
    void GraphicsTablesStaticInit() RETAIL(FUN_001c75a0);

    GraphicsItem* InitGraphicsItem(GraphicsItem* item) RETAIL(InitGraphicsItem);
    void UnloadGraphics(GraphicsItem* item, u32 flags) RETAIL(UnloadGraphics);
    u32 GraphicsItemCount(GraphicsItem* item) RETAIL(GetSubSectionsAmount);
    u32 GraphicsItemSectionType(GraphicsItem* item) RETAIL(FUN_001a2330);
    bool GraphicsItemCanRead(GraphicsItem* item, u32 type) RETAIL(FUN_001a2338);
    SectionReader* GetGraphicsSectionReader(GraphicsItem* item, s32 index, ItemHeader* header, s32* size)
        RETAIL(GetGraphicsSectionReader);
    void ReleaseGraphicsResources(GraphicsItem* item) RETAIL(FUN_001a2348);
    void GraphicsItemSetCount(GraphicsItem* item, u32 count) RETAIL(FUN_001a2308);
    void StartGraphicsReading(GraphicsItem* item) RETAIL(FUN_0019efb0);
    void FinishGraphicsReading(GraphicsItem* item) RETAIL(FUN_0019f0c8);
    void ForgetGraphicsReading(GraphicsItem* item) RETAIL(FUN_0019f4e8);
    void DestroyGraphicsSubsectionReader(GraphicsSubsectionReader* reader, u32 flags) RETAIL(FUN_001a0978);
    void LoadGraphicsSection(GraphicsSubsectionReader* reader, u8* data, u32 size, ReaderStack* readers) RETAIL(LoadGraphicsSection);
    void LoadGraphicsSubSection(GraphicsItem* item, u32 kind, u32 start) RETAIL(LoadGraphicsSubSection);

    void ReleaseTexture(GameTexture* texture) RETAIL(FUN_001c11d0);
    void ReleaseMaterial(MaterialResource* material) RETAIL(FUN_001bc810);
    void ReleaseModel(RigidModelData* model) RETAIL(FUN_001bd1b0);
    void ReleaseRigidModel(RigidModel* model) RETAIL(FUN_001c14d8);
    void ReleaseSkin(Skin* skin) RETAIL(FUN_001c1cb0);
    void ReleaseBlendSkin(BlendSkin* blendSkin) RETAIL(FUN_001c1770);
    void ReleaseMesh(RigidModel* mesh) RETAIL(FUN_001c1ed0);
    void ReleaseLod(Lod* lod) RETAIL(FUN_001bf8b0);
    void ReleaseSky(Sky* sky) RETAIL(FUN_001c0680);
}

GameTexture* TextureFromStream(u32 id, Stream* stream);
MaterialResource* MaterialFromStream(u32 id, Stream* stream);

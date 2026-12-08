#pragma once

#include "abi.h"
#include "common.h"
#include "gcc2.h"

class Stream;

class PropertyHolder;

struct TaggedValue
{
    enum Type : u32
    {
        TypeInt,
        TypeAngle,
        TypeFloat,
    };

    static constexpr s32 TagMask = 0x7;

    union
    {
        s32 raw;
        struct
        {
            u32 isProperty : 1;
            u32 type : 2;
            s32 number : 29;
        };
        struct
        {
            u32 : 3;
            u32 propertyIndex : 29;
        };
    };

    static TaggedValue* FromFloat(TaggedValue* value, u32 unit, f32 number);
    void Read(Stream* stream) RETAIL(FUN_0018c190);
    void Destroy(u32 destroyFlags) RETAIL(DestroyObj_);
    s32 IntWith(PropertyHolder* holder) const RETAIL(GetTaggedInt);
    f32 FloatWith(PropertyHolder* holder) const RETAIL(GetTaggedFloat);
    static TaggedValue* AngleWith(TaggedValue* angle, const TaggedValue* value, PropertyHolder* holder) RETAIL(FUN_00209ab0);
    static TaggedValue* MakeFloat(TaggedValue* value, f32 number) RETAIL_N32(FUN_002098d8);
    static TaggedValue* MakeInt(TaggedValue* value, s32 number) RETAIL(FUN_00209900);
    void SetAngle(const s32* angle) RETAIL(SetTaggedAngle);
    void SetFloat(f32 number) RETAIL_N32(SetTaggedFloatBits);
    void SetInt(s32 number) RETAIL(SetTaggedInt);
    void SetProperty(u32 unused, u32 index) RETAIL(SetTaggedProperty);

    f32 ValueBits() const
    {
        return __builtin_bit_cast(f32, raw & ~TagMask);
    }

    void SetValueBits(s32 bits)
    {
        u32 kept = type;
        raw = bits;
        isProperty = 0;
        type = kept;
    }
};
CHECK_SIZE(TaggedValue, 4);

union InstanceState
{
    u32 value;
    struct
    {
        u32 deactivated : 1;
        u32 collisionActive : 1;
        u32 visible : 1;
        u32 shadowActive : 1;
        u32 carriesRiders : 1;
        u32 tracksMovement : 1;
        u32 persistentFlag : 1;
        u32 flagInChunkStore : 1;
        u32 receivesTriggerSignals : 1;
        u32 canDamageCharacter : 1;
        u32 solidToBodySlam : 1;
        u32 solidToSlide : 1;
        u32 solidToSpin : 1;
        u32 solidToTwinSlam : 1;
        u32 solidToThrownCortex : 1;
        u32 targettable : 1;
        u32 canAlwaysDamageCharacter : 1;
        u32 bulletsBounceBack : 1;
        u32 snapsToGround : 1;
        u32 unused19 : 13;
    };
};
CHECK_SIZE(InstanceState, 4);

enum PropertyKind : u32
{
    TaggedProperties = 0,
    FloatProperties = 1,
    IntProperties = 2,
};

struct PropertyList
{
    enum Slot : u32
    {
        DestroySlot = 1,
    };

    u8 counts[4];
    InstanceState state;
    TaggedValue* tagged;
    u32 taggedCount;
    f32* floats;
    u32 floatCount;
    s32* ints;
    u32 intCount;
    const GccVTableEntry* vtable;

    static PropertyList* Construct(PropertyList* list, Stream* stream) RETAIL(InitInstanceProperties);
    static PropertyList* Construct(PropertyList* list, u32 taggedCount, u32 floatCount, u32 intCount, u32 unused)
        RETAIL(FUN_00262e60);
    void Destroy(u32 destroyFlags) RETAIL(FreeInstancePropsList_);
    void Read(Stream* stream) RETAIL(ReadInstancePropertiesList);
    static TaggedValue* TaggedAt(TaggedValue* value, const PropertyList* list, u32 index) RETAIL(GetFlagPropAtIndex_002630B0);
    f32 FloatAt(u32 index) RETAIL(GetFloatPropAtIndex_002630D0);
    s32 IntAt(u32 index) RETAIL(GetIntegerPropAtIndex);
    void SetTagged(u32 index, const TaggedValue* value) RETAIL(FUN_00263058);
    void SetFloat(u32 index, f32 value) RETAIL_N32(FUN_00263080);
    void SetInt(u32 index, s32 value) RETAIL(FUN_00263098);
};
CHECK_SIZE(PropertyList, 0x24);

class PropertyHolder;

struct PropertyExtras
{
    u8 counts[4];
    u32 values[7];

    static PropertyExtras* Construct(PropertyExtras* extras, PropertyList* list, PropertyHolder* holder) RETAIL(FUN_002618b0);
    void Destroy(u32 destroyFlags) RETAIL(FUN_002636c8);
    void SetTagged(u32 index, const TaggedValue* value) RETAIL(AddExtraFlag);
    void SetFloat(u32 index, f32 value) RETAIL_N32(AddExtraFloat);
    void SetInt(u32 index, s32 value) RETAIL(AddExtraInt);
    static TaggedValue* TaggedAt(TaggedValue* value, PropertyExtras* extras, u32 index) RETAIL(FUN_00263788);
    f32 FloatAt(u32 index) RETAIL(GetExtraFloatProp);
    s32 IntAt(u32 index) RETAIL(FUN_00263808);
};
CHECK_SIZE(PropertyExtras, 0x20);

class PropertyHolder
{
public:
    enum Slots : u32
    {
        TaggedReadSlot = 1,
        FloatReadSlot = 2,
        IntReadSlot = 3,
        TaggedWriteSlot = 4,
        FloatWriteSlot = 5,
        IntWriteSlot = 6,
        DestroySlot = 7,
        TypeSlot = 8,
        TaggedCountSlot = 9,
        FloatCountSlot = 10,
        IntCountSlot = 11,
        ClassSlot = 12,
    };

    InstanceState state;
    PropertyExtras* extras;
    const GccVTableEntry* vtable;

    static PropertyHolder* Construct(PropertyHolder* holder) RETAIL(FUN_00261ea8);
    void Destroy(u32 destroyFlags) RETAIL(FUN_00261ec8);
    static TaggedValue* GetTagged(TaggedValue* value, PropertyHolder* holder, u32 index) RETAIL(GetFlagPropAtIndex);
    f32 GetFloat(u32 index) RETAIL(GetFloatPropAtIndex);
    s32 GetInt(u32 index) RETAIL(GetInstanceIntProp);
    void SetTagged(u32 index, const TaggedValue* value) RETAIL(StoreInstanceFlagInHolder);
    void SetFloat(u32 index, f32 value) RETAIL_N32(StoreInstanceFloatInHolder);
    void SetInt(u32 index, s32 value) RETAIL(StoreInstanceIntInHolder);
    void CopyFrom(PropertyList* list) RETAIL(CopyInstanceProperties);

    u32 TaggedCount()
    {
        return CallVirtual<u32>(this, vtable, TaggedCountSlot);
    }

    u32 FloatCount()
    {
        return CallVirtual<u32>(this, vtable, FloatCountSlot);
    }

    u32 IntCount()
    {
        return CallVirtual<u32>(this, vtable, IntCountSlot);
    }
};
CHECK_SIZE(PropertyHolder, 0xC);

template <u32 Tagged, u32 Floats, u32 Ints>
class TypedPropertyHolder : public PropertyHolder
{
public:
    static constexpr u32 KeptTagged = Tagged;
    static constexpr u32 KeptFloats = Floats;
    static constexpr u32 KeptInts = Ints;

    TaggedValue tagged[Tagged];
    f32 floats[Floats];
    s32 ints[Ints];
};

class CharacterPropertyHolder : public TypedPropertyHolder<1, 6, 3>
{
public:
    static constexpr u32 KeptTagged = 9;
    static constexpr u32 KeptFloats = 0x38;
    static constexpr u32 KeptInts = 3;

    TaggedValue characterTagged[KeptTagged];
    f32 characterFloats[KeptFloats];
    s32 characterInts[KeptInts];
};
CHECK_OFFSET(CharacterPropertyHolder, characterTagged, 0x34);
CHECK_OFFSET(CharacterPropertyHolder, characterInts, 0x138);
CHECK_SIZE(CharacterPropertyHolder, 0x144);

using PickupPropertyHolder = TypedPropertyHolder<0, 1, 2>;
using CratePropertyHolder = TypedPropertyHolder<0, 3, 2>;
using CreaturePropertyHolder = TypedPropertyHolder<1, 6, 3>;
using GenericObjectPropertyHolder = TypedPropertyHolder<0, 1, 2>;
using GrabbablePropertyHolder = TypedPropertyHolder<1, 4, 2>;
using PayGatePropertyHolder = TypedPropertyHolder<0, 1, 3>;
using GraplePropertyHolder = TypedPropertyHolder<0, 0x12, 2>;
using ProjectilePropertyHolder = TypedPropertyHolder<0, 1, 2>;
CHECK_SIZE(GraplePropertyHolder, 0x5C);

extern "C"
{
    extern const GccVTableEntry g_PropertyListVTable[] RETAIL(D_00303610);
    extern const GccVTableEntry g_PropertyHolderVTable[] RETAIL(InstancePropsHolderBase_Methods);

    CharacterPropertyHolder* ConstructCharacterPropertyHolder(CharacterPropertyHolder* holder, PropertyList* list)
        RETAIL(InitHolderType0);
    PickupPropertyHolder* ConstructPickupPropertyHolder(PickupPropertyHolder* holder, PropertyList* list) RETAIL(InitHolderType1);
    CratePropertyHolder* ConstructCratePropertyHolder(CratePropertyHolder* holder, PropertyList* list) RETAIL(InitHolderType2);
    CreaturePropertyHolder* ConstructCreaturePropertyHolder(CreaturePropertyHolder* holder, PropertyList* list)
        RETAIL(InitHolderType3);
    GenericObjectPropertyHolder* ConstructGenericObjectPropertyHolder(GenericObjectPropertyHolder* holder, PropertyList* list)
        RETAIL(InitHolderType4);
    GrabbablePropertyHolder* ConstructGrabbablePropertyHolder(GrabbablePropertyHolder* holder, PropertyList* list)
        RETAIL(InitHolderType5);
    PayGatePropertyHolder* ConstructPayGatePropertyHolder(PayGatePropertyHolder* holder, PropertyList* list)
        RETAIL(InitHolderType6);
    GraplePropertyHolder* ConstructGraplePropertyHolder(GraplePropertyHolder* holder, PropertyList* list) RETAIL(InitHolderType7);
    extern const GccVTableEntry g_ProjectileHolderVTable[] RETAIL(InstancePropsHolderType8_Methods);
}

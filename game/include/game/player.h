#pragma once

#include "common.h"
#include "gcc2.h"
#include "game/agents.h"
#include "game/math.h"
#include "game/reference.h"

class CharacterLink;
class CharacterPart;
class Vehicle;

struct PlayerCharacter : CharacterAgent
{
};

extern "C"
{
    extern Reference* g_PlayerInstance RETAIL(G_UnkInstanceContextRefCounter);
    extern PlayerCharacter* g_PlayerCharacter RETAIL(G_UnkPlayableCharObjInstCxt);
    extern PlayerCharacter* g_PlayerCharacter2 RETAIL(G_UnkPlayableCharObjInstCxt2);
    extern CharacterPart* g_PlayerPart RETAIL(G_UnkCreationHelper);
    extern CharacterPart* g_PlayerPart2 RETAIL(G_UnkCreationHelper2);

    void SetPlayerVehicle(PlayerCharacter* character, u32 kind, PlayerCharacter* other, u32 armed) RETAIL(SetPlayerVehicle);
    void LinkCharacters(PlayerCharacter* character, PlayerCharacter* other) RETAIL(FUN_00132ca8);
    void UnlinkCharacters(PlayerCharacter* character) RETAIL(FUN_00132dc0);
    PlayerCharacter* LinkedCharacter(CharacterLink* link) RETAIL(FUN_0015fdc0);
    void DrawCharacterOverlay(PlayerCharacter* character) RETAIL(FUN_0013fe28);
    f32 VehicleGauge(Vehicle* vehicle) RETAIL(FUN_00161198);
}

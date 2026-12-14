#pragma once

class PlayerInfo;


enum class CHECK_INVENTORY_STATE
{
	ShowItemInfo = 1,
	MoveItem = 2,
	DeleteItem = 3,
	Back = 4
};

enum class CHECK_EQUIPMENT_STATE
{
	UnEquip = 1,
	Equip = 2,
	ShowEquipInfo = 3,
	BackMyRoom = 4
};

enum class MYROOM_ACTION
{
	CheckEquipment = 1,
	CheckInventory,
	CheckPlayerStat,
	BackTown
};


// Branch State
void EnterPlayerCurrentInventoryState(PlayerInfo& playerInfo);
void EnterPlayerCurrentEquipmentState(PlayerInfo& playerInfo);

// Action State
void EnterUnEquipState(PlayerInfo& playerInfo);
void EnterEquipState(PlayerInfo& playerInfo);
void EnterShowEquipState(PlayerInfo& playerInfo);
void EnterDeleteInventoryItemState(PlayerInfo& playerInfo, int realIndex);
void EnterMoveInventoryItemState(PlayerInfo& playerInfo, int realIndex, int itemIndex);

// Helper Function
int BuildEquipMap(const PlayerInfo& playerInfo, int equipmap[]);






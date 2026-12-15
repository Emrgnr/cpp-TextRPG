#pragma once

class PlayerInfo;
struct InventorySlot;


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

// Review
// 인덱스를 "현재"는 쓰지 않고 있어서 그냥 뻄.
// 나중에 필요할 떄 추가하는데 큰 비용이 없음.
void EnterDeleteInventoryItemState(PlayerInfo& playerInfo, const InventorySlot& slot);
void EnterMoveInventoryItemState(PlayerInfo& playerInfo, const InventorySlot& slot, int moveIndex);

// Helper Function
int BuildEquipMap(const PlayerInfo& playerInfo, int equipmap[]);






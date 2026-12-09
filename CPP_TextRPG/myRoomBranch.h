#pragma once
#include "InventoryInfo.h"

enum CHECK_EQUIPMENT_STATE
{
	CHECK_EQUIPMENT_TRY_UNEQUIPARMOR = 1,
	CHECK_EQUIPMENT_TRY_EQUIPARMOR = 2,
	CHECK_EQUIPMENT_SHOWARMORINFO = 3,
	CHECK_EQUIPMENT_EXIT = 4
};

enum CHECK_INVENTORY_STATE
{
	CHECK_INVENTORY_SHOWITEMINFO = 1,
	CHECK_INVENTORY_MOVEITEM = 2,
	CHECK_INVENTORY_DELETEITEM = 3,
	CHECK_INVENTORY_EXIT = 4
};



// WIP
// Equipment
void EnterPlayerCurrentInventoryState(PlayerInfoT& playerInfo);
void EnterPlayerCurrentEquipmentState(PlayerInfoT& playerInfo);
void ShowCurrentEquipmentList(PlayerInfoT& PlayerInfo);

void EnterUnEquipState(PlayerInfoT& playerInfo);
void EnterEquipState(PlayerInfoT& playerInfo);
void EnterShowEquipState(PlayerInfoT& playerInfo);
void EnterDeleteInventoryItemState(PlayerInfoT& playerInfo, int realIndex);

void EnterMoveInventoryItemState(PlayerInfoT& playerInfo, int realIndex, int itemIndex);

// MyRoom Branch

// Inventory - Stat


void TryChangeInventoryItemPosition(PlayerInfo* playerInfo, int oldIndex, int newIndex, int itemCount);

void ShowInventoryItemInfo(PlayerInfo* playerInfo, int itemIndex);
void DeleteInventoryItem(PlayerInfo* playerInfo, int inventoryIndex, int deleteItemCount);

void ChangeItemPosition(ItemInfo* oldItem, ItemInfo* newItem);



void EquipArmor(PlayerInfo* playerInfo, int itemIndex);
void UnEquipArmor(PlayerInfo* playerInfo, int equipmentIndex);
void TryChangeEquipment(PlayerInfo* playerInfo, ItemInfo* oldItem, ItemInfo* newItem);
void ChangeEquipment(PlayerInfo* playerInfo, ItemInfo* oldItem, ItemInfo* newItem);




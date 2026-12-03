#include "PlayerInfo.h"
#include <iostream>

InventoryAddItemState PlayerInfoT::ReturnStateAddItem(const ItemInfo& item)
{
	return FindSlotForAdd(item).state;
}
InventoryRemoveItemState PlayerInfoT::ReturnStateRemoveItem(const ItemInfo& item, int count)
{
	return FindSlotForRemove(item, count).state;
}

InventoryAddItemState PlayerInfoT::BuyItemToShop(const ItemInfo& item, int buyCount)
{
	int totalPrice = item.price * buyCount;
	
	InventoryAddItemState result = ReturnStateAddItem(item);

	if (result != InventoryAddItemState::Full)
	{
		if (TryAddItem(item, buyCount) == true)
			ModifyMoney(-totalPrice);
		else
			return InventoryAddItemState::Error;
	}
	return result;
}

InventoryRemoveItemState PlayerInfoT::SellItemToShop(const ItemInfo& item, int sellCount)
{
	int totalPrice = item.price * sellCount;

	InventoryRemoveItemState result = ReturnStateRemoveItem(item, sellCount);

	if (result != (InventoryRemoveItemState::NotFound || InventoryRemoveItemState::NotEnough))
	{
		if (TryRemoveItem(item, sellCount) == true)
			ModifyMoney(totalPrice);
		else
			return InventoryRemoveItemState::Error;
	}

	return result;
}

// 특정 인벤토리 칸에 있는 아이템의 정보를 보여준다.
ItemInfo PlayerInfoT::GetInventoryItemInfo(int index) const
{
	return _inventory[index / 10][index % 10].item;
}
bool PlayerInfoT::IsInventorySlotEmpty(int index) const
{
	if (_inventory[index / 10][index % 10].item.id == -1)
		return true;
	return false;
}
PlayerInfoT::SlotResultForAdd PlayerInfoT::FindSlotForAdd(const ItemInfo& item) const
{
	// 스택 상한이 정해져있다면 추가
	if (item.stackable == true)
	{
		for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
		{
			if (_inventory[slotIndex / 10][slotIndex % 10].item.id == item.id)
				return { slotIndex, InventoryAddItemState::Stacked };
		}
	}

	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		if (_inventory[slotIndex / 10][slotIndex % 10].item.id == -1)
		{
			return { slotIndex, InventoryAddItemState::EmptySlot };
		}
	}

	return { -1, InventoryAddItemState::Full };
}
PlayerInfoT::SlotResultForRemove PlayerInfoT::FindSlotForRemove(const ItemInfo& item, int removeCount) const
{
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		if (_inventory[slotIndex / 10][slotIndex % 10].item.id == item.id)
		{
			if (_inventory[slotIndex / 10][slotIndex % 10].count < 1)
				return { slotIndex, InventoryRemoveItemState::RemovedAll };
			if (_inventory[slotIndex / 10][slotIndex % 10].count < removeCount)
				return { -1, InventoryRemoveItemState::NotEnough };

			return { slotIndex, InventoryRemoveItemState::Removed };
		}
	}
	return { -1, InventoryRemoveItemState::NotFound };
}

int GetPlayerMaxHP(const PlayerInfo* playerInfo)
{
	int baseHp = playerStatTable[playerInfo->type - 1].hp;
	float growthRate = (playerInfo->level - 1) * 0.3f;
	return baseHp + (int)(baseHp * growthRate);
};
int GetCurrentPlayerMaxExpOfPlayeLevel(const PlayerInfo* playerinfo)
{
	return playerinfo->level * 100;
};
void ShowPlayerStat(const PlayerInfo* playerInfo)
{
	std::cout << "현재 플레이어의 스탯을 표시합니다." << std::endl << std::endl;
	std::cout << "---------------------------------" << std::endl;

	std::cout << "[PLAYER]" << std::endl;
	std::cout << "Name  : " << playerInfo->name << std::endl << std::endl;

	std::cout << "Level : " << playerInfo->level << std::endl;
	std::cout << "Exp   : " << playerInfo->exp << std::endl;
	std::cout << "HP    : " << playerInfo->hp << std::endl;
	std::cout << "ATT   : " << playerInfo->att << std::endl;
	std::cout << "DEF   : " << playerInfo->def << std::endl;
}
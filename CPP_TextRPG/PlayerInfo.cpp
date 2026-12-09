#include "PlayerInfo.h"
#include <iostream>

InventoryAddItemState PlayerInfoT::ReturnStateAddItem(const ItemInfo& item, int count) const 
{
	return FindSlotForAdd(item, count).state;
}
InventoryRemoveItemState PlayerInfoT::ReturnStateRemoveItem(const ItemInfo& item, int count) const
{
	return FindSlotForRemove(item, count).state;
}

InventoryMoveItemState PlayerInfoT::ReturnStateMoveItem(int fromIndex, int toIndex, int count) const
{
	const int slotMax = INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT;

	if (fromIndex == toIndex)
		return InventoryMoveItemState::SameSlot;

	if ((fromIndex < 0 || fromIndex >= slotMax) || (toIndex < 0 || toIndex >= slotMax)) 
		return InventoryMoveItemState::OutOfRange;

	const InventorySlot& from = GetInventorySlot(fromIndex);
	const InventorySlot& to = GetInventorySlot(toIndex);

	if (count < 1 || count > from.count)
		return InventoryMoveItemState::NotEnough;

	if (IsInventorySlotEmpty(toIndex) == true)
		return InventoryMoveItemState::EmptySlot;

	else if (from.item.id == to.item.id)
		return InventoryMoveItemState::Stacked;

	// 다른 아이템 위로 옮기기
	else
	{
		if (count != from.count)
			return InventoryMoveItemState::SwapPartial;

		return InventoryMoveItemState::Swapped;
	}

	return InventoryMoveItemState::Error;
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
bool PlayerInfoT::IsEquipment(int index) const
{
	// 빈 슬롯이고 겹칠 수 없는 경우(장비는 겹칠 수 없다)
	if (IsInventorySlotEmpty(index) == true && _inventory[index / 10][index % 10].item.stackable == false)
		return true;
	return false;
}
ItemInfo PlayerInfoT::GetEquipmentItemInfo(int index) const
{
	return _equipmentList[index];
}
bool PlayerInfoT::IsEquipmentSlotEmpty(int index) const
{
	if (_equipmentList[index].id == -1)
		return true;
	return false;
}
bool PlayerInfoT::IsAllEquipmentSlotEmpty() const
{
	for (int slotIndex = 0; slotIndex < EQUIPMENT_LIST_COUNT; slotIndex++)
	{
		if (IsEquipmentSlotEmpty(slotIndex) == false)
			return false;
	}
	return true;
}
int PlayerInfoT::BuildInventoryItemMap(int itemMap[]) const
{
	int count = 0;
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		// 빈 슬롯이 아닌 경우에만 채우기
		if (IsInventorySlotEmpty(slotIndex) == false)
		{
			itemMap[count++] = slotIndex;
		}
	}
	return count;

}
PlayerInfoT::SlotResultForAdd PlayerInfoT::FindSlotForAdd(const ItemInfo& item, int addCount) const
{
	// 스택 상한이 정해져있다면 조건 새로 추가(이미 스택이 꽉 차서 더 추가할 수 없는 경우가 존재할 수 있음.)
	// addCount는 이런 경우 사용하는 용도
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

	// 현재는 인벤토리가 꽉 찬 경우만 예외로 해당
	return { -1, InventoryAddItemState::Full };
}

// TODO
PlayerInfoT::SlotResultForRemove PlayerInfoT::FindSlotForRemove(const ItemInfo& item, int removeCount) const
{
	SlotResultForRemove result;
	result.state = InventoryRemoveItemState::Error;

	int remain = removeCount;
	bool found = false;
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		const InventorySlot& slot = GetInventorySlot(slotIndex);

		if (slot.count < 1 || slot.item.id != item.id)
			continue;

		// 지우려는 카운트와 현재 슬롯에 존재하는 카운트간의 값을 비교
		found = true;
		int take = remain;
		if (slot.count < take)
		{
			take = slot.count;
		}
		// 동일한 id를 가진 각 슬롯에서 뺴야하는 값
		result.entries[result.entryCount++] = { slotIndex, take };
		remain -= take;

		// 남은 값이 0이 되면 break;
		if (remain == 0)
			break;
	}

	if (found == false)
		result.state = InventoryRemoveItemState::NotFound;
	else if (remain > 0)
		result.state = InventoryRemoveItemState::NotEnough;
	else
		result.state = InventoryRemoveItemState::Removed;


	return result;
}


// 이전 버전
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
#include "PlayerInfo.h"
#include <iostream>


InventoryAddItemState PlayerInfo::TryAddItem(const ItemInfo& item, int count)
{
	// FindSlot
	SlotResultForAdd result = FindSlotResultForAdd(item, count);
	int slotIndex = result.slotIndex;
	
	if (result.state != InventoryAddItemState::Full &&
		result.state != InventoryAddItemState::Error)
	{
		_inventory[slotIndex / 10][slotIndex % 10].item = item;
		// count값의 초기값이 반드시 0이라는 보장이 있어야한다.
		_inventory[slotIndex / 10][slotIndex % 10].count += count;
	}
	return result.state;
}
InventoryMoveItemState PlayerInfo::TryMoveItem(int fromIndex, int toIndex, int count)
{
	const int slotMax = INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT;

	if (fromIndex == toIndex)
		return InventoryMoveItemState::SameSlot;

	if ((fromIndex < 0 || fromIndex >= slotMax) ||
		(toIndex < 0 || toIndex >= slotMax))
		return InventoryMoveItemState::OutOfRange;

	InventorySlot& from = _inventory[fromIndex / 10][fromIndex % 10];
	InventorySlot& to = _inventory[toIndex / 10][toIndex % 10];

	if (count < 1 || count > from.count)
		return InventoryMoveItemState::NotEnough;

	// 빈슬롯인 경우
	if (IsInventorySlotEmpty(toIndex) == true)
	{
		to.item = from.item;
		to.count = count;

		from.count -= count;
		if (from.count == 0)
			from.item = ItemInfo();

		return InventoryMoveItemState::EmptySlot;
	}
	// 동일한 아이템이면서 stackable한 경우
	else if ((from.item.id == to.item.id) && to.item.stackable == true)
	{
		to.count += count;

		from.count -= count;
		if (from.count == 0)
			from.item = ItemInfo();

		return InventoryMoveItemState::Stacked;
	}
	// 서로 다른 아이템이거나 장비인 경우
	else
	{
		// 아이템이 존재하는 경우 일부만 옮길 수 없다.
		if (count != from.count)
			return InventoryMoveItemState::SwapPartial;

		SwapInventoryItemSlot(fromIndex, toIndex);
		return InventoryMoveItemState::Swapped;
	}

	return InventoryMoveItemState::Error;
}
InventoryRemoveItemState PlayerInfo::TryRemoveItem(const ItemInfo& item, int count)
{
	SlotResultForRemove result = FindSlotResultForRemove(item, count);

	// Not Found, Not Enough
	if (result.state != InventoryRemoveItemState::Removed)
		return result.state;

	for (int i = 0; i < result.entryCount; i++)
	{
		InventorySlot& slot = _inventory[result.entries[i].slotIndex / 10][result.entries[i].slotIndex % 10];
		slot.count -= result.entries[i].count;

		if (slot.count == 0)
			slot.item = ItemInfo();
	}

	return result.state;
}
UnEquipItemState PlayerInfo::TryUnEquip(int equipmentIndex)
{
	if (IsEquipmentSlotEmpty(equipmentIndex))
		return UnEquipItemState::NotFound;

	InventoryAddItemState state = TryAddItem(_equipmentList[equipmentIndex]);
	

	// 인벤토리에 해제한 장비를 놓을 자리가 있다면
	if (state == InventoryAddItemState::Full)
		return UnEquipItemState::InventoryFull;
	if (state == InventoryAddItemState::Error)
		return UnEquipItemState::Error;

	// 스탯 차감
	RemoveEquipBonus(_equipmentList[equipmentIndex]);

	// equipmentList 슬롯내 아이템 재생성
	CleanEquipmentSlot(equipmentIndex);
	
	return UnEquipItemState::EmptySlot;
}
EquipItemState PlayerInfo::TryEquip(int inventoryIndex)
{
	// 인벤토리에서 선택한 장비를 찾을 수 없는 경우
	if (IsInventorySlotEmpty(inventoryIndex) == true)
		return EquipItemState::NotFound;

	// 장착시킬 장비의 타입이 들어갈 장비칸의 인덱스
	int equipmentIndex = static_cast<int>(_inventory[inventoryIndex / 10][inventoryIndex % 10].item.equipSlot);

	// 장비칸에 빈 슬롯인지 검증 후 빈슬롯이라면 그냥 장착, 인벤토리 아이템 삭제
	// 빈 슬롯이 아니라면(이미 장비가 있다면) 장비 교체
	if (IsEquipmentSlotEmpty(equipmentIndex) == true)
	{
		// 장착
		_equipmentList[equipmentIndex] = GetInventoryItemInfo(inventoryIndex);

		// 스탯 증가
		AddEquipBonus(_equipmentList[equipmentIndex]);

		// 인벤토리 아이템 정리
		CleanInventoryItem(inventoryIndex);

		return EquipItemState::EmptySlot;
	}
	else
	{
		// 스탯 수정
		RemoveEquipBonus(_equipmentList[equipmentIndex]);
		AddEquipBonus(_inventory[inventoryIndex / 10][inventoryIndex % 10].item);

		// 아이템 자체 위치 변경
		ChangeItemPosition(_equipmentList[equipmentIndex], _inventory[inventoryIndex / 10][inventoryIndex % 10].item);
		return EquipItemState::Swapped;
	}

	return EquipItemState::Error;
}


InventoryAddItemState PlayerInfo::BuyItemToShop(const ItemInfo& item, int buyCount)
{
	int totalPrice = item.price * buyCount;
	InventoryAddItemState state = TryAddItem(item, buyCount);

	if (state != InventoryAddItemState::Full &&
		state != InventoryAddItemState::Error)
	{
		ModifyMoney(totalPrice * (-1));
	}
	return state;
}
InventoryRemoveItemState PlayerInfo::SellItemToShop(const ItemInfo& item, int sellCount)
{
	int totalPrice = item.price * sellCount;

	InventoryRemoveItemState state = TryRemoveItem(item, sellCount);

	if (state != InventoryRemoveItemState::NotFound  &&
		state != InventoryRemoveItemState::NotEnough &&
		state != InventoryRemoveItemState::Error)
	{
		ModifyMoney(totalPrice * (+1));
	}
	return state;
}

int PlayerInfo::GetInventoryItemCount(ITEM_NUMBER itemId) const
{
	int itemCount = 0;
	for (int i = 0; i < INVENTORY_ROW_COUNT; i++)
	{
		for (int j = 0; j < INVENTORY_COL_COUNT; j++)
		{
			if (_inventory[i][j].item.id == itemId)
				itemCount += _inventory[i][j].count;
		}
	}
	return itemCount;
}
bool PlayerInfo::IsAllEquipmentSlotEmpty() const
{
	for (int slotIndex = 0; slotIndex < EQUIPMENT_LIST_COUNT; slotIndex++)
	{
		if (IsEquipmentSlotEmpty(slotIndex) == false)
			return false;
	}
	return true;
}
int PlayerInfo::BuildInventoryItemMap(int itemMap[]) const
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

PlayerInfo::SlotResultForAdd PlayerInfo::FindSlotResultForAdd(const ItemInfo& item, int addCount) const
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
		if (_inventory[slotIndex / 10][slotIndex % 10].item.id == static_cast<ITEM_NUMBER>(-1))
		{
			return { slotIndex, InventoryAddItemState::EmptySlot };
		}
	}

	// 현재는 인벤토리가 꽉 찬 경우만 예외로 해당
	return { -1, InventoryAddItemState::Full };
}
PlayerInfo::SlotResultForRemove PlayerInfo::FindSlotResultForRemove(const ItemInfo& item, int removeCount) const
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
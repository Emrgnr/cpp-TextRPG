#include "InventoryInfo.h"

InventoryAddItemState InventoryInfo::TryAddItem(const ItemInfo& item, int count)
{
	// FindSlot
	SlotResultForAdd result = FindSlotResultForAdd(item, count);
	int slotIndex = result.slotIndex;

	if (result.state != InventoryAddItemState::Full &&
		result.state != InventoryAddItemState::Error)
	{
		At(slotIndex).item = item;
		// count값의 초기값이 반드시 0이라는 보장이 있어야한다.
		At(slotIndex).count += count;
	}
	return result.state;
}


InventoryInfo::SlotResultForAdd InventoryInfo::FindSlotResultForAdd(const ItemInfo& item, int addCount) const
{
	// 스택 상한이 정해져있다면 조건 새로 추가(이미 스택이 꽉 차서 더 추가할 수 없는 경우가 존재할 수 있음.)
	// addCount는 이런 경우 사용하는 용도
	if (item.stackable == true)
	{
		for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
		{
			if (At(slotIndex).item.id == item.id)
				return { slotIndex, InventoryAddItemState::Stacked };
		}
	}
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		if (At(slotIndex).item.id == static_cast<ITEM_NUMBER>(-1))
		{
			return { slotIndex, InventoryAddItemState::EmptySlot };
		}
	}

	// 현재는 인벤토리가 꽉 찬 경우만 예외로 해당
	return { -1, InventoryAddItemState::Full };
}
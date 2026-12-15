#include "InventoryInfo.h"

InventoryAddItemState InventoryInfo::TryAddItem(const ItemInfo& item, int count)
{
	if (count <= 0)
		return InventoryAddItemState::Error;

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

InventoryRemoveItemState InventoryInfo::TryRemoveItem(const ItemInfo& item, int count)
{
	if (count <= 0)
		return InventoryRemoveItemState::Error;

	SlotResultForRemove result = FindSlotResultForRemove(item, count);

	// Not Found, Not Enough
	if (result.state != InventoryRemoveItemState::Removed)
		return result.state;

	for (int i = 0; i < result.entryCount; i++)
	{
		InventorySlot& slot = At(result.entries[i].slotIndex);
		slot.count -= result.entries[i].count;

		if (slot.count == 0)
			slot.item = ItemInfo();
	}

	return result.state;
}
InventoryMoveItemState InventoryInfo::TryMoveItem(int fromIndex, int toIndex, int count)
{
	const int slotMax = INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT;

	if (fromIndex == toIndex)
		return InventoryMoveItemState::SameSlot;

	if (IsValidIndex(fromIndex) == false &&
		IsValidIndex(toIndex) == false)
		return InventoryMoveItemState::OutOfRange;

	InventorySlot& from = At(fromIndex);
	InventorySlot& to = At(toIndex);

	if (count < 1 || count > from.count)
		return InventoryMoveItemState::NotEnough;

	// 빈슬롯인 경우
	if (to.IsEmpty() == true)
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

const int InventoryInfo::GetItemCount(ITEM_NUMBER itemId) const
{
	int itemCount = 0;
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		if (At(slotIndex).item.id == itemId)
			itemCount += At(slotIndex).count;
	}
	return itemCount;
}
int InventoryInfo::BuildItemMap(int itemMap[]) const
{
	int count = 0;
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		// 빈 슬롯이 아닌 경우에만 채우기
		if (At(slotIndex).IsEmpty() == false)
		{
			itemMap[count++] = slotIndex;
		}
	}
	return count;
}

const InventorySlot* InventoryInfo::GetOccupiedSlot(int index) const
{
	if (IsValidIndex(index) == false|| At(index).IsEmpty() == true)
		return nullptr;

	return &At(index);
}

const InventorySlot* InventoryInfo::GetSlot(int index) const
{
	if (IsValidIndex(index) == false)
		return nullptr;

	return &At(index);
}

bool InventoryInfo::IsValidIndex(int index) const
{
	if (index >= INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT || index < 0)
		return false;

	return true;
}

bool InventoryInfo::SwapInventoryItemSlot(int fromIndex, int toIndex)
{
	if (fromIndex == toIndex)
		return false;

	InventorySlot& from = At(fromIndex);
	InventorySlot& to = At(toIndex);

	InventorySlot temp = from;
	from = to;
	to = temp;
	return true;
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
		if (At(slotIndex).item.id == ITEM_NUMBER::NONE)
		{
			return { slotIndex, InventoryAddItemState::EmptySlot };
		}
	}

	// 현재는 인벤토리가 꽉 찬 경우만 예외로 해당
	return { -1, InventoryAddItemState::Full };
}

InventoryInfo::SlotResultForRemove InventoryInfo::FindSlotResultForRemove(const ItemInfo& item, int removeCount) const
{
	SlotResultForRemove result;
	result.state = InventoryRemoveItemState::Error;

	int remain = removeCount;
	bool found = false;
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		const InventorySlot& slot = At(slotIndex);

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
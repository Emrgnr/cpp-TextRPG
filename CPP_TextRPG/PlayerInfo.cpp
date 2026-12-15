#include "PlayerInfo.h"
#include <iostream>


UnEquipItemState PlayerInfo::TryUnEquip(int equipmentIndex)
{
	if (IsEquipmentSlotEmpty(equipmentIndex))
		return UnEquipItemState::NotFound;

	InventoryAddItemState state = _inventory.TryAddItem(_equipmentList[equipmentIndex]);
	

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
	if (_inventory.IsInventorySlotEmpty(inventoryIndex) == true)
		return EquipItemState::NotFound;

	// 장착시킬 장비의 타입이 들어갈 장비칸의 인덱스
	int equipmentIndex = static_cast<int>(SlotAt(inventoryIndex).item.equipSlot);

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
		AddEquipBonus(SlotAt(inventoryIndex).item);

		// 아이템 자체 위치 변경
		ChangeItemPosition(_equipmentList[equipmentIndex], SlotAt(inventoryIndex).item);
		return EquipItemState::Swapped;
	}

	return EquipItemState::Error;
}


InventoryAddItemState PlayerInfo::BuyItemToShop(const ItemInfo& item, int buyCount)
{
	int totalPrice = item.price * buyCount;
	InventoryAddItemState state = _inventory.TryAddItem(item, buyCount);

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

	InventoryRemoveItemState state = _inventory.TryRemoveItem(item, sellCount);

	if (state != InventoryRemoveItemState::NotFound  &&
		state != InventoryRemoveItemState::NotEnough &&
		state != InventoryRemoveItemState::Error)
	{
		ModifyMoney(totalPrice * (+1));
	}
	return state;
}

// - Review
// 인벤토리 정보 접근은 1차원 배열로 통일
int PlayerInfo::GetInventoryItemCount(ITEM_NUMBER itemId) const
{
	int itemCount = 0;
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		if (SlotAt(slotIndex).item.id == itemId)
			itemCount += SlotAt(slotIndex).count;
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
		if (_inventory.IsInventorySlotEmpty(slotIndex) == false)
		{
			itemMap[count++] = slotIndex;
		}
	}
	return count;

}


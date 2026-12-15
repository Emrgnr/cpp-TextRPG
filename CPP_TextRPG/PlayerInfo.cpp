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
	const InventorySlot* slot = _inventory.GetOccupiedSlot(inventoryIndex);

	// 범위 초과, 빈 슬롯
	if (slot == nullptr)
		return EquipItemState::NotFound;
	if (IsEquipment(inventoryIndex) == false)
		return EquipItemState::Error;

	// - Review
	// 복사본을 넘긴다. 작업 이후에도 계속 써야하는값이니까 보존해야한다.
	// 현재는 id를 기반으로 찾기에 복사본을 넘겨도 문제가 없다. 이 가정이 꺠지면 수정할 부분.
	const ItemInfo item = slot->item;

	// 장착시킬 장비의 타입이 들어갈 장비칸의 인덱스
	int equipmentIndex = static_cast<int>(item.equipSlot);

	// 장비칸에 빈 슬롯인지 검증 후 빈슬롯이라면 그냥 장착, 인벤토리 아이템 삭제
	// 빈 슬롯이 아니라면(이미 장비가 있다면) 장비 교체
	if (IsEquipmentSlotEmpty(equipmentIndex) == true)
	{
		// 인벤토리 아이템 정리
		if (_inventory.TryRemoveItem(item) != InventoryRemoveItemState::Removed)
			return EquipItemState::Error;

		// 장착
		_equipmentList[equipmentIndex] = item;

		// 스탯 증가
		AddEquipBonus(_equipmentList[equipmentIndex]);

		return EquipItemState::EmptySlot;
	}
	else
	{
		// 아이템 위치 변경
		const ItemInfo oldItem = _equipmentList[equipmentIndex];

		// - Review
		// 같은 id의 아이템은 현재 서로 구분이 필요없음
		// 아이템마다 다른 값(내구도 등)이 생기면 해당 구조는 깨짐.
		if (_inventory.TryRemoveItem(item) != InventoryRemoveItemState::Removed)
			return EquipItemState::Error;

		InventoryAddItemState addState = _inventory.TryAddItem(oldItem);   // 한 번만 호출

		if (addState != InventoryAddItemState::EmptySlot &&
			addState != InventoryAddItemState::Stacked)
		{
			// - Review
			// 장비는 스택할 수 있는 경우에는 Error가 실제로 나올 수 있음.
			// 현재 구조상 올 수 없는 지점이지만 스택 케이스가 생기는 경우 도달할 수 있게됨
			// TryAddItem의 경우 방금 비웠으니 반드시 들어간다고 가정한다.
			_inventory.TryAddItem(item);
			return EquipItemState::Error;
		}

		_equipmentList[equipmentIndex] = item;
		RemoveEquipBonus(oldItem);
		AddEquipBonus(item);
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

bool PlayerInfo::IsAllEquipmentSlotEmpty() const
{
	for (int slotIndex = 0; slotIndex < EQUIPMENT_LIST_COUNT; slotIndex++)
	{
		if (IsEquipmentSlotEmpty(slotIndex) == false)
			return false;
	}
	return true;
}
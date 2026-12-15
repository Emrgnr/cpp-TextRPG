#pragma once
#include "CreatureInfo.h"
#include "InventoryInfo.h"


// 반환 할 "결과"의 역할을 한다.

enum class EquipItemState
{
	EmptySlot,
	Swapped,
	NotFound,
	Error
};
enum class UnEquipItemState
{
	EmptySlot,
	InventoryFull,
	NotFound,
	Error
};

constexpr int EQUIPMENT_LIST_COUNT = 6;

class PlayerInfo : public CreatureInfo
{
public:

	PlayerInfo() : CreatureInfo(), _isMade(false), _money(0), _exp(0), _equipmentList(), _inventory()
	{

	}

	PlayerInfo(const CreatureStat& stat) : CreatureInfo(stat), _isMade(true), _money(0), _exp(0), _equipmentList(), _inventory()
	{

	}

	// 클래스안에서 함수 구현을 쓴 경우, 해당 함수는 자동으로 inline 함수 취급
public:
	int GetMoney() const { return _money; }
	int GetExp() const { return _exp; }
	bool IsMade() const { return _isMade; }
	void GainExp(int amount) { _exp += amount; }
	void ModifyMoney(int price) { _money += price; }
	bool CanLevelUp() const { return _exp >= GetMaxExp(); }
	bool HasMoney(int price) const { return _money >= price; }


	void AddEquipBonus(const ItemInfo& item) { ApplyEquipBonus(item.hp, item.att, item.def, +1); }
	void RemoveEquipBonus(const ItemInfo& item) { ApplyEquipBonus(item.hp, item.att, item.def, -1); }
public:
	// - Review 
	// 추후 삭제해야하나 호출처가 너무 많음. 현재 참조로 여러곳에서 호출중인데, null인 경우를 고려해야함.
	// InventoryInfo쪽에 InventorySlot* GetSlot함수를 만들어두고, nullptr로 검증하여 호출부쪽에서는 인덱스가 아닌 참조로 받게 하는걸 생각중임
	const ItemInfo& GetInventoryItemInfo(int index) const { return SlotAt(index).item; }
	const InventorySlot& GetInventorySlot(int inventoryIndex) const { return SlotAt(inventoryIndex); }

	InventoryAddItemState BuyItemToShop(const ItemInfo& item, int buyCount);
	InventoryRemoveItemState SellItemToShop(const ItemInfo& item, int sellCount);

	bool IsEquipment(int index) const { return SlotAt(index).item.type == ITEM_TYPE::Equipment; }
	bool IsEquipmentSlotEmpty(int index) const { return _equipmentList[index].id == ITEM_NUMBER::NONE; }
	const ItemInfo& GetEquipmentItemInfo(int index) const { return _equipmentList[index]; }
	bool IsAllEquipmentSlotEmpty() const;

	UnEquipItemState TryUnEquip(int equipmentIndex);
	EquipItemState TryEquip(int inventoryIndex);

	
private:

	void CleanEquipmentSlot(int slotIndex)
	{
		_equipmentList[slotIndex] = ItemInfo();
	}
	// - Review
	// 아이템 교체 및 슬롯 비우기는 삭제
	// equip, unEquip쪽에서만 쓰고있고, public으로 바꿔서 inventoryInfo에 두기엔 좀 부담됨
	// 기존에 있는 TryAddItem과 TryRemoveItem을 이용하면 동일한 기능을 하게 만들 수 있음.

public:
	// Review
	// 인벤토리 접근용 함수. 일반 접근 + const 객체쪽에서 호출하는 용도
	InventoryInfo& Inventory() { return _inventory; }
	const InventoryInfo& Inventory() const { return _inventory; }

private:
	// - Review
	// 호출하는곳 내부가 const라면 읽기 전용으로 호출하도록
	// InventoryInfo쪽으로 옮긴 뒤 사라질 함수들
	InventorySlot& SlotAt(int index) { return _inventory.At(index); }
	const InventorySlot& SlotAt(int index) const { return _inventory.At(index); }

private:
	bool			_isMade;
	int				_money;
	int				_exp;
	ItemInfo		_equipmentList[EQUIPMENT_LIST_COUNT]; // 무기, 투구, 손, 갑옷, 다리, 신발(0~5)
	//InventorySlot	_inventory[INVENTORY_ROW_COUNT][INVENTORY_COL_COUNT];
	

	// - Review
	// InventoryInfo를 멤버로 가지게한 뒤 플레이어쪽에서 해당 멤버로 인벤토리에 접근하도록 만들 계획
	InventoryInfo	_inventory;

};

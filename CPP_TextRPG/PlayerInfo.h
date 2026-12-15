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
	InventoryAddItemState BuyItemToShop(const ItemInfo& item, int buyCount);
	InventoryRemoveItemState SellItemToShop(const ItemInfo& item, int sellCount);

	// Review
	// 조회 함수는 false같은 기본값으로 주고, 동작 함수는 상태를 돌려준다.
	// "인덱스를 슬롯으로 바꾸는 곳마다 한번"이 nullptr 검사의 기준
	bool IsEquipment(int index) const 
	{
		const InventorySlot* slot = _inventory.GetOccupiedSlot(index);
		return slot != nullptr && slot->item.type == ITEM_TYPE::Equipment;
	}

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
public:
	InventoryInfo& Inventory() { return _inventory; }
	const InventoryInfo& Inventory() const { return _inventory; }


private:
	bool			_isMade;
	int				_money;
	int				_exp;
	ItemInfo		_equipmentList[EQUIPMENT_LIST_COUNT]; // 무기, 투구, 손, 갑옷, 다리, 신발(0~5)
	InventoryInfo	_inventory;

};

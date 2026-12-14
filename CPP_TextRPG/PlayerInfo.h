#pragma once
#include "CreatureInfo.h"
#include "InventoryInfo.h"


// 반환 할 "결과"의 역할을 한다.
enum class InventoryAddItemState
{
	Stacked,
	EmptySlot,
	Full,
	Error
};
enum class InventoryRemoveItemState
{
	Removed,
	NotFound,
	NotEnough,
	Error
};
enum class InventoryMoveItemState
{
	EmptySlot,
	Stacked,
	Swapped,
	NotEnough,
	OutOfRange,
	SameSlot,
	SwapPartial,
	Error
};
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

constexpr int INVENTORY_ROW_COUNT = 10;
constexpr int INVENTORY_COL_COUNT = 10;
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

	// 인벤토리 아이템 전체 카운트를 반환
	int GetInventoryItemCount(ITEM_NUMBER itemId) const;
	bool IsAllEquipmentSlotEmpty() const;
	int BuildInventoryItemMap(int itemMap[]) const;

	const ItemInfo& GetInventoryItemInfo(int index) const { return _inventory[index / 10][index % 10].item; }
	const ItemInfo& GetEquipmentItemInfo(int index) const { return _equipmentList[index]; }
	const InventorySlot& GetInventorySlot(int inventoryIndex) const { return _inventory[inventoryIndex / 10][inventoryIndex % 10]; }

	bool IsInventorySlotEmpty(int index) const { return _inventory[index / 10][index % 10].item.id == ITEM_NUMBER::NONE; }
	bool IsEquipment(int index) const { return GetInventoryItemInfo(index).type == ITEM_TYPE::Equipment; }
	bool IsEquipmentSlotEmpty(int index) const { return _equipmentList[index].id == ITEM_NUMBER::NONE; }


	InventoryAddItemState BuyItemToShop(const ItemInfo& item, int buyCount);
	InventoryRemoveItemState SellItemToShop(const ItemInfo& item, int sellCount);

	InventoryAddItemState TryAddItem(const ItemInfo& item, int count = 1);
	InventoryMoveItemState TryMoveItem(int fromIndex, int toIndex, int count);
	InventoryRemoveItemState TryRemoveItem(const ItemInfo& item, int count = 1);
	UnEquipItemState TryUnEquip(int equipmentIndex);
	EquipItemState TryEquip(int inventoryIndex);

private:
	struct SlotResultForAdd
	{
		int slotIndex;
		InventoryAddItemState state;
	};
	SlotResultForAdd FindSlotResultForAdd(const ItemInfo& item, int addCount) const;

	struct RemoveEntry
	{
		RemoveEntry() : slotIndex(0), count(0) {}
		RemoveEntry(int inSlotIndex, int inCount) : slotIndex(inSlotIndex), count(inCount) { }

		int slotIndex;
		int count;
	};
	struct SlotResultForRemove
	{
		SlotResultForRemove() : state(InventoryRemoveItemState::Error), entries(), entryCount(0) {}

		InventoryRemoveItemState state;
		RemoveEntry entries[INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT];
		int entryCount;
	};
	SlotResultForRemove FindSlotResultForRemove(const ItemInfo& item, int removeCount) const;

	void CleanInventoryItem(int slotIndex)
	{
		_inventory[slotIndex / 10][slotIndex % 10] = InventorySlot();
	}
	void CleanEquipmentSlot(int slotIndex)
	{
		_equipmentList[slotIndex] = ItemInfo();
	}

	// TODO : 카운트 이동은 없는 상황.
	// 장비는 ItemInfo로 되어있어서 현재는 어쩔 수 없다.
	void ChangeItemPosition(ItemInfo& item1, ItemInfo& item2)
	{
		ItemInfo temp = item1;
		item1 = item2;
		item2 = temp;
	}
	bool SwapInventoryItemSlot(int fromIndex, int toIndex)
	{
		if (fromIndex == toIndex)
			return false;

		InventorySlot& from = _inventory[fromIndex / 10][fromIndex % 10];
		InventorySlot& to = _inventory[toIndex / 10][toIndex % 10];

		InventorySlot temp = from;
		from = to;
		to = temp;
		return true;
	}

private:
	bool			_isMade;
	int				_money;
	int				_exp;
	ItemInfo		_equipmentList[EQUIPMENT_LIST_COUNT]; // 무기, 투구, 손, 갑옷, 다리, 신발(0~5)
	InventorySlot	_inventory[INVENTORY_ROW_COUNT][INVENTORY_COL_COUNT];

};

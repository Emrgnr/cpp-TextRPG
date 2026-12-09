#pragma once
#include "CreatureInfo.h"
#include "InventoryInfo.h"
#include "PlayerStat.h"


// 반환 할 "결과"의 역할
enum InventoryAddItemState
{
	Stacked,
	EmptySlot,
	Full,
	Error
};

enum InventoryRemoveItemState
{
	Removed,
	NotFound,
	NotEnough,
	Error
};

enum InventoryMoveItemState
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

constexpr int INVENTORY_ROW_COUNT = 10;
constexpr int INVENTORY_COL_COUNT = 10;
constexpr int EQUIPMENT_LIST_COUNT = 6;

class PlayerInfoT : public CreatureInfoT
{
public:

	PlayerInfoT() : CreatureInfoT(), _isMade(true), _money(0), _exp(0), _equipmentList(), _inventory()
	{

	}

	PlayerInfoT(const CreatureStat& stat) : CreatureInfoT(stat), _isMade(true), _money(0), _exp(0), _equipmentList(), _inventory()
	{

	}

	// 클래스안에서 함수 구현을 쓴 경우, 해당 함수는 자동으로 inline 함수 취급
public:
	int GetMoney() const { return _money; }
	int GetExp() const { return _exp; }
	bool IsMade() const { return _isMade; }

public:
	void GainExp(int amount)
	{
		_exp += amount;
	}
	bool CanLevelUp() const
	{
		if (_exp >= GetMaxExp())
			return true;
		return false;
	}

	// 인벤토리 아이템 전체 카운트를 반환
	int GetInventoryItemCount(int itemId) const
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
	// 슬롯 한개 대상으로 카운트 반환
	int GetInventorySlotItemCount(int slotIndex) const
	{
		return _inventory[slotIndex / 10][slotIndex % 10].count;
	}


	bool HasMoney(int price) const
	{
		if (_money >= price)
			return true;

		return false;
	}
	void ModifyMoney(int price)
	{
		_money += price;
	}

	// 방어용 return bool
	bool TryAddItem(const ItemInfo& item, int count = 1)
	{
		// FindSlot
		int slotIndex = FindSlotForAdd(item, count).slotIndex;

		// 인벤토리가 꽉 차지 않은 경우
		if (slotIndex != -1)
		{
			_inventory[slotIndex / 10][slotIndex % 10].item = item;
			// count값의 초기값이 반드시 0이라는 보장이 있어야한다.
			_inventory[slotIndex / 10][slotIndex % 10].count += count;
			return true;
		}
		return false;
	}

	// TODO
	InventoryRemoveItemState TryRemoveItem(const ItemInfo& item, int count = 1)
	{
		SlotResultForRemove result = FindSlotForRemove(item, count);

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

	bool TryUnEquip(int equipmentIndex)
	{
		// 빈 슬롯이 있으면 추가/없으면 false
		if (TryAddItem(_equipmentList[equipmentIndex]) == false)
			return false;

		// 스탯 차감
		RemoveEquipBonus(_equipmentList[equipmentIndex]);

		// equipmentList 슬롯내 아이템 재생성
		CleanEquipmentSlot(equipmentIndex);
		return true;
	}

	bool TryEquip(int inventoryIndex)
	{
		if (IsInventorySlotEmpty(inventoryIndex) == true)
			return false;

		// 장비칸 인덱스
		// 장착시킬 장비의 타입이 들어갈 장비칸의 인덱스

		// Weapon : 1
		// Boots : 6
		int equipmentIndex = (_inventory[inventoryIndex / 10][inventoryIndex % 10].item.type) - 1;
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
		}
		// 빈 슬롯이 아닌 경우
		else
		{
			// 아이템 자체 위치 변경
			ChangeItemPosition(_equipmentList[equipmentIndex], _inventory[inventoryIndex / 10][inventoryIndex % 10].item);
		}
		return true;
	}

	InventoryMoveItemState TryMoveItem(int fromIndex, int toIndex, int count)
	{
		InventoryMoveItemState state = ReturnStateMoveItem(fromIndex, toIndex, count);

		if (state != InventoryMoveItemState::EmptySlot &&
			state != InventoryMoveItemState::Stacked &&
			state != InventoryMoveItemState::Swapped)
			return state;

		InventorySlot& from = _inventory[fromIndex / 10][fromIndex % 10];
		InventorySlot& to = _inventory[toIndex / 10][toIndex % 10];

		switch (state)
		{
		case InventoryMoveItemState::EmptySlot:
			to.item = from.item;
			to.count = count;

			from.count -= count;
			if (from.count < 0)
				from.item = ItemInfo();
			break;
		case InventoryMoveItemState::Stacked:
			to.count += count;

			from.count -= count;
			if (from.count == 0)
				from.item = ItemInfo();
			break;
		case InventoryMoveItemState::Swapped:
			SwapInventoryItemSlot(fromIndex, toIndex);
			break;
		default: // SameSlot, OutOfRange, NotEnough, SwapPartial
			break;
		}

		return state;
	}


// private와 public의 차이
// 알아야하는 범위를 줄인다.
// private는 경계를 좁게 만들어서, 읽을 떄 몰라도 되는 범위가 넒어지게 만든다
// 구조의 가치 : 읽을 떄 몰라도 되는 범위가 넒어지게 만든다


// 이걸 합치면 밖으로 새는게 생기는가?
// 내부 정보가 public으로 나간다.
// 호출하는쪽이 알아야 할게 늘어나는가?
public:
	InventoryAddItemState ReturnStateAddItem(const ItemInfo& item, int count = 1) const;
	InventoryRemoveItemState ReturnStateRemoveItem(const ItemInfo& item, int count = 1) const;
	InventoryMoveItemState ReturnStateMoveItem(int fromIndex, int toIndex, int count = 1) const;

	InventoryAddItemState BuyItemToShop(const ItemInfo& item, int buyCount);
	InventoryRemoveItemState SellItemToShop(const ItemInfo& item, int sellCount);

	ItemInfo GetInventoryItemInfo(int index) const;
	bool IsInventorySlotEmpty(int index) const;
	bool IsEquipment(int index) const;

	ItemInfo GetEquipmentItemInfo(int index) const;
	bool IsEquipmentSlotEmpty(int index) const;
	bool IsAllEquipmentSlotEmpty() const;

	void AddEquipBonus(const ItemInfo& item) { ApplyEquipBonus(item.hp, item.att, item.def, +1); }
	void RemoveEquipBonus(const ItemInfo& item) { ApplyEquipBonus(item.hp, item.att, item.def, -1); }

	int BuildInventoryItemMap(int itemMap[]) const;
	const InventorySlot& GetInventorySlot(int inventoryIndex) const
	{
		return _inventory[inventoryIndex / 10][inventoryIndex % 10];
	}

	// 내부 호출 함수들
private:
	// slotIndex는 굳이 밖에서 알 필요가 없다.
	// 나중에 필요할 때 해도 늦지않다.
	struct SlotResultForAdd
	{
		int slotIndex;
		InventoryAddItemState state;
	};
	SlotResultForAdd FindSlotForAdd(const ItemInfo& item, int addCount) const;

	struct RemoveEntry
	{
		int slotIndex;
		int count;
	};
	struct SlotResultForRemove
	{
		InventoryRemoveItemState state;
		RemoveEntry entries[INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT];
		int entryCount;
	};
	SlotResultForRemove FindSlotForRemove(const ItemInfo& item, int removeCount) const;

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


struct PlayerInfo : CreatureInfo
{
	// 초기화 하더라도 0으로 밀지않음. 내가 의도한 값으로 채워져있음
	InventorySlot inventory[10][10] = {};

	// 장착한 장비의 정보?
	ItemInfo equipmentList[6] = {};

	// 플레이어가 가진 돈
	int money = 0;

	// 플레이어 생성 판단
	bool isMade = false;
};

// 초기 플레이어 스탯 테이블(설계도)
const PlayerInfo playerStatTable[] =
{
	{ { false, "기사", 0, 1, 1, 150, 15, 10 },{},{}, 0, false },
	{ { false, "아처", 0, 1, 2, 120, 21, 7 },{},{}, 0, false },
	{ { false, "마법사", 0, 1, 3, 100, 25, 5 },{},{}, 0, false }
};

int GetPlayerMaxHP(const PlayerInfo* playerInfo);
int GetCurrentPlayerMaxExpOfPlayeLevel(const PlayerInfo* playerinfo);
void ShowPlayerStat(const PlayerInfo* playerInfo);


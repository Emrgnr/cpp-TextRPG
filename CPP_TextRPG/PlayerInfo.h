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
	RemovedAll,
	NotFound,
	NotEnough,
	Error
};

// PlayerInfo 클래스 생성
constexpr int INVENTORY_ROW_COUNT = 10;
constexpr int INVENTORY_COL_COUNT = 10;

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
	bool TryAddItem(const ItemInfo& item, int count)
	{
		// FindSlot
		int slotIndex = FindSlotForAdd(item).slotIndex;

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

	bool TryRemoveItem(const ItemInfo& item, int count)
	{
		SlotResultForRemove slotResult = FindSlotForRemove(item, count);

		if (slotResult.slotIndex != -1)
		{
			switch (slotResult.state)
			{
			case InventoryRemoveItemState::RemovedAll:
				// 인벤토리 슬롯 재생성
				// 생성자 호출 -> 임시 객체 -> 소멸자 호출
				// 영구적인 위치로 복사해서 사용.
				_inventory[slotResult.slotIndex / 10][slotResult.slotIndex % 10] = InventorySlot();
				break;
			case InventoryRemoveItemState::Removed:
				_inventory[slotResult.slotIndex / 10][slotResult.slotIndex % 10].count -= count;
				break;
			}
		}
		// 아이디 자체가 없거나 & 삭제할 개수가 충분하지 않은 경우
		return false;
	}


public:
	InventoryAddItemState ReturnStateAddItem(const ItemInfo& item);
	InventoryRemoveItemState ReturnStateRemoveItem(const ItemInfo& item, int count = 1);

	InventoryAddItemState BuyItemToShop(const ItemInfo& item, int buyCount);
	InventoryRemoveItemState SellItemToShop(const ItemInfo& item, int sellCount);

	ItemInfo GetInventoryItemInfo(int index) const;
	bool IsInventorySlotEmpty(int index) const;

	// private와 public의 차이
	// 알아야하는 범위를 줄인다.
	// private는 경계를 좁게 만들어서, 읽을 떄 몰라도 되는 범위가 넒어지게 만든다
	// 구조의 가치 : 읽을 떄 몰라도 되는 범위가 넒어지게 만든다


	// 이걸 합치면 밖으로 새는게 생기는가?
	// 내부 정보가 public으로 나간다.
	// 호출하는쪽이 알아야 할게 늘어나는가?
private:

	// slotIndex는 굳이 밖에서 알 필요가 없다.
	// 나중에 필요할 때 해도 늦지않다.
	struct SlotResultForAdd
	{
		int slotIndex;
		InventoryAddItemState state;
	};
	SlotResultForAdd FindSlotForAdd(const ItemInfo& item) const;
	struct SlotResultForRemove
	{
		int slotIndex;
		InventoryRemoveItemState state;
	};
	SlotResultForRemove FindSlotForRemove(const ItemInfo& item, int removeCount) const;

private:
	bool			_isMade;
	int				_money;
	int				_exp;
	ItemInfo		_equipmentList[6];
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


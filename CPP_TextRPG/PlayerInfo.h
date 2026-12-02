#pragma once
#include "CreatureInfo.h"
#include "InventoryInfo.h"
#include "PlayerStat.h"


// 반환 할 "결과"의 역할
enum AddItemResult
{
	Stacked,
	NewSlot,
	Full,
	NoMoney
};

// PlayerInfo 클래스 생성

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
	int GainExpTryLevelUp(int amount)
	{
		_exp += amount;
		int levelUpCount = 0;
		while (_exp >= GetMaxExp())
		{
			_exp -= GetMaxExp();
			LevelUp();
			levelUpCount++;
		}
		return levelUpCount;
	}
	int GetInventoryItemCount(int itemId) const
	{
		int itemCount = 0;
		for (int i = 0; i < 10; i++)
		{
			for (int j = 0; j < 10; j++)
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
	void SpendMoney(int price)
	{
		_money -= price;
	}
public:
	AddItemResult TryAddItemToInventory(int itemId, int count);
	AddItemResult TryBuyItemToShop(int itemId, int buyCount);

private:
	bool			_isMade;
	int				_money;
	int				_exp;
	ItemInfo		_equipmentList[6];
	InventorySlot	_inventory[10][10];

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


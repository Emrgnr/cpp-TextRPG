#pragma once
#include "CreatureInfo.h"
#include "MonsterStat.h"
#include "ItemNumber.h"


enum MONSTER_NUMBER
{
	SKELETON = 1,
	SLIME,
	ORC
};
struct DropItem
{
	int itemId = -1;
	int dropRate = 0;
};

struct MonsterInfo : CreatureInfo
{
	DropItem dropTable[5];
	int dropCount = 0;
};

class MonsterInfoT : public CreatureInfoT
{
public:
	MonsterInfoT() : CreatureInfoT(), _rewardExp(0), _dropTable()
	{

	}
	MonsterInfoT(const MonsterStat& stat) : CreatureInfoT(stat.base), _rewardExp(stat.rewardExp), _dropTable()
	{

	}
public:
	int GetRewardExp() const { return _rewardExp; }
	int GetDropCount() const
	{
		int count = 0;
		while (count < MAX_DROP_COUNT && _dropTable[count].itemId != -1)
			count++;
		return count;
	}
	int TGetMonsterDropItemId() const;
public:

private:
	int _rewardExp;
	DropItemT _dropTable[MAX_DROP_COUNT];
};

// 초기 몬스터 스탯 테이블(설계도)
const MonsterInfo monsterStatTable[] =
{
	{ false, "해골", 50, 1, MONSTER_NUMBER::SKELETON, 80, 15, 5,
		{
			{ WEAPON_NUMBER::LONG_SWORD, 15},
			{ WEAPON_NUMBER::GOOD_ARROW, 20 },
		}, 2
	},
	{ false, "슬라임", 80, 1, MONSTER_NUMBER::SLIME, 100, 10, 8,
		{
			{ ITEM_NUMBER::BOTTOM_ITEM, 10 },
			{ ITEM_NUMBER::MID_ITEM, 5 }
		}, 2
	},
	{ false, "오크", 110, 1, MONSTER_NUMBER::ORC, 120, 11, 10,
		{
			{ ITEM_NUMBER::BOTTOM_ITEM, 20 },
			{ ITEM_NUMBER::MID_ITEM, 15 },
			{ ITEM_NUMBER::HIGH_ITEM, 10 }
		}, 3
	}
};

int GetMonsterDropItemId(const MonsterInfo* monsterInfo);
#pragma once
#include "CreatureInfo.h"
#include "MonsterStat.h"

class MonsterInfo : public CreatureInfo
{
public:
	MonsterInfo() : CreatureInfo(), _rewardExp(0), _dropTable()
	{

	}

	// 생성자에서는 배열로 배열을 초기화할 수 없음.
	MonsterInfo(const MonsterStat& stat) : CreatureInfo(stat.base), _rewardExp(stat.rewardExp)
	{
		for (int i = 0; i < MAX_DROP_COUNT; i++)
			_dropTable[i] = stat.dropTable[i];
	}
public:
	int GetRewardExp() const { return _rewardExp; }
	int GetDropCount() const
	{
		int count = 0;
		while (count < MAX_DROP_COUNT && _dropTable[count].itemId != ITEM_NUMBER::NONE)
			count++;
		return count;
	}
	ITEM_NUMBER GetMonsterDropItemId() const;

private:
	int _rewardExp;
	DropItem _dropTable[MAX_DROP_COUNT];
};
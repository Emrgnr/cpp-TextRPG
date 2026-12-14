#pragma once
#include "CreatureStat.h"
#include "ItemNumber.h"

struct DropItem
{
	DropItem() : itemId(static_cast<ITEM_NUMBER>(-1)), dropRate(0) {}
	DropItem(ITEM_NUMBER id, int rate) : itemId(id), dropRate(rate) {}

	ITEM_NUMBER itemId;
	int dropRate;
};

constexpr int MAX_DROP_COUNT = 5;
constexpr int MONSTER_COUNT = 3;


struct MonsterStat
{
	CreatureStat base;
	int rewardExp;
	DropItem dropTable[MAX_DROP_COUNT];
};

extern const MonsterStat monsterStatTableT[MONSTER_COUNT];




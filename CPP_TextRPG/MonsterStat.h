#pragma once
#include "CreatureStat.h"

struct DropItemT
{
	DropItemT() : itemId(-1), dropRate(0) {}
	DropItemT(int id, int rate) : itemId(id), dropRate(rate) {}

	int itemId;
	int dropRate;
};

constexpr int MAX_DROP_COUNT = 5;
constexpr int MONSTER_COUNT = 3;

struct MonsterStat
{
	CreatureStat base;
	int rewardExp;
	DropItemT dropTable[MAX_DROP_COUNT];
};

extern const MonsterStat monsterStatTableT[MONSTER_COUNT];




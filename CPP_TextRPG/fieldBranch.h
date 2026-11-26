#pragma once
#include "PlayerInfo.h"
#include "MonsterInfo.h"

enum FIELD_STATE
{
	FIELD_FIGHT = 1,
	FIELD_SEARCH,
	FIELD_TOWN,
};

// Field Branch
void CreateMonster(MonsterInfo* monsterInfo);
void FightMonster(PlayerInfo* playerInfo, MonsterInfo* monsterInfo);

// Field Helper
void CalculateLevelUpStat(PlayerInfo* playerInfo);
void TryLootDroppedItem(PlayerInfo* playerInfo, MonsterInfo* monsterInfo);

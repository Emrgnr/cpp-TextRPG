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
MonsterInfoT CreateMonster();
void FightMonster(PlayerInfoT& playerInfo, MonsterInfoT& monsterInfo);

// Field Helper
void CalculateLevelUpStat(PlayerInfo* playerInfo);
void TryLootDroppedItem(PlayerInfoT& playerInfo, MonsterInfoT& monsterInfo);

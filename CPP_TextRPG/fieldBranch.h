#pragma once
#include "MonsterInfo.h"

class PlayerInfo;

enum class FIELD_ACTION
{
	Fight = 1,
	Search,
	BackTown,
};

// Field Branch
MonsterInfo CreateMonster();
void FightMonster(PlayerInfo& playerInfo, MonsterInfo& monsterInfo);

// Field Helper
void TryLootDroppedItem(PlayerInfo& playerInfo, MonsterInfo& monsterInfo);

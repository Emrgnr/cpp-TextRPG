#pragma once
#include "CreatureInfo.h"
#include "InventoryInfo.h"

enum CHRACTER_NUMBER
{
	KNIGHT = 1,
	ARCHOR,
	MAGE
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
	{ { false, "기사", 0, 1, 1, 150, 15, 10 }, {}, {}, 0, false },
	{ { false, "아처", 0, 1, 2, 120, 21, 7 }, {}, {}, 0, false },
	{ { false, "마법사", 0, 1, 3, 100, 25, 5 }, {}, {}, 0, false }
};

int GetPlayerMaxHP(const PlayerInfo* playerInfo);
int GetCurrentPlayerMaxExpOfPlayeLevel(const PlayerInfo* playerinfo);
void ShowPlayerStat(const PlayerInfo* playerInfo);
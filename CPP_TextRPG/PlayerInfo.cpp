#include "PlayerInfo.h"
#include <iostream>

int GetPlayerMaxHP(const PlayerInfo* playerInfo)
{
	int baseHp = playerStatTable[playerInfo->type - 1].hp;
	float growthRate = (playerInfo->level - 1) * 0.3f;
	return baseHp + (int)(baseHp * growthRate);
};
int GetCurrentPlayerMaxExpOfPlayeLevel(const PlayerInfo* playerinfo)
{ 
	return playerinfo->level * 100; 
};
void ShowPlayerStat(const PlayerInfo* playerInfo)
{
	std::cout << "현재 플레이어의 스탯을 표시합니다." << std::endl << std::endl;
	std::cout << "---------------------------------" << std::endl;

	std::cout << "[PLAYER]" << std::endl;
	std::cout << "Name  : " << playerInfo->name << std::endl << std::endl;

	std::cout << "Level : " << playerInfo->level << std::endl;
	std::cout << "Exp   : " << playerInfo->exp << std::endl;
	std::cout << "HP    : " << playerInfo->hp << std::endl;
	std::cout << "ATT   : " << playerInfo->att << std::endl;
	std::cout << "DEF   : " << playerInfo->def << std::endl;
}
#pragma once
#include "PlayerInfo.h"

enum TOWN_STATE
{
	TOWN_FIELD = 1,
	TOWN_MYROOM,
	TOWN_SHOP,
	TOWN_LOBBY
};

// Town Branch
void EnterField(PlayerInfoT& playerInfo);
void EnterMyRoom(PlayerInfoT& playerInfo);
void EnterShop(PlayerInfoT& playerInfo);
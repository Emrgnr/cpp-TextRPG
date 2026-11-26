#pragma once
#include "PlayerInfo.h"

enum LOBBY_STATE
{
	LOBBY_CHOOSECHARACTER = 1,
	LOBBY_TOWN,
	LOBBY_GAMEEXIT
};



void GameStart();
void GameExit();


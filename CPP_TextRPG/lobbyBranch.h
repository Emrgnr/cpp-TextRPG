#pragma once


enum class LOBBY_STATE
{
	ChooseCharacter = 1,
	EnterTown,
	GameExit
};


void GameStart();
void GameExit();


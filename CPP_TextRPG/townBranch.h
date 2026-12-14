#pragma once

class PlayerInfo;

enum class TOWN_STATE
{
	EnterField = 1,
	EnterMyRoom,
	EnterShop,
	EnterLobby
};

// Town Branch
void EnterField(PlayerInfo& playerInfo);
void EnterMyRoom(PlayerInfo& playerInfo);
void EnterShop(PlayerInfo& playerInfo);
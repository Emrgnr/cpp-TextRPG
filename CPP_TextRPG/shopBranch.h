#pragma once

class PlayerInfo;

enum class SHOP_ACTION
{
	Buy = 1,
	Sell,
	BackTown,
};

// Shop Branch
void EnterItemBuyingState(PlayerInfo& playerInfo);
void EnterItemSellingState(PlayerInfo& playerInfo);

// Shop Helper
int BuildShopItemMap(int itemMap[]);
#pragma once
#include "PlayerInfo.h"

// Shop Branch
void EnterItemBuyingState(PlayerInfoT& playerInfo);
void EnterItemSellingState(PlayerInfoT& playerInfo);

// Shop Helper
void BuyItemToShop(PlayerInfo& playerInfo, int realIndex, int buyCount);
void SellItemToShop(PlayerInfo* playerInfo, int realIndex, int sellCount);

int BuildShopItemMap(int itemMap[]);
#pragma once
#include "PlayerInfo.h"

// Shop Branch
void EnterItemBuyingState(PlayerInfo* playerInfo);
void EnterItemSellingState(PlayerInfo* playerInfo);
// Shop Helper
void BuyItemToShop(PlayerInfo* playerInfo, int realIndex, int buyCount);
void SellItemToShop(PlayerInfo* playerInfo, int realIndex, int sellCount);
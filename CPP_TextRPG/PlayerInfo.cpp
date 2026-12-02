#include "PlayerInfo.h"
#include <iostream>

AddItemResult PlayerInfoT::TryAddItemToInventory(int itemId, int count = 1)
{
	const ItemInfo& info = GetItemInfo(itemId);
	const bool stackable = CanStack(info);

	// 스택 가능하면 기존 칸부터 찾기
	if (stackable == true)
	{
		for (int i = 0; i < 10; i++)
		{
			for (int j = 0; j < 10; j++)
			{
				if (_inventory[i][j].item.id == itemId)
				{
					_inventory[i][j].count += count;
					return AddItemResult::Stacked;
				}
			}
		}
	}
	// 빈 칸 찾기
	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			if (_inventory[i][j].item.id == -1)
			{
				_inventory[i][j].item = info;
				if (stackable == false)
				{
					// Item 고유 Id. 
					// TODO : ItemInfo 클래스 static 멤버 추가. 
					//_inventory[i][j].item.instanceId = newInstanceID++;
				}
				_inventory[i][j].count = count;
				return AddItemResult::NewSlot;
			}
		}
	}
	return AddItemResult::Full;
}
AddItemResult PlayerInfoT::TryBuyItemToShop(int itemId, int buyCount)
{
	const ItemInfo& info = GetItemInfo(itemId);
	const bool stackable = CanStack(info);

	int totalPrice = info.price * buyCount;

	if (!HasMoney(totalPrice))
		return AddItemResult::NoMoney;
	
	AddItemResult result = TryAddItemToInventory(info.id);

	if (result != AddItemResult::Full)
		SpendMoney(totalPrice);

	return result;

}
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
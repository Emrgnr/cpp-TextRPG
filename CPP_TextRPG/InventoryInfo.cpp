#include "InventoryInfo.h"
#include "PlayerInfo.h"
#include <iostream>

void CleanInventoryItem(ItemInfo* item)
{
	ItemInfo temp;
	*item = temp;
}
int TryShowInventoryItem(PlayerInfo& playerInfo, int itemMap[100])
{
	int count = 0;
	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			// 빈 슬롯인 경우
			if (playerInfo.inventory[i][j].item.id == -1)
			{
				std::cout << "[" << displayCount++ << "] " << "빈 슬롯 " << "\t";
			}
			// 빈 슬롯이 아닌 경우
			else if (playerInfo->inventory[i][j].item.id != -1)
			{

				std::cout << "[" << displayCount++ << "] " << playerInfo->inventory[i][j].item.name << "\t";
			}
			itemMap[count++] = ((i * 10) + j);

		}
		std::cout << std::endl << std::endl;
	}
	return count;
}

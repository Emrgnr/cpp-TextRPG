#include "ItemInfo.h"
// Helper Function
ItemInfo GetItemInfo(int itemId)
{
	for (int i = 0; i < sizeof(itemTable) / sizeof(itemTable[0]); i++)
	{
		if (itemId == itemTable[i].id)
			return itemTable[i];
	}
	return ItemInfo{};
}

bool CanStack(const ItemInfo& item)
{
	return item.stackable;
}

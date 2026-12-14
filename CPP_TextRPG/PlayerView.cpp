#include "PlayerView.h"
#include "PlayerInfo.h"

#include <iostream>

void PrintStat(const PlayerInfo& playerInfo)
{
	std::cout << "현재 플레이어의 스탯을 표시합니다." << std::endl << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << "[PLAYER]" << std::endl;
	std::cout << "Name  : " << playerInfo.GetName() << std::endl;
	std::cout << "Level : " << playerInfo.GetLevel() << std::endl;
	std::cout << "Exp   : " << playerInfo.GetExp() << std::endl;
	std::cout << "HP    : " << playerInfo.GetHp() << std::endl;
	std::cout << "ATT   : " << playerInfo.GetAtt() << std::endl;
	std::cout << "DEF   : " << playerInfo.GetDef() << std::endl;
	std::cout << "---------------------------------" << std::endl;
}

// 플레이어의 인벤토리를 "출력"하는 부분이라 shopBranch에 있는게 맞다.
// playerInfo안에는 cout을 하지 않는다.
void PrintInventory(const PlayerInfo& playerInfo)
{
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		if (playerInfo.IsInventorySlotEmpty(slotIndex) == false)
			std::cout << "[" << (slotIndex + 1) << "] " << playerInfo.GetInventoryItemInfo(slotIndex).name << "\t";
		else
			std::cout << "[" << (slotIndex + 1) << "] " << "빈 슬롯" << "\t";

		if (((slotIndex + 1) % INVENTORY_COL_COUNT) == 0)
			std::cout << std::endl;
	}
}
void PrintFilteringSlots(const PlayerInfo& playerInfo, const int filterMap[], int count)
{
	for (int slotIndex = 0; slotIndex < count; slotIndex++)
	{
		int invIndex = filterMap[slotIndex];

		if (playerInfo.IsInventorySlotEmpty(invIndex) == false)
			std::cout << "[" << (invIndex + 1) << "] " << playerInfo.GetInventoryItemInfo(invIndex).name << "\t";
	}
	std::cout << std::endl;
}
void PrintInventoryItemInfo(PlayerInfo& playerInfo, int itemIndex)
{
	const InventorySlot& itemSlot = playerInfo.GetInventorySlot(itemIndex);
	// 장비가 아니라면(현재는 stackable이 검증 방식)
	if (playerInfo.IsEquipment(itemIndex) == false)
	{
		std::cout << "해당 아이템의 상세 정보를 확인합니다" << std::endl << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "NAME  : " << itemSlot.item.name << std::endl;
		std::cout << "COUNT : " << itemSlot.count << std::endl;
		std::cout << "---------------------------------" << std::endl;
	}
	else
	{
		std::cout << "해당 장비의 상세 정보를 확인합니다" << std::endl << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "NAME : " << itemSlot.item.name << std::endl;
		std::cout << "HP : " << itemSlot.item.hp << std::endl;
		std::cout << "ATT : " << itemSlot.item.att << std::endl;
		std::cout << "DEF : " << itemSlot.item.def << std::endl;
		std::cout << "---------------------------------" << std::endl;
	}
}

void PrintEquipmentListInfo(PlayerInfo& playerInfo, int equipIndex)
{
	const ItemInfo& item= playerInfo.GetEquipmentItemInfo(equipIndex);

	std::cout << "해당 장비의 상세 정보를 확인합니다" << std::endl << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << "NAME : " << item.name << std::endl;
	std::cout << "HP : " <<   item.hp << std::endl;
	std::cout << "ATT : " <<  item.att << std::endl;
	std::cout << "DEF : " <<  item.def << std::endl;
	std::cout << "---------------------------------" << std::endl;
}
void PrintCurrentEquipmentList(PlayerInfo& playerInfo)
{
	std::cout << "---------------------------------" << std::endl;
	std::cout << "[PLAYER]" << std::endl;

	for (int slotIndex = 0; slotIndex < EQUIPMENT_LIST_COUNT; slotIndex++)
	{
		if (playerInfo.IsEquipmentSlotEmpty(slotIndex) == true)
			std::cout << "[" << slotIndex + 1 << "] " << "빈 슬롯" << std::endl;
		else
			// TODO : 어떤 타입인지(무기, 투구, 갑옷 등) 보여주도록 해야함. ItemInfo쪽 수정하면서 같이 수정할 것
			std::cout << "[" << slotIndex + 1 << "] " << playerInfo.GetEquipmentItemInfo(slotIndex).name << std::endl;
	}
	std::cout << "---------------------------------" << std::endl;
}
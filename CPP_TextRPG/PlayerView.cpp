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

void PrintInventory(const PlayerInfo& playerInfo)
{
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		if (playerInfo.Inventory().GetOccupiedSlot(slotIndex) != nullptr)
			std::cout << "[" << (slotIndex + 1) << "] " << playerInfo.Inventory().GetOccupiedSlot(slotIndex)->item.name << "\t";
		else
			std::cout << "[" << (slotIndex + 1) << "] " << "빈 슬롯" << "\t";

		if (((slotIndex + 1) % INVENTORY_COL_COUNT) == 0)
			std::cout << std::endl;
	}
}

// Review 
// 기존에 GetInventoryItemInfo를 했던 부분 GetOccupiedSlot으로 검증 및 출력까지 담당
// 인덱스를 슬롯 정보로 해석하는 구간이기에, nullptr 검사를 해줬다.
// 하나의 인덱스를 받고 해당 정보를 보여주는게 아니라, 순회하면서 보여주는 개념이라 이미 검증된걸 넘겨준다는 개념이 성립하지 않는다.
// 안에서 검증한다.
void PrintFilteringSlots(const PlayerInfo& playerInfo, const int filterMap[], int count)
{
	for (int slotIndex = 0; slotIndex < count; slotIndex++)
	{
		int invIndex = filterMap[slotIndex];

		if (playerInfo.Inventory().GetOccupiedSlot(invIndex) != nullptr)
			std::cout << "[" << (invIndex + 1) << "] " << playerInfo.Inventory().GetOccupiedSlot(invIndex)->item.name << "\t";
	}
	std::cout << std::endl;
}

// Review
// 이미 검증된 슬롯을 인자로 넘겨줘서 아래서 활용하는 방식으로 수정
void PrintInventoryItemInfo(PlayerInfo& playerInfo, const InventorySlot& slot)
{
	if (slot.item.type != ITEM_TYPE::Equipment)
	{
		std::cout << "해당 아이템의 상세 정보를 확인합니다" << std::endl << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "NAME  : " << slot.item.name << std::endl;
		std::cout << "COUNT : " << slot.count << std::endl;
		std::cout << "---------------------------------" << std::endl;
	}
	else
	{
		std::cout << "해당 장비의 상세 정보를 확인합니다" << std::endl << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "NAME : " << slot.item.name << std::endl;
		std::cout << "HP : " <<   slot.item.hp << std::endl;
		std::cout << "ATT : " <<  slot.item.att << std::endl;
		std::cout << "DEF : " <<  slot.item.def << std::endl;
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
			std::cout << "[" << slotIndex + 1 << "] " << playerInfo.GetEquipmentItemInfo(slotIndex).name << std::endl;
	}
	std::cout << "---------------------------------" << std::endl;
}
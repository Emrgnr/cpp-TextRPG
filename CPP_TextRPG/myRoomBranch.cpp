#include "myRoomBranch.h"
#include "PlayerInfo.h"
#include <iostream>

// MyRoom Branch
void EnterPlayerCurrentInventoryState(PlayerInfo* playerInfo)
{
	// 실제 인벤토리 아이템 위치 매핑 변수
	int itemMap[100] = {};
	bool exitCheckInventoryState = false;
	while (!exitCheckInventoryState)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "현재 플레이어의 인벤토리를 확인 할 수 있습니다." << std::endl << std::endl;
		std::cout << "---------------------------------" << std::endl;

		// 아이템이 한개도 없는 경우에는 그냥 패스
		if (Boolean_TryShowInventoryItem(playerInfo, itemMap) == false)
			return;

		std::cout << "---------------------------------" << std::endl;
		std::cout << "아이템을 선택하여 정보를 확인할 수 있습니다." << std::endl;
		std::cout << "아이템을 선택하시겠습니까 ?" << std::endl;
		std::cout << "(1) 예 (2) 아니요" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << ">";

		int input;
		std::cin >> input;

		switch (input)
		{
		case 1:
		{
			// 여기 있는 인벤토리를 기준으로 선택.
			// 아이템 상세 정보 확인(갯수 확인하기?)
			std::cout << "---------------------------------" << std::endl;
			std::cout << "아이템을 선택하여 정보를 확인할 수 있습니다." << std::endl;
			std::cout << "아이템 번호를 선택해주세요 !" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int itemIndex;
			std::cin >> itemIndex;

			int realIndex = itemMap[itemIndex - 1];
			std::cout << "---------------------------------" << std::endl;
			std::cout << "아이템 번호를 선택하셨습니다. 어떻게 하시겠습니까 ?" << std::endl;
			std::cout << "(1) 상세 정보 확인 (2) 아이템 위치 변경 (3) 아이템 버리기 (4) 아무것도 하지 않기" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int input;
			std::cin >> input;

			// 상세 정보 확인
			// 아이템 위치 변경
			// 아이템 버리기 정도
			switch (input)
			{
				// 상세 정보 확인
			case CHECK_INVENTORY_SHOWITEMINFO:
				ShowInventoryItemInfo(playerInfo, realIndex);
				break;
				// 아이템 위치 변경
			case CHECK_INVENTORY_MOVEITEM:
				TryMoveInventoryItem(playerInfo, realIndex, itemIndex);
				break;
				// 아이템 버리기
			case CHECK_INVENTORY_DELETEITEM:
				TryDeleteInventoryItem(playerInfo, realIndex);
				break;
				// 아무것도 하지 않기(되돌아가기)
			case CHECK_INVENTORY_EXIT:
				std::cout << "아이템 선택 화면으로 되돌아갑니다." << std::endl;
				break;
			}
		}
		break;
		case 2:
			std::cout << "개인룸으로 되돌아갑니다." << std::endl;
			exitCheckInventoryState = true;
			break;
		}
	}
}
void EnterPlayerCurrentEquipmentState(PlayerInfo* playerInfo)
{
	bool exitEquipState = false;
	while (!exitEquipState)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "현재 플레이어가 장착한 장비를 확인하는 공간입니다." << std::endl;
		std::cout << "기존 장비를 해제하거나 새로 장착할 수있고, 장비의 상세 정보를 확인할 수 있습니다." << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "[PLAYER]" << std::endl;
		std::cout << "[1] 무기 : " << ((playerInfo->equipmentList[0].id == -1) ? "빈 슬롯" : playerInfo->equipmentList[0].name) << std::endl;
		std::cout << "[2] 투구 : " << ((playerInfo->equipmentList[1].id == -1) ? "빈 슬롯" : playerInfo->equipmentList[1].name) << std::endl;
		std::cout << "[3] 갑옷 : " << ((playerInfo->equipmentList[2].id == -1) ? "빈 슬롯" : playerInfo->equipmentList[2].name) << std::endl;
		std::cout << "[4] 팔목 : " << ((playerInfo->equipmentList[3].id == -1) ? "빈 슬롯" : playerInfo->equipmentList[3].name) << std::endl;
		std::cout << "[5] 다리 : " << ((playerInfo->equipmentList[4].id == -1) ? "빈 슬롯" : playerInfo->equipmentList[4].name) << std::endl;
		std::cout << "[6] 신발 : " << ((playerInfo->equipmentList[5].id == -1) ? "빈 슬롯" : playerInfo->equipmentList[5].name) << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "(1) 장비 해제하기 (2) 장비 장착하기 (3) 상세 정보 확인하기 (4) 돌아가기" << std::endl;
		std::cout << ">";
		// 장비 장착 해제
		// 장비별 상태 확인(굳이?) -> 텍스트로 스탯을 전부 그려줘야하는데 너무 불편하다. 장비 단일 상태

		int choice;
		std::cin >> choice;

		switch (choice)
		{
			// 장비 장착 해제
		case CHECK_EQUIPMENT_TRY_UNEQUIPARMOR:
			TryUnEquipArmor(playerInfo);
			break;

			// 장비 장착하기(교체 포함)
		case CHECK_EQUIPMENT_TRY_EQUIPARMOR:
			TryEquipArmor(playerInfo);
			break;

			// 현재 장착한 장비 상세 정보 확인하기
		case CHECK_EQUIPMENT_SHOWARMORINFO:
			TryShowCurrentEquipmentInfo(playerInfo);
			break;
			// 개인룸으로 돌아가기
		case 4:
			std::cout << "개인룸으로 돌아갑니다." << std::endl;
			exitEquipState = true;
			break;

		}
	}
}

// MyRoom Helper
// -- Inventory & Stat
void TryMoveInventoryItem(PlayerInfo* playerInfo, int realIndex, int itemIndex)
{
	int moveItemCount = -1;
	// 개수가 한 개를 초과하는 경우
	if (playerInfo->inventory[realIndex / 10][realIndex % 10].count > 1)
	{
		while (moveItemCount <= 0)
		{
			std::cout << "---------------------------------" << std::endl;;
			std::cout << "이동하려는 아이템의 총 개수가 " << playerInfo->inventory[realIndex / 10][realIndex % 10].count << "개 입니다" << std::endl;
			std::cout << "몇 개를 이동시키시겠습니까 ?" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";
			int count;
			std::cin >> count;

			if (count <= 0)
			{
				std::cout << "잘못된 번호입니다. 다시 입력해주세요. " << std::endl;
				continue;
			}
			else if (count > playerInfo->inventory[realIndex / 10][realIndex % 10].count)
			{
				std::cout << "현재 가지고있는 수량보다 많은 개수의 아이템을 이동시킬 수 없습니다. 다시 입력해주세요." << std::endl;
				continue;
			}
			moveItemCount = count;
		}
	}

	std::cout << "---------------------------------" << std::endl;
	std::cout << "선택한 아이템을 몇 번으로 이동시키시겠습니까 ?" << std::endl;
	std::cout << "선택한 아이템의 번호 : " << itemIndex << std::endl;
	std::cout << "---------------------------------" << std::endl;

	// 실제 인벤토리 아이템 위치 매핑 변수
	int itemMap[100] = {};
	if (Boolean_TryShowInventoryItem(playerInfo, itemMap) == false)
		return;

	// 아이템 리스트가 쫙 펼쳐진상황.
	std::cout << ">";
	int posIndex;
	std::cin >> posIndex;
	int newIndex = itemMap[posIndex - 1];

	std::cout << "---------------------------------" << std::endl;
	std::cout << "이전 위치 번호: " << itemIndex << std::endl;
	std::cout << "신규 위치 번호: " << posIndex << std::endl;
	std::cout << "이동 시키시겠습니까 ?(이 선택은 되돌릴 수 없습니다)" << std::endl;
	std::cout << "(1) 예 (2) 아니요" << std::endl;
	std::cout << "---------------------------------" << std::endl;

	int posModifyChoice;
	std::cin >> posModifyChoice;

	if (posModifyChoice == 1)
	{
		TryChangeInventoryItemPosition(playerInfo, realIndex, newIndex, moveItemCount);
	}
	else if (posModifyChoice == 2)
	{
		std::cout << "이전으로 돌아갑니다." << std::endl;
		return;
	}
	else
	{
		std::cout << "잘못된 번호입니다. 이전으로 돌아갑니다. " << std::endl;
		return;
	}
}
void TryDeleteInventoryItem(PlayerInfo* playerInfo, int realIndex)
{
	int deleteItemCount = -1;
	// 개수가 한 개를 초과하는 경우
	if (playerInfo->inventory[realIndex / 10][realIndex % 10].count > 1)
	{
		while (deleteItemCount <= 0)
		{
			std::cout << "---------------------------------" << std::endl;;
			std::cout << "현재 보유하고 있는 아이템의 총 개수가 " << playerInfo->inventory[realIndex / 10][realIndex % 10].count << "개 입니다" << std::endl;
			std::cout << "몇 개를 버리시겠습니까 ?" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int count;
			std::cin >> count;

			if (count <= 0)
			{
				std::cout << "잘못된 번호입니다. 다시 입력해주세요. " << std::endl;
				continue;
			}
			else if (count > playerInfo->inventory[realIndex / 10][realIndex % 10].count)
			{
				std::cout << "현재 가지고있는 수량보다 많은 개수의 아이템을 버릴 수 없습니다. 다시 입력해주세요." << std::endl;
				continue;
			}
			deleteItemCount = count;
		}
	}

	std::cout << "---------------------------------" << std::endl;
	std::cout << "선택한 아이템(들)을 버리시겠습니까 ? (이 선택은 되돌릴 수 없습니다)" << std::endl;
	std::cout << "(1) 예 (2) 아니요" << std::endl;
	std::cout << "---------------------------------" << std::endl;

	int deleteChoice;
	std::cin >> deleteChoice;

	if (deleteChoice == 1)
	{
		DeleteInventoryItem(playerInfo, realIndex, deleteItemCount);

	}
	else if (deleteChoice == 2)
	{
		std::cout << "이전으로 돌아갑니다." << std::endl;
		return;
	}
	else
	{
		std::cout << "잘못된 번호입니다. 이전으로 돌아갑니다. " << std::endl;
		return;
	}
}

void ShowInventoryItemInfo(PlayerInfo* playerInfo, int itemIndex)
{
	ItemInfo item = playerInfo->inventory[itemIndex / 10][itemIndex % 10].item;


	if (item.stackable)
	{
		std::cout << "해당 아이템의 상세 정보를 확인합니다" << std::endl << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "NAME  : " << item.name << std::endl;
		std::cout << "COUNT : " << playerInfo->inventory[itemIndex / 10][itemIndex % 10].count << std::endl;
		std::cout << "---------------------------------" << std::endl;
	}
	else
	{
		std::cout << "해당 장비의 상세 정보를 확인합니다" << std::endl << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "NAME : " << item.name << std::endl;
		std::cout << "HP : " << item.hp << std::endl;
		std::cout << "ATT : " << item.att << std::endl;
		std::cout << "DEF : " << item.def << std::endl;
		std::cout << "---------------------------------" << std::endl;
	}
}
void TryChangeInventoryItemPosition(PlayerInfo* playerInfo, int oldIndex, int newIndex, int itemCount)
{
	// newIndex는 새로 이동할 위치의 인덱스
	// oldIndex는 기존에 있던 아이템의 위치 인덱스
	// itemCount는 이동할 아이템의 개수(장비라면 -1)

	// 개수가 여러개인 경우라면
	if (itemCount > 0)
	{
		// 이동하려는 위치가 빈 슬롯이 아니다 -> 겹칠 수 있는 아이템이 이미 존재한다. 
		if (playerInfo->inventory[newIndex / 10][newIndex % 10].item.id != -1)
		{
			// 새로운 위치에 개수 더하고, 이전 위치 개수 빼기
			playerInfo->inventory[newIndex / 10][newIndex % 10].count += itemCount;
			playerInfo->inventory[oldIndex / 10][oldIndex % 10].count -= itemCount;
			// 만약 전체 이동이라서 이전 위치에 개수가 0개라면?
			if (playerInfo->inventory[oldIndex / 10][oldIndex % 10].count <= 0)
			{
				// 이전 위치 아이템 없애기
				CleanInventoryItem(&playerInfo->inventory[oldIndex / 10][oldIndex % 10].item);
			}
			return;
		}
		// 이동하려는 아이템 개수만큼 이전 위치에서 마이너스 이후 새로운 위치(빈슬롯 X)에 통째로 복사
		playerInfo->inventory[oldIndex / 10][oldIndex % 10].count -= itemCount;
		playerInfo->inventory[newIndex / 10][newIndex % 10].item = playerInfo->inventory[oldIndex / 10][oldIndex % 10].item;
		return;
	}
	// 아이템 위치 이동
	// 새롭게 이동할 공간이 빈슬롯이라면, 이전에 있던 위치가 빈슬롯으로 바뀜. 빈슬롯 위치는 이동한 아이템으로 채워진다.
	ChangeItemPosition(&playerInfo->inventory[oldIndex / 10][oldIndex % 10].item, &playerInfo->inventory[newIndex / 10][newIndex % 10].item);
}
void DeleteInventoryItem(PlayerInfo* playerInfo, int inventoryIndex, int deleteItemCount)
{
	// 버리려는 아이템 개수가 한 개보다 많다면
	if (deleteItemCount > 1)
	{
		// 버릴 아이템 개수만큼만 제거
		playerInfo->inventory[inventoryIndex / 10][inventoryIndex % 10].count -= deleteItemCount;
		// 만약 버린 이후에 개수가 0개라면 날리기
		if (playerInfo->inventory[inventoryIndex / 10][inventoryIndex % 10].count <= 0)
		{
			CleanInventoryItem(&playerInfo->inventory[inventoryIndex / 10][inventoryIndex % 10].item);
			return;
		}
	}
	CleanInventoryItem(&playerInfo->inventory[inventoryIndex / 10][inventoryIndex % 10].item);
}

void ChangeItemPosition(ItemInfo* oldItem, ItemInfo* newItem)
{
	ItemInfo temp = *oldItem;
	*oldItem = *newItem;
	*newItem = temp;
}


// -- Equipment
void TryShowCurrentEquipmentInfo(PlayerInfo* playerInfo)
{
	// 장비를 한개라도 장착하고있는지
	bool noneEquip = false;
	for (int i = 0; i < 6; i++)
	{
		// 한 개라도 빈 슬롯이 아니라면
		if (playerInfo->equipmentList[i].id != -1)
		{
			break;
		}
		else
		{
			if (!noneEquip)
				noneEquip = true;
		}
	}
	// 전부 빈 슬롯이라면
	if (noneEquip)
	{
		std::cout << "현재 착용중인 장비가 없습니다 !" << std::endl;
		std::cout << "먼저 장비를 착용해주세요. " << std::endl;
		return;
	}
	while (true)
	{
		std::cout << "확인 할 장비 번호를 선택해주세요 !" << std::endl;
		int index;
		std::cin >> index;

		// 장비 번호중에 하나이고 빈 슬롯이 아닌 경우 
		if ((index >= 1 && index <= 6) && playerInfo->equipmentList[index - 1].id != -1)
		{
			ShowCurrentEquipmentInfo(playerInfo->equipmentList[index - 1]);
			break;
		}
		else
		{
			std::cout << "장비를 확인할 수 없는 번호입니다. 다시 입력해주세요" << std::endl;
		}
	}
}
void TryEquipArmor(PlayerInfo* playerInfo)
{
	// 현재 장비 리스트가 전부 뜸
	int displayCount = 1;
	int count = 0;
	int armorMap[100] = {};
	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			// 빈 슬롯이 아니고 겹칠 수 없는(장비)인 경우
			if (playerInfo->inventory[i][j].item.id != -1 && !playerInfo->inventory[i][j].item.stackable)
			{
				std::cout << "[" << displayCount++ << "] " << playerInfo->inventory[i][j].item.name << "\t";
				// 실제 인벤토리 배열의 위치.
				armorMap[count++] = ((i * 10) + j);
			}
		}
		std::cout << std::endl << std::endl;
	}
	if (count <= 0)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "인벤토리에 장비가 없습니다 ! 장비를 먼저 흭득해주세요. " << std::endl;
		std::cout << "---------------------------------" << std::endl;
		return;
	}

	std::cout << "---------------------------------" << std::endl;
	std::cout << "장비를 선택하여 정보를 확인하거나, 장착할 수 있습니다." << std::endl;
	std::cout << "장비 번호를 선택해주세요 !" << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << ">";

	int armorIndex;
	std::cin >> armorIndex;

	// 사용자가 1부터 count(실제 화면에 뜬 마지막 번호) 사이를 골랐는지 검증
	if (armorIndex < 1 || armorIndex > count)
	{
		std::cout << "잘못된 번호입니다. 돌아갑니다." << std::endl;
		return;
	}

	// 인벤토리 실제 인덱스
	int realIndex = armorMap[armorIndex - 1];

	// 이 상태에서 특정 아이템(장비)를 골라야함.
	// 상세 정보를 확인할껀지, 장착할껀지 ?
	std::cout << "---------------------------------" << std::endl;
	std::cout << "장비 번호를 선택하셨습니다. 어떻게 하시겠습니까 ?" << std::endl;
	std::cout << "(1) 상세 정보 확인 (2) 장착 하기" << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << ">";

	int input;
	std::cin >> input;

	switch (input)
	{
	case 1:
		// 장비 상세 정보만 확인하고 나옴.
		ShowInventoryItemInfo(playerInfo, realIndex);
		break;
	case 2:
		// 장비를 착용하려고 시도.
		EquipArmor(playerInfo, realIndex);
		break;
	}
}
void TryUnEquipArmor(PlayerInfo* playerInfo)
{
	// 장비를 한개라도 장착하고있는지
	bool noneEquip = false;
	for (int i = 0; i < 6; i++)
	{
		// 한 개라도 빈 슬롯이 아니라면
		if (playerInfo->equipmentList[i].id != -1)
		{
			break;
		}
		else
		{
			if (!noneEquip)
				noneEquip = true;
		}
	}
	// 전부 빈 슬롯이라면
	if (noneEquip)
	{
		std::cout << "현재 착용중인 장비가 없습니다 !" << std::endl;
		std::cout << "먼저 장비를 착용해주세요. " << std::endl;
		return;
	}
	while (true)
	{
		std::cout << "장착 해제 할 장비 번호를 선택해주세요 !" << std::endl;
		int index;
		std::cin >> index;

		// 장비 번호중에 하나이고 빈 슬롯이 아닌 경우 
		if ((index >= 1 && index <= 6) && playerInfo->equipmentList[index - 1].id != -1)
		{
			UnEquipArmor(playerInfo, index);
			break;
		}
		else
		{
			std::cout << "장비를 확인할 수 없는 번호입니다. 다시 입력해주세요" << std::endl;
		}
	}
}

void EquipArmor(PlayerInfo* playerInfo, int itemIndex)
{
	// 아이템의 원본 정보?
	// 플레이어의 장비에 장착을 시켜야함.
	// 선택한 아이템의 타입을 확인한다.

	// Weapon : 1
	// Helmet : 2
	// ...
	// Boots : 6
	int slotIndex = (playerInfo->inventory[itemIndex / 10][itemIndex % 10].item.type) - 1;
	// 사용자가 고른 타입 번호와 장비 슬롯 배열의 인덱스를 매칭시킨다.

	// 빈 슬롯이라면?
	if (playerInfo->equipmentList[slotIndex].id == -1)
	{
		playerInfo->equipmentList[slotIndex] = playerInfo->inventory[itemIndex / 10][itemIndex % 10].item;
		std::cout << "새로운 장비를 장착하셨습니다 !" << std::endl;

		// 스탯 반영
		playerInfo->hp += playerInfo->equipmentList[slotIndex].hp;
		playerInfo->att += playerInfo->equipmentList[slotIndex].att;
		playerInfo->def += playerInfo->equipmentList[slotIndex].def;

		// 인벤토리 아이템 삭제? -> 싹 밀어버리기.
		CleanInventoryItem(&playerInfo->inventory[itemIndex / 10][itemIndex % 10].item);
	}

	// 이미 장비가 있는 경우
	else
	{
		// 교체 함수(장착중인 아이템과 인벤토리 아이템 교체)
		TryChangeEquipment(playerInfo, &playerInfo->equipmentList[slotIndex], &playerInfo->inventory[itemIndex / 10][itemIndex % 10].item);
	}
}
void UnEquipArmor(PlayerInfo* playerInfo, int equipmentIndex)
{
	bool fullItem = true;
	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			// 빈슬롯인 경우
			if (playerInfo->inventory[i][j].item.id == -1)
			{
				if (fullItem)
					fullItem = false;

				// 장비에 달려있던 스탯을 플레이어 스탯에서 뺴준다.
				// 이미 착용중인 장비를 스탯에서 빼는거라 음수가 나올 수 없음
				playerInfo->hp -= playerInfo->equipmentList[equipmentIndex - 1].hp;
				playerInfo->att -= playerInfo->equipmentList[equipmentIndex - 1].att;
				playerInfo->def -= playerInfo->equipmentList[equipmentIndex - 1].def;

				// 위치 변경
				ChangeItemPosition(&playerInfo->equipmentList[equipmentIndex - 1], &playerInfo->inventory[i][j].item);
				return;
			}
		}
	}

	// 빈 슬롯이 한개도 없는 경우
	if (fullItem)
	{
		std::cout << "인벤토리에 빈 슬롯이 없습니다 !" << std::endl;
		std::cout << "먼저 인벤토리에 빈 슬롯을 확보해주세요. " << std::endl;
		return;
	}

}
void TryChangeEquipment(PlayerInfo* playerInfo, ItemInfo* oldItem, ItemInfo* newItem)
{
	std::cout << "---------------------------------" << std::endl;;
	std::cout << "이미 착용중인 장비가 존재합니다 !" << std::endl << std::endl;
	std::cout << "장비를 교체하시겠습니까 ?" << std::endl;
	std::cout << "---------------------------------" << std::endl;

	std::cout << "이전 장비" << std::endl << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << "NAME : " << oldItem->name << std::endl;
	std::cout << "HP : " << oldItem->hp << std::endl;
	std::cout << "ATT : " << oldItem->att << std::endl;
	std::cout << "DEF : " << oldItem->def << std::endl;
	std::cout << "---------------------------------" << std::endl << std::endl;

	std::cout << "새로운 장비" << std::endl << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << "NAME : " << newItem->name << std::endl;
	std::cout << "HP :" << newItem->hp << std::endl;
	std::cout << "ATT : " << newItem->att << std::endl;
	std::cout << "DEF : " << newItem->def << std::endl;
	std::cout << "---------------------------------" << std::endl << std::endl;
	std::cout << "(1) 교체한다 (2) 교체하지않는다." << std::endl;
	std::cout << ">";

	int input;
	std::cin >> input;

	switch (input)
	{
	case 1:
		std::cout << "장비를 교체합니다. 이전 장비는 새로운 장비가 있던 인벤토리 위치에 저장됩니다." << std::endl;
		ChangeEquipment(playerInfo, oldItem, newItem);
		std::cout << "장비 상태창으로 되돌아갑니다. " << std::endl;
		break;
	case 2:
		std::cout << "장비를 교체하지 않습니다. 장비 상태창으로 되돌아갑니다. " << std::endl;
		break;
	}

}
void ChangeEquipment(PlayerInfo* playerInfo, ItemInfo* oldItem, ItemInfo* newItem)
{
	playerInfo->hp += ((newItem->hp - oldItem->hp) <= 0 ? 0 : (newItem->hp - oldItem->hp));
	playerInfo->att += ((newItem->att - oldItem->att) <= 0 ? 0 : (newItem->att - oldItem->att));
	playerInfo->def += ((newItem->def - oldItem->def) <= 0 ? 0 : (newItem->def - oldItem->def));

	ChangeItemPosition(oldItem, newItem);
}
void ShowCurrentEquipmentInfo(ItemInfo equipment)
{
	std::cout << "해당 장비의 상세 정보를 표시합니다" << std::endl << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << "NAME : " << equipment.name << std::endl;
	std::cout << "HP : " << equipment.hp << std::endl;
	std::cout << "ATT : " << equipment.att << std::endl;
	std::cout << "DEF : " << equipment.def << std::endl;
	std::cout << "---------------------------------" << std::endl;
}

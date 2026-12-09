#include "myRoomBranch.h"
#include "PlayerInfo.h"
#include <iostream>

// MyRoom Branch
//TODO
void EnterPlayerCurrentInventoryState(PlayerInfoT& playerInfo)
{
	bool exitCheckInventoryState = false;
	while (!exitCheckInventoryState)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "현재 플레이어의 인벤토리를 확인 할 수 있습니다." << std::endl << std::endl;
		std::cout << "---------------------------------" << std::endl;
		ShowInventory(playerInfo);

		// 실제 인벤토리 아이템 위치 매핑 변수
		int invMap[INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT] = {};
		int invCount = playerInfo.BuildInventoryItemMap(invMap);
		if (invCount <= 0)
		{
			std::cout << "---------------------------------" << std::endl;
			std::cout << "현재 인벤토리에 아이템이 없습니다 ! " << std::endl;
			std::cout << "나중에 다시 방문해주세요. " << std::endl;
			std::cout << "---------------------------------" << std::endl;
			break;
		}

		std::cout << "---------------------------------" << std::endl;
		std::cout << "아이템을 선택하여 정보를 확인할 수 있습니다." << std::endl;
		std::cout << "아이템을 선택하시겠습니까 ?" << std::endl;
		std::cout << "(1) 예 (2) 아니요" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << ">";

		// TODO : switch 예외

		int switchInput;
		std::cin >> switchInput;

		switch (switchInput)
		{
		case 1:
		{
			ShowInventory(playerInfo);
			std::cout << "---------------------------------" << std::endl;
			std::cout << "아이템을 선택하여 정보를 확인할 수 있습니다." << std::endl;
			std::cout << "아이템 번호를 선택해주세요 !" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int itemIndex;
			std::cin >> itemIndex;

			int inventoryIndex = invMap[itemIndex - 1];
			std::cout << "---------------------------------" << std::endl;
			std::cout << "아이템 번호를 선택하셨습니다. 어떻게 하시겠습니까 ?" << std::endl;
			std::cout << "(1) 상세 정보 확인 (2) 아이템 위치 변경 (3) 아이템 버리기 (4) 아무것도 하지 않기" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int actionInput;
			std::cin >> actionInput;

			// TODO: action 예외

			// 상세 정보 확인
			// 아이템 위치 변경
			// 아이템 버리기 정도
			switch (actionInput)
			{
			// 상세 정보 확인
			case CHECK_INVENTORY_SHOWITEMINFO:
				ShowInventoryItemInfo(playerInfo, inventoryIndex);
				break;
			// 아이템 위치 변경
			case CHECK_INVENTORY_MOVEITEM: // Done
				EnterMoveInventoryItemState(playerInfo, inventoryIndex, itemIndex);
				break;
			// 아이템 버리기
			case CHECK_INVENTORY_DELETEITEM: // Done/WIP
				EnterDeleteInventoryItemState(playerInfo, inventoryIndex);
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
void ShowInventory(const PlayerInfoT& playerInfo)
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


void EnterDeleteInventoryItemState(PlayerInfoT& playerInfo, int inventoryIndex)
{
	int deleteItemCount = 1;
	const InventorySlot& deleteItemSlot = playerInfo.GetInventorySlot(inventoryIndex);
	const std::string saved_itemName = deleteItemSlot.item.name;   // 복사
	const int saved_itemId = deleteItemSlot.item.id;

	// 개수가 한 개를 초과하는 경우
	if (deleteItemSlot.HasMutipleItems())
	{
		while (true)
		{
			std::cout << "---------------------------------" << std::endl;;
			std::cout << "현재 슬롯에 있는 아이템의 총 개수가 " << deleteItemSlot.count << "개 입니다" << std::endl;
			std::cout << "몇 개를 버리시겠습니까 ?" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int input;
			std::cin >> input;

			if (input <= 0)
			{
				std::cout << "잘못된 번호입니다. 다시 입력해주세요. " << std::endl;
				continue;
			}
			else if (input > deleteItemSlot.count)
			{
				std::cout << "현재 가지고있는 수량보다 많은 개수의 아이템을 버릴 수 없습니다. 다시 입력해주세요." << std::endl;
				continue;
			}
			deleteItemCount = input;
			break;
		}
	}

	std::cout << "---------------------------------" << std::endl;
	std::cout << "선택한 아이템(들)을 버리시겠습니까 ? (이 선택은 되돌릴 수 없습니다)" << std::endl;
	std::cout << "(1) 예 (2) 아니요" << std::endl;
	std::cout << "---------------------------------" << std::endl;

	int switchInput;
	std::cin >> switchInput;

	switch (switchInput)
	{
	case 1:
		switch (playerInfo.TryRemoveItem(deleteItemSlot.item, deleteItemCount))
		{
		case InventoryRemoveItemState::Removed:
			{
				std::cout << saved_itemName << " 아이템을 " << deleteItemCount << "개 판매하였습니다. " << std::endl;

				int remainCount = playerInfo.GetInventoryItemCount(saved_itemId);
				if (remainCount > 0)
				{
					std::cout << "현재 인벤토리에 남은 해당 아이템의 총 개수: " << remainCount << std::endl;
				}
			}
			break;
		case InventoryRemoveItemState::NotFound:
			std::cout << "찾을 수 없는 아이템입니다. 이전으로 되돌아갑니다." << std::endl;
			break;

		case InventoryRemoveItemState::NotEnough:
			std::cout << "현재 가지고있는 수량보다 많은 개수의 아이템을 버릴 수 없습니다. 이전으로 되돌아갑니다." << std::endl;
			break;

		case InventoryRemoveItemState::Error:
			std::cout << "잘못된 값입니다. 이전으로 되돌아갑니다." << std::endl;
			break;
		}
		break;
	case 2:
		std::cout << "이전으로 되돌아갑니다." << std::endl;
		break;
	default:
		std::cout << "잘못된 값을 입력하셨습니다. 이전으로 되돌아갑니다." << std::endl;
		break;
	}
	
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


// MyRoom Helper
// -- Inventory & Stat
void EnterMoveInventoryItemState(PlayerInfoT& playerInfo, int inventoryIndex, int moveItemIndex)
{
	const InventorySlot& moveItemSlot = playerInfo.GetInventorySlot(inventoryIndex);

	int moveItemCount = 1;
	// 개수가 한 개를 초과하는 경우
	if (moveItemSlot.HasMutipleItems())
	{
		while (true)
		{
			std::cout << "---------------------------------" << std::endl;;
			std::cout << "현재 슬롯의 이동하려는 아이템의 총 개수가 " << moveItemSlot.count << "개 입니다" << std::endl;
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
			if (count > moveItemSlot.count)
			{
				std::cout << "현재 가지고있는 수량보다 많은 개수의 아이템을 이동시킬 수 없습니다. 다시 입력해주세요." << std::endl;
				continue;
			}
			moveItemCount = count;
			break;
		}
	}
	while (true)
	{
		// 전체 인벤토리 출력
		ShowInventory(playerInfo);

		std::cout << "---------------------------------" << std::endl;
		std::cout << "선택한 아이템을 몇 번으로 이동시키시겠습니까 ?" << std::endl;
		std::cout << "선택한 아이템의 번호 : " << moveItemIndex << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << ">";

		int newMoveIndex;
		std::cin >> newMoveIndex;

		std::cout << "---------------------------------" << std::endl;
		std::cout << "이전 위치 번호: " << moveItemIndex << std::endl;
		std::cout << "신규 위치 번호: " << newMoveIndex << std::endl;
		std::cout << "이동 시키시겠습니까 ?(이 선택은 되돌릴 수 없습니다)" << std::endl;
		std::cout << "(1) 예 (2) 아니요" << std::endl;
		std::cout << "---------------------------------" << std::endl;

		int switchInput;
		std::cin >> switchInput;

		// switch 예외
		switch (switchInput)
		{
		// 이동
		case 1:
			switch (playerInfo.TryMoveItem(moveItemIndex, newMoveIndex, moveItemCount))
			{
			case InventoryMoveItemState::EmptySlot:
				std::cout << "새로운 위치로 이동이 완료되었습니다. " << std::endl;
				std::cout << "이전 위치 번호: " << moveItemIndex << std::endl;
				std::cout << "신규 위치 번호: " << newMoveIndex << std::endl;
				break;
			
			case InventoryMoveItemState::Stacked:
				std::cout << "새로운 위치로 이동이 완료되었습니다. " << std::endl;
				std::cout << "이전 위치 번호: " << moveItemIndex << std::endl;
				std::cout << "신규 위치 번호: " << newMoveIndex << std::endl;
				std::cout << "해당 슬롯에 존재하는 아이템 개수: " << playerInfo.GetInventorySlotItemCount(newMoveIndex) << std::endl;
				break;

			case InventoryMoveItemState::Swapped:
				std::cout << "선택한 각 아이템의 위치가 변경되었습니다." << std::endl;
				std::cout << playerInfo.GetInventoryItemInfo(newMoveIndex).name << " 아이템의 새로운 위치 번호: " << moveItemIndex << std::endl;
				std::cout << playerInfo.GetInventoryItemInfo(moveItemIndex).name << " 아이템의 새로운 위치 번호: " << newMoveIndex << std::endl;
				break;
			case InventoryMoveItemState::SameSlot:
				std::cout << "동일한 위치로의 이동은 불가합니다. 다시 선택해주세요" << std::endl;
				break;
			case InventoryMoveItemState::OutOfRange:
				std::cout << "범위를 벗어난 번호입니다. 다시 선택해주세요" << std::endl;
				break;
			case InventoryMoveItemState::SwapPartial:
				std::cout << "분할 이동시 다른 아이템과 위치를 교체할 수 없습니다. 다시 선택해주세요" << std::endl;
				break;
			case InventoryMoveItemState::Error:
				std::cout << "잘못된 번호입니다" << std::endl;
				break;
			}
			break;
		// 돌아가기
		case 2:
			std::cout << "이전으로 돌아갑니다." << std::endl;
			return;
		}
	}
	
}
void EnterPlayerCurrentEquipmentState(PlayerInfoT& playerInfo)
{
	bool exitEquipState = false;
	while (!exitEquipState)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "현재 플레이어가 장착한 장비를 확인하는 공간입니다." << std::endl;
		std::cout << "기존 장비를 해제하거나 새로 장착할 수있고, 장비의 상세 정보를 확인할 수 있습니다." << std::endl;
		ShowCurrentEquipmentList(playerInfo);
		std::cout << "(1) 장비 해제하기 (2) 장비 장착하기 (3) 상세 정보 확인하기 (4) 돌아가기" << std::endl;
		std::cout << ">";
		// 장비 장착 해제
		// 장비별 상태 확인(굳이?) -> 텍스트로 스탯을 전부 그려줘야하는데 너무 불편하다. 장비 단일 상태

		int actionInput;
		std::cin >> actionInput;

		switch (actionInput)
		{
		// 장비 장착 해제
		case CHECK_EQUIPMENT_TRY_UNEQUIPARMOR:
			EnterUnEquipState(playerInfo); // Done
			break;

		// 장비 장착하기(교체 포함)
		case CHECK_EQUIPMENT_TRY_EQUIPARMOR:
			EnterEquipState(playerInfo); // Done
			break;

		// 현재 장착한 장비 상세 정보 확인하기
		case CHECK_EQUIPMENT_SHOWARMORINFO:
			EnterShowEquipState(playerInfo); // Done
			break;
		// 개인룸으로 돌아가기
		case 4:
			std::cout << "개인룸으로 돌아갑니다." << std::endl;
			exitEquipState = true;
			break;

		}
	}
}

void ShowCurrentEquipmentList(PlayerInfoT& playerInfo)
{
	std::cout << "---------------------------------" << std::endl;
	std::cout << "[PLAYER]" << std::endl;

	for (int slotIndex = 0; slotIndex < EQUIPMENT_LIST_COUNT; slotIndex++)
	{
		if (playerInfo.IsEquipmentSlotEmpty(slotIndex) == true)
			std::cout << "빈 슬롯" << std::endl;
		else
			// TODO : 어떤 타입인지(무기, 투구, 갑옷 등) 보여주도록 해야함. ItemInfo쪽 수정하면서 같이 수정할 것
			std::cout << "[" << slotIndex + 1 << "]" << "번" << playerInfo.GetEquipmentItemInfo(slotIndex).name << std::endl;
	}
	std::cout << "---------------------------------" << std::endl;
}

void EnterUnEquipState(PlayerInfoT& playerInfo)
{
	while (true)
	{
		// 장착중인 장비가 아무것도 없는 경우
		if (playerInfo.IsAllEquipmentSlotEmpty() == true)
		{
			std::cout << "현재 어떤 장비도 장착중이지않습니다" << std::endl;
			break;
		}

		std::cout << "장착 해제 할 장비 번호를 선택해주세요 !" << std::endl;
		int slotIndex;
		std::cin >> slotIndex;
		if (slotIndex < 1 || slotIndex > EQUIPMENT_LIST_COUNT)
		{
			std::cout << "잘못된 번호입니다. 다시 입력해주세요" << std::endl;
			continue;
		}

		if (playerInfo.IsEquipmentSlotEmpty(slotIndex - 1) == true)
		{
			std::cout << "해당 슬롯에는 장착중인 장비가 존재하지 않습니다 !" << std::endl;
			std::cout << "다른 슬롯을 선택하여주세요" << std::endl;
			continue;

		}
		//UnEquipArmor(playerInfo, index);
		if (playerInfo.TryUnEquip(slotIndex - 1) == false)
		{
			std::cout << "현재 인벤토리에 빈 슬롯이 없어 장비를 해제할 수 없습니다 !" << std::endl;
			std::cout << "먼저 인벤토리 자리를 확보해주세요" << std::endl;
			break;
		}
		std::cout << playerInfo.GetEquipmentItemInfo(slotIndex - 1).name << " 장비 해제를 완료하였습니다" << std::endl;
		break;
	}
}

int BuildEquipMap(const PlayerInfoT& playerInfo, int equipmap[])
{
	int count = 0;
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		if (playerInfo.IsEquipment(slotIndex) == true)
		{
			equipmap[count++] = slotIndex;
		}
	}
	return count;
}
// 장비인 경우만 필터링
void EnterEquipState(PlayerInfoT& playerInfo)
{
	while (true)
	{
		int equipMap[100] = {};
		int equipCount = BuildEquipMap(playerInfo, equipMap);

		// 현재 장비 리스트가 전부 뜸
		ShowCurrentEquipmentList(playerInfo);

		if (equipCount <= 0)
		{
			std::cout << "---------------------------------" << std::endl;
			std::cout << "현재 인벤토리가 장비가 존재하지 않습니다. " << std::endl;
			std::cout << "장비를 먼저 흭득해주세요. " << std::endl;
			std::cout << "---------------------------------" << std::endl;
			break;
		}

		std::cout << "---------------------------------" << std::endl;
		std::cout << "장비를 선택하여 정보를 확인하거나, 장착할 수 있습니다." << std::endl;
		std::cout << "장비 번호를 선택해주세요 !" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << ">";

		int equipIndex;
		std::cin >> equipIndex;

		// 사용자가 1부터 count(실제 화면에 뜬 마지막 번호) 사이를 골랐는지 검증
		if (equipIndex < 1 || equipIndex > equipCount)
		{
			std::cout << "잘못된 번호입니다. 다시 입력해주세요" << std::endl;
			continue;
		}

		// 인벤토리 실제 인덱스
		int inventoryIndex = equipMap[equipIndex - 1];

		// 이 상태에서 특정 아이템(장비)를 골라야함.
		// 상세 정보를 확인할껀지, 장착할껀지 ?
		std::cout << "---------------------------------" << std::endl;
		std::cout << "장비 번호를 선택하셨습니다. 어떻게 하시겠습니까 ?" << std::endl;
		std::cout << "(1) 상세 정보 확인 (2) 장착 하기 (3) 그만 두기" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << ">";

		int switchInput;
		std::cin >> switchInput;

		switch (switchInput)
		{
		case 1:
			// 장비 상세 정보만 확인하고 나옴.
			ShowInventoryItemInfo(playerInfo, inventoryIndex);
			break;
		case 2:
			// 장비를 착용하려고 시도.
			//EquipArmor(playerInfo, realIndex);
			if (playerInfo.TryEquip(inventoryIndex) == false)
			{
				std::cout << "장비가 존재하지 않습니다. 장비를 다시 확인해주세요" << std::endl;
				break;
			}
			std::cout << playerInfo.GetInventoryItemInfo(inventoryIndex).name << " 장비 장착을 완료하였습니다" << std::endl;
			break;
		case 3:
			std::cout << "처음으로 돌아갑니다. " << std::endl;
			break;
		}
	}
}
void ShowInventoryItemInfo(PlayerInfoT& playerInfo, int inventorySlot)
{
	const InventorySlot& itemSlot = playerInfo.GetInventorySlot(inventorySlot);

	// 장비가 아니라면(현재는 stackable이 검증 방식)
	if (itemSlot.item.stackable)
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
void ShowEquipmentInfo(PlayerInfoT& playerInfo, int slotIndex)
{
	const ItemInfo& item = playerInfo.GetEquipmentItemInfo(slotIndex);

	std::cout << "해당 장비의 상세 정보를 표시합니다" << std::endl << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << "NAME : " << item.name << std::endl;
	std::cout << "HP : " << item.hp << std::endl;
	std::cout << "ATT : " << item.att << std::endl;
	std::cout << "DEF : " << item.def << std::endl;
	std::cout << "---------------------------------" << std::endl;
}

// -- Equipment
void EnterShowEquipState(PlayerInfoT& playerInfo)
{
	if (playerInfo.IsAllEquipmentSlotEmpty() == true)
	{
		std::cout << "현재 착용중인 장비가 없습니다 !" << std::endl;
		std::cout << "먼저 장비를 착용해주세요. " << std::endl;
		return;
	}
	while (true)
	{
		ShowCurrentEquipmentList(playerInfo);

		std::cout << "확인 할 장비 번호를 선택해주세요 !" << std::endl;
		int slotIndex;
		std::cin >> slotIndex;

		// 장비 번호가 아니라면
		if (slotIndex < 1 || slotIndex > EQUIPMENT_LIST_COUNT)
		{
			std::cout << "잘못된 번호입니다. 다시 입력해주세요" << std::endl;
			continue;
		}
		if (playerInfo.IsEquipmentSlotEmpty(slotIndex - 1) == true)
		{
			std::cout << "해당 슬롯에는 장착중인 장비가 존재하지 않습니다 !" << std::endl;
			std::cout << "다른 슬롯을 선택하여주세요" << std::endl;
			continue;
		}

		ShowEquipmentInfo(playerInfo, slotIndex);
		break;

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

void ChangeItemPosition(ItemInfo* oldItem, ItemInfo* newItem)
{
	ItemInfo temp = *oldItem;
	*oldItem = *newItem;
	*newItem = temp;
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


#include "myRoomBranch.h"
#include "PlayerInfo.h"
#include "PlayerView.h"

#include <iostream>

// MyRoom Branch State
void EnterPlayerCurrentInventoryState(PlayerInfo& playerInfo)
{
	bool exitCheckInventoryState = false;
	while (!exitCheckInventoryState)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "현재 플레이어의 인벤토리를 확인 할 수 있습니다." << std::endl << std::endl;
		std::cout << "---------------------------------" << std::endl;

		// 실제 인벤토리 아이템 위치 매핑 변수
		int invMap[INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT] = {};
		int invCount = playerInfo.Inventory().BuildItemMap(invMap);
		if (invCount <= 0)
		{
			std::cout << "---------------------------------" << std::endl;
			std::cout << "현재 인벤토리에 아이템이 없습니다 ! " << std::endl;
			std::cout << "나중에 다시 방문해주세요. " << std::endl;
			std::cout << "---------------------------------" << std::endl;
			break;
		}

		PrintFilteringSlots(playerInfo, invMap, invCount);
		std::cout << "\n";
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
			std::cout << "---------------------------------" << std::endl;
			std::cout << "아이템을 선택하여 정보를 확인할 수 있습니다." << std::endl;
			std::cout << "아이템 번호를 선택해주세요 !" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int itemIndex;
			std::cin >> itemIndex;

			int inventoryIndex = itemIndex - 1;
			// Review
			// 인덱스를 슬롯으로 바꾸는 지점
			// nullptr 검사를 한다.
			const InventorySlot* slot = playerInfo.Inventory().GetOccupiedSlot(inventoryIndex);
			if (slot == nullptr)
			{
				std::cout << "잘못된 번호입니다." << std::endl;
				return;
			}

			std::cout << "---------------------------------" << std::endl;
			std::cout << "아이템 번호를 선택하셨습니다. 어떻게 하시겠습니까 ?" << std::endl;
			std::cout << "(1) 상세 정보 확인 (2) 아이템 위치 변경 (3) 아이템 버리기 (4) 아무것도 하지 않기" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int inventoryAction;
			std::cin >> inventoryAction;

			// Review
			// 넘겨줄떄는 참조로 넘겨준다. 위에서 이미 검증을 했으니까.
			// 구조의 가지는 알아야하는 범위를 줄이는대서 나온다.
			switch (static_cast<CHECK_INVENTORY_STATE>(inventoryAction))
			{
			// 상세 정보 확인
			case CHECK_INVENTORY_STATE::ShowItemInfo:
				PrintInventoryItemInfo(playerInfo, *slot);
				break;
			// 아이템 위치 변경
			case CHECK_INVENTORY_STATE::MoveItem: // Done
				EnterMoveInventoryItemState(playerInfo, *slot, itemIndex);
				break;
			// 아이템 버리기
			case CHECK_INVENTORY_STATE::DeleteItem: // Done
				EnterDeleteInventoryItemState(playerInfo, *slot);
				break;
				// 아무것도 하지 않기(되돌아가기)
			case CHECK_INVENTORY_STATE::Back:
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
void EnterPlayerCurrentEquipmentState(PlayerInfo& playerInfo)
{
	bool exitEquipState = false;
	while (!exitEquipState)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "현재 플레이어가 장착한 장비를 확인하는 공간입니다." << std::endl;
		std::cout << "기존 장비를 해제하거나 새로 장착할 수있고, 장비의 상세 정보를 확인할 수 있습니다." << std::endl;
		PrintCurrentEquipmentList(playerInfo);
		std::cout << "(1) 장비 해제하기 (2) 장비 장착하기 (3) 상세 정보 확인하기 (4) 돌아가기" << std::endl;
		std::cout << ">";
		// 장비 장착 해제
		// 장비별 상태 확인(굳이?) -> 텍스트로 스탯을 전부 그려줘야하는데 너무 불편하다. 장비 단일 상태

		int equipAction;
		std::cin >> equipAction;

		switch (static_cast<CHECK_EQUIPMENT_STATE>(equipAction))
		{
			// 장비 장착 해제
		case CHECK_EQUIPMENT_STATE::UnEquip:
			EnterUnEquipState(playerInfo); // Done
			break;

			// 장비 장착하기(교체 포함)
		case CHECK_EQUIPMENT_STATE::Equip:
			EnterEquipState(playerInfo); // Done
			break;

			// 현재 장착한 장비 상세 정보 확인하기
		case CHECK_EQUIPMENT_STATE::ShowEquipInfo:
			EnterShowEquipState(playerInfo); // Done
			break;
			// 개인룸으로 돌아가기
		case CHECK_EQUIPMENT_STATE::BackMyRoom:
			std::cout << "개인룸으로 돌아갑니다." << std::endl;
			exitEquipState = true;
			break;

		}
	}
}

// Helper Function

int BuildEquipMap(const PlayerInfo& playerInfo, int equipmap[])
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


// Action State
void EnterMoveInventoryItemState(PlayerInfo& playerInfo, const InventorySlot& slot, int moveIndex)
{
	int moveItemCount = 1;
	// 개수가 한 개를 초과하는 경우
	if (slot.HasMutipleItems())
	{
		while (true)
		{
			std::cout << "---------------------------------" << std::endl;;
			std::cout << "현재 슬롯의 이동하려는 아이템의 총 개수가 " << slot.count << "개 입니다" << std::endl;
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
			if (count > slot.count)
			{
				std::cout << "현재 가지고있는 수량보다 많은 개수의 아이템을 이동시킬 수 없습니다. 다시 입력해주세요." << std::endl;
				continue;
			}
			moveItemCount = count;
			break;
		}
	}

	// 전체 인벤토리 출력(빈 슬롯 포함해서)
	PrintInventory(playerInfo);

	std::cout << "---------------------------------" << std::endl;
	std::cout << "선택한 아이템을 몇 번으로 이동시키시겠습니까 ?" << std::endl;
	std::cout << "선택한 아이템의 번호 : " << moveIndex << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << ">";

	int newMoveIndex;
	std::cin >> newMoveIndex;

	// Review
	// 빈슬롯인 경우가 잘못된게 아니기에, GetSlot으로만 호출한다.
	const InventorySlot* newSlot = playerInfo.Inventory().GetSlot(newMoveIndex - 1);

	if (newSlot == nullptr)
	{
		std::cout << "잘못된 번호입니다." << std::endl;
		return;
	}

	std::cout << "---------------------------------" << std::endl;
	std::cout << "이전 위치 번호: " << moveIndex << std::endl;
	std::cout << "신규 위치 번호: " << newMoveIndex << std::endl;
	std::cout << "이동 시키시겠습니까 ?(이 선택은 되돌릴 수 없습니다)" << std::endl;
	std::cout << "(1) 예 (2) 아니요" << std::endl;
	std::cout << "---------------------------------" << std::endl;

	int switchInput;
	std::cin >> switchInput;

	const std::string oldName = slot.item.name;
	const std::string newName = (*newSlot).item.name;
	

	// switch 예외
	switch (switchInput)
	{
		// 이동
	case 1:
		switch (playerInfo.Inventory().TryMoveItem(moveIndex-1, newMoveIndex-1, moveItemCount))
		{
		case InventoryMoveItemState::EmptySlot:
			std::cout << "새로운 위치로 이동이 완료되었습니다. " << std::endl;
			std::cout << "이전 위치 번호: " << moveIndex << std::endl;
			std::cout << "신규 위치 번호: " << newMoveIndex << std::endl;
			break;

		case InventoryMoveItemState::Stacked:
			std::cout << "새로운 위치로 이동이 완료되었습니다. " << std::endl;
			std::cout << "이전 위치 번호: " << moveIndex << std::endl;
			std::cout << "신규 위치 번호: " << newMoveIndex << std::endl;
			std::cout << "해당 슬롯에 존재하는 아이템 개수: " << newSlot->count << std::endl;
			break;

		case InventoryMoveItemState::Swapped:
			std::cout << "선택한 각 아이템의 위치가 변경되었습니다." << std::endl;
			std::cout << oldName << " 아이템의 새로운 위치 번호: " << newMoveIndex << std::endl;
			std::cout << newName << " 아이템의 새로운 위치 번호: " << moveIndex << std::endl;
			break;
		case InventoryMoveItemState::NotEnough:
			std::cout << "개수가 충분하지 않습니다. " << std::endl;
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

void EnterDeleteInventoryItemState(PlayerInfo& playerInfo, const InventorySlot& slot)
{
	int deleteItemCount = 1;

	const std::string saved_itemName = slot.item.name;   // 복사
	const ITEM_NUMBER saved_itemId = slot.item.id;

	// 개수가 한 개를 초과하는 경우
	if (slot.HasMutipleItems())
	{
		while (true)
		{
			std::cout << "---------------------------------" << std::endl;;
			std::cout << "현재 슬롯에 있는 아이템의 총 개수가 " << slot.count << "개 입니다" << std::endl;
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
			else if (input > slot.count)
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
		switch (playerInfo.Inventory().TryRemoveItem(slot.item, deleteItemCount))
		{
		case InventoryRemoveItemState::Removed:
		{
			std::cout << saved_itemName << " 아이템을 " << deleteItemCount << "개 버렸습니다. " << std::endl;

			int remainCount = playerInfo.Inventory().GetItemCount(saved_itemId);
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
void EnterUnEquipState(PlayerInfo& playerInfo)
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

		// Review
		// 인벤토리 아이템이 아니라서 GetOcuppiedSlot으로 검증할 수 없다.
		// 위에서 검증한걸 믿는 방식으로 일단 가기로했음.
		if (slotIndex < 1 || slotIndex > EQUIPMENT_LIST_COUNT)
		{
			std::cout << "잘못된 번호입니다. 다시 입력해주세요" << std::endl;
			continue;
		}

		const std::string saved_itemName = playerInfo.GetEquipmentItemInfo(slotIndex - 1).name;

		switch(playerInfo.TryUnEquip(slotIndex - 1))
		{
		case UnEquipItemState::EmptySlot:
			std::cout << saved_itemName << " 장비 해제를 완료하였습니다" << std::endl;
			break;
		case UnEquipItemState::InventoryFull:
			std::cout << "현재 인벤토리가 가득차 장착 해제한 장비를 둘 공간이 없습니다 !" << std::endl;
			std::cout << "인벤토리를 먼저 비워주세요. " << std::endl;
			break;
		case UnEquipItemState::NotFound:
			std::cout << "해당 슬롯에는 장착중인 장비가 존재하지 않습니다 !" << std::endl;
			std::cout << "다른 슬롯을 선택하여주세요" << std::endl;
			continue;
		case UnEquipItemState::Error:
			std::cout << "오류가 발생하였습니다." << std::endl;
			break;
		}
		break;
	}
}
void EnterEquipState(PlayerInfo& playerInfo)
{
	while (true)
	{
		int equipMap[100] = {};
		int equipCount = BuildEquipMap(playerInfo, equipMap);

		// 현재 인벤토리내 장비 리스트가 전부 뜸
		PrintFilteringSlots(playerInfo, equipMap, equipCount);

		if (equipCount <= 0)
		{
			std::cout << "---------------------------------" << std::endl;
			std::cout << "현재 인벤토리가 장비가 존재하지 않습니다. " << std::endl;
			std::cout << "장비를 먼저 흭득해주세요. " << std::endl;
			std::cout << "---------------------------------" << std::endl;
			break;
		}

		std::cout << "\n";
		std::cout << "---------------------------------" << std::endl;
		std::cout << "장비를 선택하여 정보를 확인하거나, 장착할 수 있습니다." << std::endl;
		std::cout << "장비 번호를 선택해주세요 !" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << ">";

		int equipIndex;
		std::cin >> equipIndex;

		// 인벤토리 실제 인덱스
		int inventoryIndex = equipIndex - 1;

		const InventorySlot* slot = playerInfo.Inventory().GetOccupiedSlot(inventoryIndex);

		// 범위초과, 빈슬롯, 장비가 아닌 경우
		if (slot == nullptr || playerInfo.IsEquipment(inventoryIndex) == false)
		{
			std::cout << "잘못된 번호입니다. 다시 입력해주세요" << std::endl;
			continue;
		}

		const std::string saved_invName = (*slot).item.name;
		const std::string saved_equipName = playerInfo.GetEquipmentItemInfo(static_cast<int>((*slot).item.equipSlot)).name;

		// 이 상태에서 특정 아이템(장비)를 골라야함.
		// 상세 정보를 확인할껀지, 장착할껀지 ?
		std::cout << "---------------------------------" << std::endl;
		std::cout << "장비 번호를 선택하셨습니다. 어떻게 하시겠습니까 ?" << std::endl;
		std::cout << "(1) 상세 정보 확인 (2) 장착 하기 (3) 그만 두기" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << ">";

		int actionInput;
		std::cin >> actionInput;

		switch (actionInput)
		{
		case 1:
			// 장비 상세 정보만 확인하고 나옴.
			// 수정 해야함
			PrintInventoryItemInfo(playerInfo, *slot);
			break;
		case 2:
			switch(playerInfo.TryEquip(inventoryIndex))
			{
			case EquipItemState::EmptySlot:
				std::cout << saved_invName << " 장비 장착을 완료하였습니다" << std::endl;
				return;
			case EquipItemState::Swapped:
				std::cout << "기존에 있던 " << saved_equipName << " 장비와 교체하였습니다." << std::endl;
				std::cout << "교체된 장비: " << saved_invName << std::endl;
				return;
			case EquipItemState::NotFound:
				std::cout << "장비를 찾을 수 없습니다." << std::endl;
				return;
			case EquipItemState::Error:
				std::cout << "오류가 발생하였습니다." << std::endl;
				return;
			}
			break;
		case 3:
			std::cout << "처음으로 돌아갑니다. " << std::endl;
			return;
		}
	}
}

void EnterShowEquipState(PlayerInfo& playerInfo)
{
	if (playerInfo.IsAllEquipmentSlotEmpty() == true)
	{
		std::cout << "현재 착용중인 장비가 없습니다 !" << std::endl;
		std::cout << "먼저 장비를 착용해주세요. " << std::endl;
		return;
	}
	while (true)
	{
		PrintCurrentEquipmentList(playerInfo);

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

		PrintEquipmentListInfo(playerInfo, slotIndex - 1);
		break;

	}
}



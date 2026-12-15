#include "shopBranch.h"

#include "PlayerInfo.h"
#include "PlayerView.h"
#include "ItemInfo.h"

#include <iostream>

// Shop Branch
void EnterItemBuyingState(PlayerInfo& playerInfo)
{
	std::cout << "---------------------------------" << std::endl;
	std::cout << "원하는 아이템을 구매하여 인벤토리에 추가할 수 있습니다." << std::endl << std::endl;
	std::cout << "상점에서 구매 할 아이템을 선택해주세요. " << std::endl;
	std::cout << "---------------------------------" << std::endl;

	int itemMap[100] = {};
	int shopCount = BuildShopItemMap(itemMap);

	if (shopCount == 0)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "현재 상점에 판매 가능한 아이템이 없습니다 ! " << std::endl;
		std::cout << "나중에 다시 방문해주세요. " << std::endl;
		std::cout << "---------------------------------" << std::endl;
		return;
	}
	for (int i = 0; i < shopCount; i++)
	{
		// 상점 아이템 목록 전부 출력
		// 상점에 존재하는 애들만 보여주기
		std::cout << "[" << (i+1) << "] " << itemTable[itemMap[i]].name << std::endl;
	}
		
	std::cout << ">";
	int choiceIndex;
	std::cin >> choiceIndex;

	if (choiceIndex < 1 || choiceIndex > shopCount)
	{
		std::cout << "잘못된 번호입니다 ! " << std::endl;
		return;
	}

	// 현재 선택한 아이템의 인덱스
	int realIndex = itemMap[choiceIndex - 1];
	const ItemInfo& buyingItemInfo = itemTable[realIndex];
	int buyCount = 1;

	// 여러개를 구매할 수 있는 아이템이라면
	if (buyingItemInfo.stackable)
	{
		while (true)
		{
			std::cout << "---------------------------------" << std::endl;
			std::cout << "해당 아이템은 여러개 구매할 수 있습니다." << std::endl;
			std::cout << "해당 아이템의 가격은 : " << buyingItemInfo.price << "원 입니다" << std::endl;
			std::cout << "현재 보유한 플레이어의 돈은 : " << playerInfo.GetMoney()<< "원 입니다" << std::endl;
			std::cout << "총 몇 개를 구매하시겠습니까 ?" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int input;
			std::cin >> input;

			if (input <= 0)
			{
				std::cout << "잘못된 수량입니다. 다시 입력해주세요" << std::endl;
				continue;
			}

			buyCount = input;
			break;
		}
	}
	// 돈 보다 많이 구매한경우. 딱 맞춰 구매한건 제외 
	if (playerInfo.HasMoney(buyingItemInfo.price * buyCount) == false)
	{
		std::cout << "구매하려는 아이템 총 금액보다 현재 플레이어의 돈이 부족합니다." << std::endl;
		std::cout << "구매할 아이템의 단일 금액 : " << buyingItemInfo.price << "원" << std::endl;
		std::cout << "구매할 아이템의 개수 : " << buyCount << "개" << std::endl;
		std::cout << "구매할 아이템의 총 금액 : " << (buyingItemInfo.price * buyCount) << "원" << std::endl;
		std::cout << "현재 플레이어의 돈 : " << playerInfo.GetMoney() << "원" << std::endl;
		return;
	}

	// 아이템 개수
	std::cout << "---------------------------------" << std::endl;
	std::cout << "아이템 번호를 선택하셨습니다." << std::endl;
	std::cout << "현재 선택한 아이템의 가격은 : " << buyingItemInfo.price << "원 입니다." << std::endl;

	if (buyingItemInfo.stackable)
	{
		std::cout << "현재 선택한 아이템의 개수는 : " << buyCount << "개 입니다." << std::endl;
		std::cout << "구매 할 아이템의 총 금액은 : " << (buyingItemInfo.price * buyCount) << "원 입니다." << std::endl;
	}
	std::cout << "아이템을 구매하시겠습니까?(이 선택은 되돌릴 수 없습니다)" << std::endl;
	std::cout << "(1) 구매하기 (2) 취소하기" << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << ">";

	int switchInput;
	std::cin >> switchInput;

	switch (switchInput)
	{
	case 1:
		// 구매
		//BuyItemToShop(playerInfo, realIndex, buyCount);
		switch (playerInfo.BuyItemToShop(buyingItemInfo, buyCount))
		{
		case InventoryAddItemState::Stacked:
		case InventoryAddItemState::EmptySlot:
			std::cout << buyingItemInfo.name << " 아이템을 " << buyCount << "개" << "구매하였습니다" << std::endl;
			std::cout << "현재 인벤토리에 있는 해당 아이템의 총 개수 " << playerInfo.Inventory().GetInventoryItemCount(buyingItemInfo.id) << "개" << std::endl;
			break;
		case InventoryAddItemState::Full:
			std::cout << "인벤토리가 가득 차 아이템을 구매할 수 없습니다 !" << std::endl;
			std::cout << "상점으로 되돌아갑니다." << std::endl;
			break;
		}
		break;
	case 2:
		std::cout << "상점으로 되돌아갑니다." << std::endl;
		return;
	}
}
void EnterItemSellingState(PlayerInfo& playerInfo)
{
	int itemMap[100] = {};
	int invCount = playerInfo.Inventory().BuildInventoryItemMap(itemMap);

	if (invCount == 0)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "현재 인벤토리에 판매 가능한 아이템이 없습니다 ! " << std::endl;
		std::cout << "나중에 다시 방문해주세요. " << std::endl;
		std::cout << "---------------------------------" << std::endl;
		return;
	}

	std::cout << "---------------------------------" << std::endl;
	std::cout << "아이템을 판매하여 상점 주인에게 돈을 받을 수 있습니다." << std::endl << std::endl;
	std::cout << "인벤토리에서 판매 할 아이템을 선택하여주세요" << std::endl;
	std::cout << "---------------------------------" << std::endl;
	PrintFilteringSlots(playerInfo, itemMap, invCount);
	std::cout << ">";

	int slotIndex;
	while (true)
	{
		std::cin >> slotIndex;

		// 사용자가 1부터 count(실제 화면에 뜬 마지막 번호) 사이를 골랐는지 검증
		if (slotIndex < 1 || slotIndex > INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT)
		{
			std::cout << "잘못된 번호입니다. 다시 입력해주세요" << std::endl;
			continue;
		}
		break;
	}
	
	// 현재 선택한 아이템의 인덱스
	int inventoryIndex = slotIndex - 1;

	const InventorySlot& sellingItemSlot = playerInfo.GetInventorySlot(inventoryIndex);
	const std::string saved_itemName = sellingItemSlot.item.name;   // 복사
	const ITEM_NUMBER saved_itemId = sellingItemSlot.item.id;

	int sellCount = 1;
	// 한 개 초과인 경우
	if (sellingItemSlot.HasMutipleItems())
	{
		while (true)
		{
			std::cout << "---------------------------------" << std::endl;
			std::cout << "현재 존재하는 아이템이 한 개보다 많습니다. 몇 개를 판매하시겠습니까 ? " << std::endl;
			std::cout << "현재 선택한 아이템의 가격은 : " << sellingItemSlot.item.price << "원 입니다" << std::endl;
			std::cout << "현재 존재하는 해당 아이템의 총 개수는 : " << playerInfo.Inventory().GetInventoryItemCount(sellingItemSlot.item.id) << "개 입니다" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int input;
			std::cin >> input;

			// 입력한 아이템을 초과한다면
			if (input > playerInfo.Inventory().GetInventoryItemCount(sellingItemSlot.item.id))
			{
				std::cout << "현재 가진 전체 개수를 초과한 수량을 판매할 수 없습니다. 다시 선택해주세요." << std::endl;
				continue;
			}
			else if (input <= 0)
			{
				std::cout << "잘못된 수량입니다. 다시 선택해주세요" << std::endl;
				continue;
			}

			// 판매할 개수를 입력받는다.
			sellCount = input;
			break;
		}
	}

	// 아이템 개수
	std::cout << "---------------------------------" << std::endl;
	std::cout << "아이템 번호를 선택하셨습니다." << std::endl;
	std::cout << "현재 선택한 아이템의 가격은 : " << sellingItemSlot.item.price << "원 입니다" << std::endl;
	if (sellingItemSlot.item.stackable)
	{
		std::cout << "현재 존재하는 해당 아이템의 총 개수 : " << playerInfo.Inventory().GetInventoryItemCount(sellingItemSlot.item.id) << "개 중 " << sellCount << "개를 선택하셨습니다." << std::endl;
		std::cout << "판매할 아이템의 총 금액 : " << (sellingItemSlot.item.price * sellCount) << "원" << std::endl;
	}

	std::cout << "아이템을 판매하시겠습니까?(이 선택은 되돌릴 수 없습니다)" << std::endl;
	std::cout << "(1) 판매하기 (2) 취소하기" << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << ">";

	int switchInput;
	std::cin >> switchInput;

	switch (switchInput)
	{
	case 1:
		// 판매
		switch (playerInfo.SellItemToShop(sellingItemSlot.item, sellCount))
		{
		// 분할된 슬롯 아이템 포함 삭제
		case InventoryRemoveItemState::Removed:
			std::cout << saved_itemName << " 아이템을" << sellCount << "개 판매하였습니다." << std::endl;
			std::cout << "현재 인벤토리에 존재하는 해당 아이템 총 개수는 " << playerInfo.Inventory().GetInventoryItemCount(saved_itemId) << " 개 입니다. " << std::endl;
			break;
		// 아이템이 충분하지 않음
		case InventoryRemoveItemState::NotEnough:
			std::cout << "판매 할 아이템이 충분하지 않습니다 !" << std::endl;
			break;
		// 아이템을 찾을 수 없음
		case InventoryRemoveItemState::NotFound:
			std::cout << "아이템을 찾을 수 없습니다 !" << std::endl;
			break;
		case InventoryRemoveItemState::Error:
			std::cout << "오류가 발생하였습니다" << std::endl;
			break;
		}
		break;
	case 2:
		std::cout << "상점으로 되돌아갑니다." << std::endl;
		return;
	}
}


// Shop Helper
// 판매 가능한 아이템이 몇개인지 찾고, 실제 아이템 테이블에서의 인덱스를 ItemMap에 넣어줌
int BuildShopItemMap(int itemMap[])
{
	int count = 0;
	for (int i = 0; i < ITEM_TABLE_COUNT; i++)
	{
		// 판매 가능한 아이템인 경우
		if (itemTable[i].hasShop)
		{
			// 실제 아이템 테이블에서의 인덱스
			itemMap[count++] = i;
		}
	}
	return count;
}

#include "shopBranch.h"
#include <iostream>

// TODO

// Shop Branch
void EnterItemBuyingState(PlayerInfoT& playerInfo)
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

			// 돈 보다 많이 구매한경우. 딱 맞춰 구매한건 제외 
			if (playerInfo.HasMoney(buyingItemInfo.price * input) == false)
			{
				std::cout << "구매하려는 아이템 총 금액보다 현재 플레이어의 돈이 부족합니다. 다시 입력해주세요" << std::endl;
				std::cout << "구매할 아이템의 단일 금액 : " << buyingItemInfo.price << "원" << std::endl;
				std::cout << "구매할 아이템의 개수 : " <<  input << "개" << std::endl;
				std::cout << "구매할 아이템의 총 금액 : " << (buyingItemInfo.price * input) << "원" << std::endl;
				std::cout << "현재 플레이어의 돈 : " << playerInfo.GetMoney() << "원" << std::endl;
				continue;
			}

			buyCount = input;
			break;
		}
	}

	// 아이템 개수
	std::cout << "---------------------------------" << std::endl;
	std::cout << "아이템 번호를 선택하셨습니다." << std::endl;
	std::cout << "현재 선택한 아이템의 가격은 : " << buyingItemInfo.price << "원 입니다." << std::endl;

	if (buyingItemInfo.stackable)
	{
		std::cout << "구매할 아이템의 단일 금액 : " << buyingItemInfo.price << "원 입니다." << std::endl;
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
			std::cout << "현재 인벤토리에 있는 해당 아이템의 총 개수 " << playerInfo.GetInventoryItemCount(buyingItemInfo.id) << "개" << std::endl;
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

void EnterItemSellingState(PlayerInfoT& playerInfo)
{
	std::cout << "---------------------------------" << std::endl;
	std::cout << "아이템을 판매하여 상점 주인에게 돈을 받을 수 있습니다." << std::endl << std::endl;
	std::cout << "인벤토리에서 판매 할 아이템을 선택하여주세요" << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << ">";

	// 인벤토리 보여주기
	ShowInventory(playerInfo);

	int itemMap[100] = {};
	int invCount = playerInfo.BuildInventoryItemMap(itemMap);

	if (invCount == 0)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "현재 인벤토리에 판매 가능한 아이템이 없습니다 ! " << std::endl;
		std::cout << "나중에 다시 방문해주세요. " << std::endl;
		std::cout << "---------------------------------" << std::endl;
		return;
	}

	int slotIndex;
	std::cin >> slotIndex;

	// 현재 선택한 아이템의 인덱스
	int inventoryIndex = itemMap[slotIndex-1];

	const InventorySlot& sellingItemSlot = playerInfo.GetInventorySlot(inventoryIndex);
	const std::string saved_itemName = sellingItemSlot.item.name;   // 복사
	const int saved_itemId = sellingItemSlot.item.id;

	int sellCount = 1;
	// 한 개 초과인 경우
	if (sellingItemSlot.HasMutipleItems())
	{
		while (true)
		{
			std::cout << "---------------------------------" << std::endl;
			std::cout << "현재 존재하는 아이템이 한 개보다 많습니다. 몇 개를 판매하시겠습니까 ? " << std::endl;
			std::cout << "현재 선택한 아이템의 가격은 : " << sellingItemSlot.item.price << "원 입니다" << std::endl;
			std::cout << "현재 존재하는 해당 아이템의 총 개수는 : " << playerInfo.GetInventoryItemCount(sellingItemSlot.item.id) << "개 입니다" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int input;
			std::cin >> input;

			// 입력한 아이템을 초과한다면
			if (input > playerInfo.GetInventoryItemCount(sellingItemSlot.item.id))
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
		std::cout << "현재 존재하는 해당 아이템의 총 개수 : " << playerInfo.GetInventoryItemCount(sellingItemSlot.item.id) << "개 중 " << sellCount << "개를 선택하셨습니다." << std::endl;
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
		//SellItemToShop(playerInfo, realIndex, sellCount);
		switch (playerInfo.SellItemToShop(sellingItemSlot.item, sellCount))
		{
		// 분할된 슬롯 아이템 포함 삭제
		case InventoryRemoveItemState::Removed:
			std::cout << saved_itemName << " 아이템을" << sellCount << "개 판매하였습니다." << std::endl;
			std::cout << "현재 인벤토리에 존재하는 해당 아이템 총 개수는 " << playerInfo.GetInventoryItemCount(saved_itemId) << " 개 입니다. " << std::endl;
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
	case 2:
		std::cout << "상점으로 되돌아갑니다." << std::endl;
		return;
	}
}

// 플레이어의 인벤토리를 "출력"하는 부분이라 shopBranch에 있는게 맞다.
// playerInfo안에는 cout을 하지 않는다.
void ShowInventory(const PlayerInfoT& playerInfo)
{
	for (int slotIndex = 0; slotIndex < INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT; slotIndex++)
	{
		if(playerInfo.IsInventorySlotEmpty(slotIndex) == false)
			std::cout << "[" << (slotIndex + 1) << "] " << playerInfo.GetInventoryItemInfo(slotIndex).name << "\t";
		else
			std::cout << "[" << (slotIndex + 1) << "] " << "빈 슬롯" << "\t";

		if (((slotIndex + 1) % INVENTORY_COL_COUNT) == 0)
			std::cout << std::endl;
	}
}
// 판매 가능한 아이템이 몇개인지 찾고, 실제 아이템 테이블에서의 인덱스를 ItemMap에 넣어줌
int BuildShopItemMap(int itemMap[])
{
	int count = 0;
	// TODO : ItemTable 크기 const값으로
	for (int i = 0; i < (sizeof(itemTable) / sizeof(itemTable[0])); i++)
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


// Shop Helper
void BuyItemToShop(PlayerInfo* playerInfo, int realIndex, int buyCount)
{
	// 플레이어 인벤토리 순회
	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			// 이미 존재하는 아이템이고, 겹칠 수 있는 아이템이라면
			if (playerInfo->inventory[i][j].item.id == itemTable[realIndex].id && itemTable[realIndex].stackable)
			{
				// 구매한 아이템 개수가 여러개라면
				if (buyCount > 1)
				{
					playerInfo->money -= (itemTable[realIndex].price * buyCount);
					playerInfo->inventory[i][j].count += buyCount;
					return;
				}
				playerInfo->money -= itemTable[realIndex].price;
				playerInfo->inventory[i][j].count++;
				return;
			}
			// 이미 존재하는 아이템이 아니거나, 겹칠 수 없는 아이템인 경우에는 그냥 빈슬롯에 추가하면 됨.
			else if (playerInfo->inventory[i][j].item.id == -1)
			{
				// 구매한 개수가 여러개라면
				if (buyCount > 1)
				{
					playerInfo->money -= (itemTable[realIndex].price * buyCount);
					playerInfo->inventory[i][j].item = itemTable[realIndex];
					// 초기 수량은 1개라서 더하면 안됨.
					playerInfo->inventory[i][j].count = buyCount;
					return;
				}
				playerInfo->money -= itemTable[realIndex].price;
				playerInfo->inventory[i][j].item = itemTable[realIndex];
				return;
			}
		}
	}
}
void SellItemToShop(PlayerInfo* playerInfo, int realIndex, int sellCount)
{
	// 원본값 주소 받기
	ItemInfo* sellItem = &(playerInfo->inventory[realIndex / 10][realIndex % 10].item);

	// 아이템이 여러개인 경우
	if (sellCount > 0)
	{
		playerInfo->money += ((sellItem->price) * sellCount);

		// 판매 수량만큼 인벤토리 개수 제거
		playerInfo->inventory[realIndex / 10][realIndex % 10].count -= sellCount;

		// 만약 현재 수량이 1보다 작다면 아이템 삭제
		if (playerInfo->inventory[realIndex / 10][realIndex % 10].count < 1)
			CleanInventoryItem(sellItem);
		return;
	}

	// 플레이어 돈 증가
	playerInfo->money += sellItem->price;

	// 인벤토리 아이템 삭제(인벤토리에서 없어짐
	CleanInventoryItem(sellItem);
}
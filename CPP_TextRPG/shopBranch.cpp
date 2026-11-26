#include "shopBranch.h"
#include <iostream>


// Shop Branch
void EnterItemBuyingState(PlayerInfo* playerInfo)
{
	std::cout << "---------------------------------" << std::endl;
	std::cout << "원하는 아이템을 구매하여 인벤토리에 추가할 수 있습니다." << std::endl << std::endl;
	std::cout << "상점에서 구매 할 아이템을 선택해주세요. " << std::endl;
	std::cout << "---------------------------------" << std::endl;

	int itemMap[100] = {};
	int displayCount = 1;
	int count = 0;
	bool noneItem = true;
	for (int i = 0; i < (sizeof(itemTable) / sizeof(itemTable[0])); i++)
	{
		// 판매 가능한 아이템인 경우
		if (itemTable[i].hasShop)
		{
			if (noneItem)
				noneItem = false;

			std::cout << "[" << displayCount++ << "] " << itemTable[i].name << std::endl;
			// 실제 아이템 테이블에서의 인덱스
			itemMap[count++] = i;
		}
	}
	if (noneItem)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "현재 상점에 판매 가능한 아이템이 없습니다 ! " << std::endl;
		std::cout << "나중에 다시 방문해주세요. " << std::endl;
		std::cout << "---------------------------------" << std::endl;
		return;
	}
	std::cout << ">";
	int index;
	std::cin >> index;

	// 현재 선택한 아이템의 인덱스
	int realIndex = itemMap[index - 1];
	int buyCount = -1;

	// 여러개를 구매할 수 있는 아이템이라면
	if (itemTable[realIndex].stackable)
	{
		while (buyCount <= 0)
		{
			std::cout << "---------------------------------" << std::endl;
			std::cout << "해당 아이템은 여러개 구매할 수 있습니다." << std::endl;
			std::cout << "해당 아이템의 가격은 : " << itemTable[realIndex].price << "원 입니다" << std::endl;
			std::cout << "현재 보유한 플레이어의 돈은 : " << playerInfo->money << "원 입니다" << std::endl;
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
			if ((playerInfo->money - (itemTable[realIndex].price * input) < 0))
			{
				std::cout << "구매하려는 아이템 총 금액보다 현재 플레이어의 돈이 부족합니다. 다시 입력해주세요" << std::endl;
				std::cout << "구매할 아이템의 총 금액 : " << (itemTable[realIndex].price * input) << "원" << std::endl;
				std::cout << "현재 플레이어의 돈 : " << playerInfo->money << "원" << std::endl;
				continue;
			}

			buyCount = input;
		}
	}

	// 아이템 개수
	std::cout << "---------------------------------" << std::endl;
	std::cout << "아이템 번호를 선택하셨습니다." << std::endl;
	std::cout << "현재 선택한 아이템의 가격은 : " << itemTable[realIndex].price << "원 입니다." << std::endl;
	if (buyCount > 0)
	{
		std::cout << "현재 선택한 아이템의 개수는 : " << buyCount << "개 입니다." << std::endl;
		std::cout << "구매 할 아이템의 총 금액은 : " << (itemTable[realIndex].price * buyCount) << "원 입니다." << std::endl;
	}
	std::cout << "아이템을 구매하시겠습니까?(이 선택은 되돌릴 수 없습니다)" << std::endl;
	std::cout << "(1) 구매하기 (2) 취소하기" << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << ">";

	int input;
	std::cin >> input;

	switch (input)
	{
	case 1:
		// 구매
		BuyItemToShop(playerInfo, realIndex, buyCount);
		std::cout << "아이템을 구매하였습니다. 상점으로 되돌아갑니다." << std::endl;
		break;
	case 2:
		std::cout << "상점으로 되돌아갑니다." << std::endl;
		return;
	}
}
void EnterItemSellingState(PlayerInfo* playerInfo)
{
	std::cout << "---------------------------------" << std::endl;
	std::cout << "아이템을 판매하여 상점 주인에게 돈을 받을 수 있습니다." << std::endl << std::endl;
	std::cout << "인벤토리에서 판매 할 아이템을 선택하여주세요" << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << ">";

	int itemMap[100] = {};
	if (Boolean_TryShowInventoryItem(playerInfo, itemMap) == false)
		return;

	int index;
	std::cin >> index;

	// 현재 선택한 아이템의 인덱스
	int realIndex = itemMap[index];


	int sellCount = -1;
	// 한 개 초과인 경우
	if (playerInfo->inventory[realIndex / 10][realIndex % 10].count > 1)
	{
		while (sellCount <= 0)
		{
			std::cout << "---------------------------------" << std::endl;
			std::cout << "아이템이 한 개보다 많습니다. 몇 개를 판매하시겠습니까 ? " << std::endl;
			std::cout << "현재 선택한 아이템의 가격은 : " << playerInfo->inventory[realIndex / 10][realIndex % 10].item.price << "원 입니다" << std::endl;
			std::cout << "현재 보유한 해당 아이템의 총 개수는 : " << playerInfo->inventory[realIndex / 10][realIndex % 10].count << "개 입니다" << std::endl;
			std::cout << "---------------------------------" << std::endl;
			std::cout << ">";

			int input;
			std::cin >> input;

			// 입력한 아이템을 초과한다면
			if (input > playerInfo->inventory[realIndex / 10][realIndex % 10].count)
			{
				std::cout << "현재 가진 개수를 초과한 수량을 판매할 수 없습니다. 다시 선택해주세요." << std::endl;
				continue;
			}
			else if (input <= 0)
			{
				std::cout << "잘못된 수량입니다. 다시 선택해주세요" << std::endl;
				continue;
			}

			// 판매할 개수를 입력받는다.
			sellCount = input;
		}
	}

	// 아이템 개수
	std::cout << "---------------------------------" << std::endl;
	std::cout << "아이템 번호를 선택하셨습니다." << std::endl;
	std::cout << "현재 선택한 아이템의 가격은 : " << playerInfo->inventory[realIndex / 10][realIndex % 10].item.price << "원 입니다" << std::endl;
	if (sellCount > 0)
	{
		std::cout << "전체 개수 : " << playerInfo->inventory[realIndex / 10][realIndex % 10].count << "개 중 " << sellCount << "개를 선택하셨습니다." << std::endl;
		std::cout << "판매할 아이템의 총 금액 : " << (itemTable[realIndex].price * sellCount) << "원" << std::endl;
	}

	std::cout << "아이템을 판매하시겠습니까?(이 선택은 되돌릴 수 없습니다)" << std::endl;
	std::cout << "(1) 판매하기 (2) 취소하기" << std::endl;
	std::cout << "---------------------------------" << std::endl;
	std::cout << ">";

	int input;
	std::cin >> input;

	switch (input)
	{
	case 1:
		// 판매
		SellItemToShop(playerInfo, realIndex, sellCount);
		std::cout << "아이템을 판매하였습니다. 상점으로 되돌아갑니다." << std::endl;
		break;
	case 2:
		std::cout << "상점으로 되돌아갑니다." << std::endl;
		return;
	}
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
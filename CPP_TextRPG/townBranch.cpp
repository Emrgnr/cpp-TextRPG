#include "townBranch.h"

#include "fieldBranch.h"
#include "myRoomBranch.h"
#include "shopBranch.h"

#include "PlayerInfo.h"
#include "PlayerView.h"

#include <iostream>

// Town Branch
void EnterField(PlayerInfo& playerInfo)
{
	bool exitField = false;

	while (playerInfo.IsDead() == false && exitField == false)
	{
		std::cout << "---------------------------------" << std::endl;;
		std::cout << "필드에 입장했습니다!" << std::endl << std::endl;
		std::cout << "필드에서는 몬스터를 처치할 수 있습니다." << std::endl;
		std::cout << "---------------------------------" << std::endl;

		PrintStat(playerInfo);

		MonsterInfo monsterInfo = CreateMonster();
		std::cout << "---------------------------------" << std::endl;
		std::cout << monsterInfo.GetName() << " 몬스터가 나타났다 ! " << std::endl;
		std::cout << "Level : " << monsterInfo.GetLevel() << std::endl;
		std::cout << "Exp   : " << monsterInfo.GetRewardExp() << std::endl;
		std::cout << "HP    : " << monsterInfo.GetHp() << std::endl;
		std::cout << "ATT   : " << monsterInfo.GetAtt() << std::endl;
		std::cout << "DEF   : " << monsterInfo.GetDef() << std::endl;
		std::cout << "---------------------------------" << std::endl;

		std::cout << "(1) 전투 하기 (2) 몬스터 재탐색 (3) 광장으로 이동" << std::endl;
		std::cout << "> ";

		int fieldAction;
		std::cin >> fieldAction;

		switch (static_cast<FIELD_ACTION>(fieldAction))
		{
		case FIELD_ACTION::Fight:
			FightMonster(playerInfo, monsterInfo);
			break;

		case FIELD_ACTION::Search:
			std::cout << "몬스터를 재탐색 하는중입니다.." << std::endl;
			continue;

		case FIELD_ACTION::BackTown:
			std::cout << "광장으로 이동합니다 !" << std::endl;
			exitField = true;
			break;
		}
	}
}
void EnterMyRoom(PlayerInfo& playerInfo)
{
	bool exitMyRoom = false;
	while (!exitMyRoom)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "개인룸에 오신걸 환영합니다 !" << std::endl << std::endl;
		std::cout << "확인하고싶은 부분을 선택해주세요." << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "(1) 현재 장비 확인 (2) 인벤토리 확인 (3) 내 스탯 확인 (4) 광장 이동" << std::endl;
		std::cout << ">";

		int myRoomAction;
		std::cin >> myRoomAction;

		switch (static_cast<MYROOM_ACTION>(myRoomAction))
		{
		case MYROOM_ACTION::CheckEquipment:
			// 현재 장비를 확인한다.
			EnterPlayerCurrentEquipmentState(playerInfo);
			break;
		case MYROOM_ACTION::CheckInventory:
			// 현재 인벤토리 확인한다.
			EnterPlayerCurrentInventoryState(playerInfo);
			break;
		case MYROOM_ACTION::CheckPlayerStat:
			// 현재 플레이어의 스탯을 확인한다.
			PrintStat(playerInfo);
			break;
		case MYROOM_ACTION::BackTown:
			// 광장으로 이동한다.
			std::cout << "광장으로 이동합니다" << std::endl;
			exitMyRoom = true;
			break;
		default:
			std::cout << "잘못된 번호입니다. 다시 선택해주세요. " << std::endl;
			continue;
		}

	}
}

void EnterShop(PlayerInfo& playerInfo)
{
	bool exitShop = false;
	while (!exitShop)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "상점에 오신걸 환영합니다 !" << std::endl << std::endl;
		std::cout << "상점에서는 돈으로 아이템을 구매하거나, 아이템을 판매하여 돈을 얻을 수 있습니다. " << std::endl;
		std::cout << "현재 소유한 금액 : " << playerInfo.GetMoney() << "원" << std::endl;
		std::cout << "원하시는 행동을 선택해주세요" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "(1) 구매하기 (2) 판매하기 (3) 나가기" << std::endl;
		std::cout << ">";

		int shopAction;
		std::cin >> shopAction;

		switch (static_cast<SHOP_ACTION>(shopAction))
		{
		case SHOP_ACTION::Buy:
			// 구매하기
			EnterItemBuyingState(playerInfo);
			break;
		case SHOP_ACTION::Sell:
			// 판매하기
			EnterItemSellingState(playerInfo);
			break;
		case SHOP_ACTION::BackTown:
			std::cout << "광장으로 돌아갑니다." << std::endl;
			exitShop = true;
			break;
		}
	}
}


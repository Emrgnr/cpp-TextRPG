#include "mainBranch.h"
#include "townBranch.h"
#include "PlayerInfo.h"
#include "PlayerStat.h"
#include <iostream>

// Main Branch
void ChooseCharacter(PlayerInfo* playerInfo)
{
	while (playerInfo->IsMade() == false)
	{
		int playerType;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "환영합니다 ! 게임에 처음 입장하셨네요" << std::endl << std::endl;
		std::cout << "본인의 캐릭터를 생성해주세요 !" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "직업을 선택해주세요 ! " << std::endl << std::endl;
		std::cout << "(1) 기사 (2) 궁수 (3) 법사" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << ">";

		std::cin >> playerType;

		if (playerType < 1 || playerType > PLAYER_CLASS_COUNT)
		{
			std::cout << "잘못된 번호입니다. 다시 선택해주세요. " << std::endl << std::endl;
			continue;
		}
		GenerateCharacter(playerInfo, playerType);
	}
	std::cout << "---------------------------------" << std::endl;
	std::cout << "캐릭터 선택이 완료되었습니다 !" << std::endl << std::endl;
	std::cout << "로비로 자동 이동됩니다. " << std::endl;
	std::cout << "---------------------------------" << std::endl;
}
void GenerateCharacter(PlayerInfo* playerInfo, int playerType)
{
	int switchInput;
	// 참조로 받아서 복사 비용 없애기
	const CreatureStat& choicedPlayerStat = playerStatTableT[playerType - 1];

	while (playerInfo->IsMade() == false)
	{
		std::cout << "캐릭터 선택을 확정하시겠습니까 ?(확정 이후 중도 변경할 수 없습니다)" << std::endl << std::endl;
		std::cout << "---------------------------------"   << std::endl;
		std::cout << "유형 : "	<<	choicedPlayerStat.name << std::endl;
		std::cout << "체력 : "	<<	choicedPlayerStat.hp   << std::endl;
		std::cout << "공격력 : " <<	choicedPlayerStat.att  << std::endl;
		std::cout << "방어력 : " << choicedPlayerStat.def   << std::endl;
		std::cout << "---------------------------------"   << std::endl;
		std::cout << "(1) 확정하기 (2) 변경하기" << std::endl;
		std::cout << ">";

		std::cin >> switchInput;

		switch (switchInput)
		{
		case 1:
			// 동적 할당 단계라면 playerInfo가 nullptr에서 실제 값으로 채워지는 역사적인 순간
			*playerInfo = PlayerInfo(choicedPlayerStat);
			break;
		case 2:
			std::cout << "처음 상태로 되돌아갑니다." << std::endl << std::endl;
			return;
		default:
			std::cout << "잘못된 번호입니다. 다시 선택해주세요" << std::endl;
			continue;
		}
	}
}
void EnterTown(PlayerInfo& playerInfo)
{
	bool exitLobby = false;
	while (!exitLobby)
	{
		if (playerInfo.IsDead() == true)
		{
			playerInfo.HealHp(playerInfo.GetMaxHp());
			std::cout << "플레이어가 사망하여 플레이어의 체력이 회복되었습니다 ! " << std::endl;
		}

		std::cout << "---------------------------------" << std::endl;
		std::cout << "광장에 오신걸 환영합니다 !" << std::endl << std::endl;
		std::cout << "원하시는 행동을 선택해주세요." << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "(1) 필드 입장 (2) 개인룸 이동 (3) 상점 이동 (4) 로비로 이동" << std::endl;
		std::cout << ">";

		int switchInput;
		std::cin >> switchInput;

		switch (static_cast<TOWN_STATE>(switchInput))
		{
		case TOWN_STATE::EnterField:
			std::cout << "필드로 이동합니다." << std::endl;
			EnterField(playerInfo);
			break;
		case TOWN_STATE::EnterMyRoom:
			std::cout << "개인룸으로 이동합니다." << std::endl;
			EnterMyRoom(playerInfo);
			break;
		case TOWN_STATE::EnterShop:
			std::cout << "상점으로 이동합니다." << std::endl;
			EnterShop(playerInfo);
			break;
		case TOWN_STATE::EnterLobby:
			std::cout << "로비로 이동합니다." << std::endl;
			exitLobby = true;
			break;
		default:
			std::cout << "잘못된 번호입니다. 다시 선택해주세요. " << std::endl;
			continue;
		}
	}
}
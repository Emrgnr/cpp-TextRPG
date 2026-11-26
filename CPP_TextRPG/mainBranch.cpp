#include "mainBranch.h"
#include "townBranch.h"
#include <iostream>

// Main Branch
void ChooseCharacter(PlayerInfo* playerInfo)
{
	if (playerInfo->type != -1)
		playerInfo->type = -1;

	while (!playerInfo->isMade)
	{
		int input;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "환영합니다 ! 게임에 처음 입장하셨네요" << std::endl << std::endl;
		std::cout << "본인의 캐릭터를 생성해주세요 !" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "직업을 선택해주세요 ! " << std::endl << std::endl;
		std::cout << "(1) 기사 (2) 궁수 (3) 법사" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << ">";

		std::cin >> input;

		if (input >= 1 && input <= 3)
		{
			playerInfo->type = input;
			GenerateCharacter(playerInfo);
		}
		else
		{
			std::cout << "잘못된 번호입니다. 다시 선택해주세요. " << std::endl << std::endl;
			continue;
		}
	}
	std::cout << "---------------------------------" << std::endl;
	std::cout << "캐릭터 선택이 완료되었습니다 !" << std::endl << std::endl;
	std::cout << "로비로 자동 이동됩니다. " << std::endl;
	std::cout << "---------------------------------" << std::endl;
}
void GenerateCharacter(PlayerInfo* playerInfo)
{
	int playerType = playerInfo->type;

	int tempInput;
	while (!playerInfo->isMade)
	{
		// 플레이어 유형별 스탯 설정
		PlayerInfo tempInfo = playerStatTable[playerType - 1];

		std::cout << "캐릭터 선택을 확정하시겠습니까 ?(확정 이후 중도 변경할 수 없습니다)" << std::endl << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "유형 : " << tempInfo.name << std::endl;
		std::cout << "체력 : " << tempInfo.hp << std::endl;
		std::cout << "공격력 : " << tempInfo.att << std::endl;
		std::cout << "방어력 : " << tempInfo.def << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "(1) 확정하기 (2) 변경하기" << std::endl;
		std::cout << ">";

		std::cin >> tempInput;

		switch (tempInput)
		{
		case 1:
			// 임시 데이터를 원본 데이터로 복사
			*playerInfo = tempInfo;
			playerInfo->isMade = true;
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
void EnterTown(PlayerInfo* playerInfo)
{
	bool exitLobby = false;
	while (!exitLobby)
	{
		if (playerInfo != nullptr && playerInfo->isDead)
		{
			std::cout << "플레이어의 체력이 회복되었습니다 ! " << std::endl;
			playerInfo->hp = GetPlayerMaxHP(playerInfo);
			playerInfo->isDead = false;
		}

		std::cout << "---------------------------------" << std::endl;
		std::cout << "광장에 오신걸 환영합니다 !" << std::endl << std::endl;
		std::cout << "원하시는 행동을 선택해주세요." << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "(1) 필드 입장 (2) 개인룹 이동 (3) 상점 이동 (4) 로비로 이동" << std::endl;
		std::cout << ">";

		int input;
		std::cin >> input;

		switch (input)
		{
		case TOWN_STATE::TOWN_FIELD:
			std::cout << "필드로 이동합니다." << std::endl;
			EnterField(playerInfo);
			break;
		case TOWN_STATE::TOWN_MYROOM:
			std::cout << "개인룸으로 이동합니다." << std::endl;
			EnterMyRoom(playerInfo);
			break;
		case TOWN_STATE::TOWN_SHOP:
			std::cout << "상점으로 이동합니다." << std::endl;
			EnterShop(playerInfo);
			break;
		case TOWN_STATE::TOWN_LOBBY:
			std::cout << "로비로 이동합니다." << std::endl;
			exitLobby = true;
			break;
		default:
			std::cout << "잘못된 번호입니다. 다시 선택해주세요. " << std::endl;
			continue;
		}
	}
}
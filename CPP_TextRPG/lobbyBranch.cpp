#include "mainBranch.h"
#include "lobbyBranch.h"
#include "PlayerInfo.h"

#include <iostream>

static bool exitGame = false;

void GameStart()
{
	PlayerInfo playerInfo;
	int input;
	
	while (!exitGame)
	{
		std::cout << "---------------------------------" << std::endl;
		std::cout << "게임 로비에 오신걸 환영합니다 !" << std::endl << std::endl;
		std::cout << "원하시는 행동을 선택해주세요." << std::endl;
		std::cout << "---------------------------------" << std::endl;
		std::cout << "(1) 캐릭터 생성 (2) 광장 이동 (3) 게임 종료" << std::endl;
		std::cout << ">";

		// 문자 입력 시 무한 루프가 생김
		// 굳이 당장 고칠 필요는 없어보임
		std::cin >> input;

		switch (static_cast<LOBBY_STATE>(input))
		{
		case LOBBY_STATE::ChooseCharacter:
			if (playerInfo.IsMade() == true)
			{
				std::cout << "이미 생성된 캐릭터가 있습니다 !" << std::endl << std::endl;
				std::cout << "광장으로 이동해주세요. " << std::endl;
				break;
			}
			ChooseCharacter(&playerInfo);
			break;

		case LOBBY_STATE::EnterTown:
			if (playerInfo.IsMade() == false)
			{
				std::cout << "현재 생성된 캐릭터가 없습니다." << std::endl << std::endl;
				std::cout << "캐릭터를 먼저 생성해주세요." << std::endl;
				break;
			}
			EnterTown(playerInfo);
			break;
		case LOBBY_STATE::GameExit:
			std::cout << "게임을 종료합니다." << std::endl;
			exitGame = true;
			break;
		default:
			std::cout << "잘못된 번호입니다. 다시 선택해주세요" << std::endl;
			continue;
		}
	}
}
void GameExit()
{
	exitGame = true;
}





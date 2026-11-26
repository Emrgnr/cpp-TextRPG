#include "fieldBranch.h"
#include "ItemInfo.h"

#include <iostream>


// 링커는 무엇인가?
// 컴파일을 통해 cpp를 obj파일로 만들고 이 obj를 모아서 실행 파일을 만든다.
// cpp로는 다른 cpp를 아예 볼 수 없음. 즉 컴파일단계에서는 그냥 이런 애가 있는걸 정의해두는건 이런 애가 있다고 믿어도된다고 컴파일러에게 약속한거라서 그냥 넘어가는거고, 실제로 링크 단계에서 각 함수의 정의를 연결하게 됨.
// 이미 정의되어있습니다. -> 같은 이름의 정의가 2개가 있는 경우
// 확인할 수 없는 외부 기호 -> 정의가 어디에도 없음. 익명 namespace나 static으로 선언한 경우 밖에서 아예 못찾을떄 나오는 오류기도함.

// static을 쓰지 않고 그냥 대충 전역에 선언한다면?
// 만약 특정 cpp파일에서 전역으로 PlayerInfo player를 선언해뒀다면, 다른 파일에서 PlayerInfo player를 똑같이 선언하는 순간 컴파일 에러는 안나지만(컴파일은 다른 cpp 파일을 볼 수 없으니까) 링커단계에서 에러가 난다. 
// 이 떄문에 static이나 익명 namespace를 통해 감싸주면 다른곳에서도 저 이름을 전역에서 쓸 수 있고, 해당 파일에서도 쓸 수 있게된다.
// 참고로 링커는 이름을 기준으로 판별한다. 이 떄문에 이름 대충짓지 말라는 것도 있어보인다. 아무것도 안감싸고 전역으로 선언하면 다른곳에서 그 이름 자체를 못쓰기 떄문이다.

// static -> 이름을 다른곳에서 쓸 수 있음. 링커 에러 해결
// 익명 namespace -> 특정 블록내에 있는 모든걸 다른곳에서 못쓰게 함.(해당 파일에서만 유효. 수명은 전역과 동일)
// static int newInstance -> newInstance라는 이름 다른곳에서 사용 가능.(해당 파일에서만 유효하게 만들었으니까. 링커 에러가 안남)
// 고유한 ID. 전역으로 선언하되, 현재는 다른곳에서 안쓰고 이 파일에서만 쓰고있으니 static으로 감싼다.
static int newInstanceID = 0;

// Field Branch
void CreateMonster(MonsterInfo* monsterInfo)
{
	int monsterType = monsterInfo->type;
	monsterType = 1 + (rand() % 3);

	// 몬스터 유형별 스탯 설정
	*monsterInfo = monsterStatTable[monsterType - 1];

	std::cout << "---------------------------------" << std::endl;
	std::cout << monsterInfo->name << " 몬스터가 나타났다 ! " << std::endl;
	std::cout << "Level : " << monsterInfo->level << std::endl;
	std::cout << "Exp   : " << monsterInfo->exp << std::endl;
	std::cout << "HP    : " << monsterInfo->hp << std::endl;
	std::cout << "ATT   : " << monsterInfo->att << std::endl;
	std::cout << "DEF   : " << monsterInfo->def << std::endl;


}
void FightMonster(PlayerInfo* playerInfo, MonsterInfo* monsterInfo)
{
	short playerType = playerInfo->type;

	while (true)
	{
		std::cout << "몬스터 남은 체력 : " << monsterInfo->hp << std::endl;
		std::cout << "플레이어 남은 체력 : " << playerInfo->hp << std::endl;

		int playerDamage = (playerInfo->att - monsterInfo->def);

		if (playerDamage <= 0)
			playerDamage = 1;

		monsterInfo->hp -= playerDamage;


		// 몬스터가 죽은 경우
		if (monsterInfo->hp <= 0)
		{
			std::cout << "몬스터를 처치했습니다!" << std::endl;
			playerInfo->exp += monsterInfo->exp;

			// 드롭 아이템 확인
			TryLootDroppedItem(playerInfo, monsterInfo);

			// 레벨업 하는 경우
			while (playerInfo->exp >= GetCurrentPlayerMaxExpOfPlayeLevel(playerInfo))
			{

				// 현재 경험치에서 최대 경험치를 뺌.
				playerInfo->exp -= GetCurrentPlayerMaxExpOfPlayeLevel(playerInfo);
				CalculateLevelUpStat(playerInfo);
				std::cout << "---------------------------------" << std::endl;
				std::cout << "플레이어 레벨업 !" << std::endl << std::endl;
				std::cout << "기본 스탯이 강해졌습니다 ! " << std::endl;
				std::cout << "---------------------------------" << std::endl;
			}
			break;
		}
		int monsterDamage = (monsterInfo->att - playerInfo->def);
		if (monsterDamage <= 0)
			monsterDamage = 1;

		playerInfo->hp -= monsterDamage;

		if (playerInfo->hp <= 0)
		{
			// 죽었을 때의 패널티?
			// 경험치 감소, 레벨 감소 등

			std::cout << "플레이어는 사망했습니다. 광장으로 리스폰됩니다. " << std::endl << std::endl;
			playerInfo->isDead = true;
			break;
		}
	}
}
// Field Helper
void CalculateLevelUpStat(PlayerInfo* playerInfo)
{
	short playerType = playerInfo->type - 1;

	// 플레이어 레벨업(레벨업을 한 이후의 
	playerInfo->level += 1;

	// 체력을 최대치로 채우며 최대 체력도 증가
	playerInfo->hp = GetPlayerMaxHP(playerInfo);
	playerInfo->att += (int)(playerStatTable[playerType].att * 0.2f);
	playerInfo->def += (int)(playerStatTable[playerType].def * 0.2f);
}
void TryLootDroppedItem(PlayerInfo* playerInfo, MonsterInfo* monsterInfo)
{
	// 포인터 크기는 고정, 구조체 크기는 데이터 통쨰로
	// 몬스터 드롭 테이블에서 아이템 한개의 id를 뽑아온다.
	const int droppedItemId = GetMonsterDropItemId(monsterInfo);

	if (droppedItemId == -1) return;

	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			// 인벤토리에 드롭된 아이템이 이미 존재하고 드롭된 아이템이 스택이 가능한경우
			if (playerInfo->inventory[i][j].item.id == droppedItemId && CanStack(GetItemInfo(droppedItemId)) == true)
			{
				playerInfo->inventory[i][j].count += 1;

				std::cout << "---------------------------------" << std::endl;
				std::cout << playerInfo->inventory[i][j].item.name << " 아이템을 추가 흭득했다 !" << std::endl;
				std::cout << "현재 해당 아이템 개수 : " << playerInfo->inventory[i][j].count << "개" << std::endl;
				std::cout << "---------------------------------" << std::endl;

				return;
			}
			// 빈 슬롯인 경우
			else if (playerInfo->inventory[i][j].item.id == -1)
			{
				playerInfo->inventory[i][j].item = GetItemInfo(droppedItemId);
				// 스택이 불가능한 경우에만 고유한 ID 부여
				if (CanStack(playerInfo->inventory[i][j].item) == false)
					playerInfo->inventory[i][j].item.instanceId = newInstanceID++;

				playerInfo->inventory[i][j].count = 1;

				std::cout << "---------------------------------" << std::endl;
				std::cout << playerInfo->inventory[i][j].item.name << " 아이템을 흭득했다 !" << std::endl;
				std::cout << "---------------------------------" << std::endl;

				return;
			}
		}
	}
	// 다 돌았는데 빈 슬롯이 없는 경우
	std::cout << "빈 슬롯이 없어 장비를 추가할 수 없습니다 !" << std::endl;
}


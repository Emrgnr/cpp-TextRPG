#include "fieldBranch.h"

#include "ItemInfo.h"
#include "PlayerInfo.h"

#include <iostream>

// Field Branch
MonsterInfo CreateMonster()
{
	int monsterType = rand() % MONSTER_COUNT;
	return MonsterInfo(monsterStatTableT[monsterType]);
}
void FightMonster(PlayerInfo& playerInfo, MonsterInfo& monsterInfo)
{
	while (true)
	{
		std::cout << "몬스터 남은 체력 : " << monsterInfo.GetHp() << std::endl;
		std::cout << "플레이어 남은 체력 : " << playerInfo.GetHp()<< std::endl;

		int playerDamage = (playerInfo.GetAtt() - monsterInfo.GetDef());

		monsterInfo.TakeDamage(playerDamage);

		// 몬스터가 죽은 경우
		if (monsterInfo.IsDead() == true)
		{
			std::cout << "몬스터를 처치했습니다!" << std::endl;
			playerInfo.GainExp(monsterInfo.GetRewardExp());

			int levelUpCount = 0;
			while (playerInfo.CanLevelUp() == true)
			{
				playerInfo.LevelUp();
				levelUpCount++;
			}
			
			for(int i = 0; i < levelUpCount; i++)
			{
				// TODO : 얼마나 스탯 강화됐는지 레벨업 할때마다 보여주기
				std::cout << "---------------------------------" << std::endl;
				std::cout << "플레이어 레벨업 !" << std::endl << std::endl;
				std::cout << "기본 스탯이 강해졌습니다 ! " << std::endl;
				std::cout << "---------------------------------" << std::endl;
			}			
			// 드롭 아이템 확인
			TryLootDroppedItem(playerInfo, monsterInfo);
			break;
		}
		int monsterDamage = (monsterInfo.GetAtt() - playerInfo.GetDef());
		playerInfo.TakeDamage(monsterDamage);

		if (playerInfo.IsDead() == true)
		{
			// TODO : 죽었을 때의 패널티? 경험치 감소, 레벨 감소 등
			std::cout << "플레이어는 사망했습니다. 광장으로 리스폰됩니다. " << std::endl << std::endl;
			break;
		}
	}
}

// 규칙과 출력이 섞여있는 경우에는 어떻게 분할하는가 ?
// 함수가 하는 일을 결과로 돌려준다.
void TryLootDroppedItem(PlayerInfo& playerInfo, MonsterInfo& monsterInfo)
{
	// 몬스터 드롭 테이블에서 아이템 "한 개"의 id를 뽑아온다.
	const ITEM_NUMBER droppedItemId = monsterInfo.GetMonsterDropItemId();
	// 몬스터가 아무것도 드롭하지 않음.
	if (droppedItemId == ITEM_NUMBER::NONE) 
		return;

	// 참조로 받을 이유가 없다. 반환값이 값방식이고 비용은 동일. 참조로 쓰면 오히려 값이 아니라 주소로 받는다고 오해할 수 있음
	const ItemInfo info = GetItemInfo(droppedItemId);
	const std::string saved_itemName = info.name;

	// Review
	// 플레이어에서 인벤토리 반환 -> 인벤토리내 TryAddItem 함수 호출(인벤토리를 거치게 바뀜)
	switch (playerInfo.Inventory().TryAddItem(info, 1))
	{
	case InventoryAddItemState::Stacked:
		std::cout << saved_itemName << " 아이템을 흭득했다 !" << std::endl;
		std::cout << "현재 인벤토리 내부 해당 아이템 총 개수 : " << playerInfo.Inventory().GetInventoryItemCount(info.id) << "개" << std::endl;
		break;
	case InventoryAddItemState::EmptySlot:
		std::cout << "---------------------------------" << std::endl;
		std::cout << info.name << " 아이템을 흭득했다 !" << std::endl;
		std::cout << "---------------------------------" << std::endl;
		break;
	case InventoryAddItemState::Full:
		std::cout << "빈 슬롯이 없어 장비를 추가할 수 없습니다 !" << std::endl;
		break;
	}
}


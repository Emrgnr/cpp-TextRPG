#include "MonsterInfo.h"
#include <stdlib.h>

int GetMonsterDropItemId(const MonsterInfo* monsterInfo)
{
	// 드롭 테이블의 dropRate에는 확률이 들어가있다.
	int randomRate = 1 + (rand() % 100);

	// 확률 누적
	int accumulateRate = 0;

	// 드롭 테이블을 순회하기
	for (int i = 0; i < monsterInfo->dropCount; i++)
	{
		// 가중치 선택 방식
		{
			accumulateRate += monsterInfo->dropTable[i].dropRate;

			if (randomRate <= accumulateRate)
			{
				return monsterInfo->dropTable[i].itemId;
			}
		}
	}

	// 아무것도 없는 경우
	return -1;
}

int MonsterInfoT::TGetMonsterDropItemId() const
{
	// 드롭 테이블의 dropRate에는 확률이 들어가있다.
	int randomRate = 1 + (rand() % 100);

	// 확률 누적
	int accumulateRate = 0;

	// 드롭 테이블을 순회하기
	for (int i = 0; i < GetDropCount(); i++)
	{
		// 가중치 선택 방식
		{
			accumulateRate += _dropTable[i].dropRate;

			if (randomRate <= accumulateRate)
			{
				return _dropTable[i].dropRate;;
			}
		}
	}

	// 아무것도 없는 경우
	return -1;
}

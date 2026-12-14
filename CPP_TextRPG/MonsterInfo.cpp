#include "MonsterInfo.h"
#include <stdlib.h>


ITEM_NUMBER MonsterInfo::GetMonsterDropItemId() const
{
	// 드롭 테이블의 dropRate에는 확률이 들어가있다.
	int randomRate = 1 + (rand() % 100);

	// 확률 누적
	int accumulateRate = 0;
	int dropCount = GetDropCount();

	// 드롭 테이블을 순회하기
	for (int i = 0; i < dropCount; i++)
	{
		// 가중치 선택 방식
		{
			accumulateRate += _dropTable[i].dropRate;

			if (randomRate <= accumulateRate)
			{
				return _dropTable[i].itemId;
			}
		}
	}
	// 아무것도 없는 경우
	return ITEM_NUMBER::NONE;
}

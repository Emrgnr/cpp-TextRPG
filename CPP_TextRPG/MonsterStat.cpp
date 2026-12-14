#include "MonsterStat.h"
#include "ItemNumber.h"
#include "Type.h"

const MonsterStat monsterStatTableT[MONSTER_COUNT] =
{
	{
		{ "해골", static_cast<int>(MonsterType::SKELETON), 80, 15, 5 },
		50,
		{
			{ ITEM_NUMBER::LONG_SWORD, 15 },
			{ ITEM_NUMBER::GOOD_ARROW, 20 }
		}
	},
	{
		{ "슬라임", static_cast<int>(MonsterType::SLIME), 100, 10, 8 },
		80,
		{
			{ ITEM_NUMBER::BOTTOM_ITEM, 10 },
			{ ITEM_NUMBER::MID_ITEM, 5 },
		}
	},
	{
		{ "오크", static_cast<int>(MonsterType::ORC), 120, 11, 10 },
		110,
		{
			{ ITEM_NUMBER::BOTTOM_ITEM, 20 },
			{ ITEM_NUMBER::MID_ITEM, 15 },
			{ ITEM_NUMBER::HIGH_ITEM, 10 }
		}
	}
};
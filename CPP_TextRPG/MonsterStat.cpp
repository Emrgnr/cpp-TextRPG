#include "MonsterStat.h"
#include "ItemNumber.h"

const MonsterStat monsterStatTableT[MONSTER_COUNT] =
{
	{
		{ "해골", MonsterType::SKELETON, 80, 15, 5 },
		50,
		{
			{ WEAPON_NUMBER::LONG_SWORD, 15 },
			{ WEAPON_NUMBER::GOOD_ARROW, 20 }
		}
	},
	{
		{ "슬라임", MonsterType::SLIME, 100, 10, 8 },
		80,
		{
			{ ITEM_NUMBER::BOTTOM_ITEM, 10 },
			{ ITEM_NUMBER::MID_ITEM, 5 },
		}
	},
	{
		{ "오크", MonsterType::ORC, 120, 11, 10 },
		110,
		{
			{ ITEM_NUMBER::BOTTOM_ITEM, 20 },
			{ ITEM_NUMBER::MID_ITEM, 15 },
			{ ITEM_NUMBER::HIGH_ITEM, 10 }
		}
	}
};
#pragma once

enum class ITEM_TYPE
{
	None = -1,
	Item = 0,
	Equipment = 1
};

enum class EQUIP_SLOT
{
	None = -1,
	Weapon = 0,
	Helmet,
	Chest,
	Gauntlet,
	Leggings,
	Boots = 5
};

enum class PlayerType
{
	KNIGHT = 1,
	ARCHOR,
	MAGE
};
enum class MonsterType
{
	SKELETON = 1,
	SLIME,
	ORC
};

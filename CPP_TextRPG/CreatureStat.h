#pragma once

enum PlayerType
{
	KNIGHT = 1,
	ARCHOR,
	MAGE
};
enum MonsterType
{
	SKELETON = 1,
	SLIME,
	ORC
};

struct CreatureStat
{
	const char* name;
	int type;
	int hp;
	int att;
	int def;
};

#include "PlayerStat.h"

const CreatureStat playerStatTableT[PLAYER_CLASS_COUNT] =
{
	{ "기사",	PlayerType::KNIGHT, 150, 15, 10 },
	{ "아처",	PlayerType::ARCHOR, 120, 21,  7 },
	{ "마법사",	PlayerType::MAGE, 100, 25,  5 },
};
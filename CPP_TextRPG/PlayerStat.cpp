#include "PlayerStat.h"
#include "Type.h"

const CreatureStat playerStatTableT[PLAYER_CLASS_COUNT] =
{
	{ "기사",	static_cast<int>(PlayerType::KNIGHT), 150, 15, 10 },
	{ "아처",	static_cast<int>(PlayerType::ARCHOR), 120, 21,  7 },
	{ "마법사",	static_cast<int>(PlayerType::MAGE), 100, 25,  5 },
};
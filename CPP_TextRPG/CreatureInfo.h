#pragma once
#include "ItemInfo.h"

// 장신구나 다른 개념들 보류
struct CreatureInfo
{
	bool isDead = false;
	char name[16] = {};
	int exp = 0;
	int level = 1;
	int type = 0;
	int hp = 0;
	int att = 0;
	int def = 0;
};


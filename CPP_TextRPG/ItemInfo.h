#pragma once
#include "Type.h"

enum ITEM_NUMBER
{
	BOTTOM_ITEM = 0,
	MID_ITEM,
	HIGH_ITEM
};
enum WEAPON_NUMBER
{
	LONG_SWORD = 100,
	GOOD_ARROW,
	GOOD_WAND,
};
enum ARMOR_HELMET_NUMBER
{
	BOTTOM_HELMET = 200,
	MID_HELMET,
	HIGH_HELMET,
};
enum ARMOR_CHEST_NUMBER
{
	BOTTOM_CHEST = 300,
	MID_CHEST,
	HIGH_CHEST,
};
enum ARMOR_GAUNTLETS_NUMBER
{
	BOTTOM_GAUNTLETS = 400,
	MID_GAUNTLETS,
	HIGH_GAUNTLETS,
};
enum ARMOR_LEGGINGS_NUMBER
{
	BOTTOM_LEGGINGS = 500,
	MID_LEGGINGS,
	HIGH_LEGGINGS,
};
enum ARMOR_BOOTS_NUMBER
{
	BOTTOM_BOOTS = 600,
	MID_BOOTS,
	HIGH_BOOTS,
};

// Item의 기본 정보를 담고있는 구조체
struct ItemInfo
{
	char name[64] = {};
	int instanceId = -1;
	int id = -1;
	int price = 0;
	int type = -1;
	int att = 0;
	int hp = 0;
	int def = 0;
	bool stackable = true;
	bool hasShop = false;
};


// 아이템 테이블 
// 상점은 아이템 테이블의 이름을 전부 보여주는 기능
// 그중 선택하면 복사본을 플레이어 자리에 놓기
const ItemInfo itemTable[] =
{
	{ "물건1", -1, 0, 50, ITEM_TYPE::ITEM , 0, 0, 0, true, true },
	{ "물건2", -1, 1, 100, ITEM_TYPE::ITEM, 0, 0, 0, true, true },
	{ "물건3", -1, 2, 150, ITEM_TYPE::ITEM, 0, 0, 0, true, true },

	{ "장검", -1, WEAPON_NUMBER::LONG_SWORD, 100, ITEM_TYPE::WEAPON, 5, 0, 0, false, true },
	{ "좋은 활", -1, WEAPON_NUMBER::GOOD_ARROW, 100, ITEM_TYPE::WEAPON, 7, 0, 0, false, true },
	{ "좋은 지팡이", -1, WEAPON_NUMBER::GOOD_WAND, 100,ITEM_TYPE::WEAPON, 7, 0, 0, false, false },

	{ "헬멧 방어구", -1, ARMOR_HELMET_NUMBER::BOTTOM_HELMET, 100, ARMOR_TYPE::HELMET, 0, 10, 5, false, true },
	{ "갑옷 방어구", -1, ARMOR_CHEST_NUMBER::BOTTOM_CHEST, 100, ARMOR_TYPE::CHEST, 0, 15, 5, false, true },
	{ "팔목 방어구", -1, ARMOR_GAUNTLETS_NUMBER::BOTTOM_GAUNTLETS, 100, ARMOR_TYPE::GAUNTLETS, 0, 10, 5, false, true },
	{ "바지 방어구", -1, ARMOR_LEGGINGS_NUMBER::BOTTOM_LEGGINGS, 100, ARMOR_TYPE::LEGGINGS, 0, 15, 5, false, true },
	{ "신발 방어구", -1, ARMOR_BOOTS_NUMBER::BOTTOM_BOOTS, 100, ARMOR_TYPE::BOOTS, 0, 10, 5, false, true }
};


// Helper Function
ItemInfo GetItemInfo(int itemId);
bool CanStack(const ItemInfo& item);
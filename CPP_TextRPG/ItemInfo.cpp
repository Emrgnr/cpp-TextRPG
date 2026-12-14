#include <cstring>
#include "ItemInfo.h"
#include "Type.h"
#include "ItemNumber.h"

const ItemInfo itemTable[] =
{
	{ "물건1",		-1, ITEM_NUMBER::BOTTOM_ITEM, 50, ITEM_TYPE::Item, EQUIP_SLOT::None, 0, 0, 0, true, true },
	{ "물건2",		-1, ITEM_NUMBER::MID_ITEM, 100, ITEM_TYPE::Item, EQUIP_SLOT::None, 0, 0, 0, true, true },
	{ "물건3",		-1, ITEM_NUMBER::HIGH_ITEM, 150, ITEM_TYPE::Item, EQUIP_SLOT::None, 0, 0, 0, true, true },

	{ "장검",		-1, ITEM_NUMBER::LONG_SWORD, 100, ITEM_TYPE::Equipment, EQUIP_SLOT::Weapon, 5, 0, 0, false, true },
	{ "좋은 활",		-1,ITEM_NUMBER::GOOD_ARROW, 100, ITEM_TYPE::Equipment, EQUIP_SLOT::Weapon, 7, 0, 0, false, true },
	{ "좋은 지팡이",	-1, ITEM_NUMBER::GOOD_WAND, 100,ITEM_TYPE::Equipment, EQUIP_SLOT::Weapon, 7, 0, 0, false, false },

	{ "헬멧 방어구",	-1, ITEM_NUMBER::BOTTOM_HELMET, 100, ITEM_TYPE::Equipment, EQUIP_SLOT::Helmet, 0, 10, 5, false, true },
	{ "갑옷 방어구",	-1, ITEM_NUMBER::BOTTOM_CHEST, 100, ITEM_TYPE::Equipment, EQUIP_SLOT::Chest, 0, 15, 5, false, true },
	{ "팔목 방어구",	-1, ITEM_NUMBER::BOTTOM_GAUNTLETS, 100, ITEM_TYPE::Equipment, EQUIP_SLOT::Gauntlet, 0, 10, 5, false, true },
	{ "바지 방어구",	-1, ITEM_NUMBER::BOTTOM_LEGGINGS, 100, ITEM_TYPE::Equipment, EQUIP_SLOT::Leggings, 0, 15, 5, false, true },
	{ "신발 방어구",	-1, ITEM_NUMBER::BOTTOM_BOOTS, 100, ITEM_TYPE::Equipment, EQUIP_SLOT::Boots, 0, 10, 5, false, true }
};

const int ITEM_TABLE_COUNT = sizeof(itemTable) / sizeof(itemTable[0]);

// Helper Function
const ItemInfo GetItemInfo(const ITEM_NUMBER& itemId)
{
	for (int i = 0; i < ITEM_TABLE_COUNT; i++)
	{
		if (itemId == itemTable[i].id)
			return itemTable[i];
	}
	return ItemInfo();
}


ItemInfo::ItemInfo() : name(""), instanceId(-1), id(static_cast<ITEM_NUMBER>(-1)), price(0), type(ITEM_TYPE::None), equipSlot(EQUIP_SLOT::None), att(0), hp(0), def(0), stackable(true), hasShop(false)
{

}

ItemInfo::ItemInfo(const char* inName, int inInstanceId, ITEM_NUMBER inId, int inPrice, ITEM_TYPE inType, EQUIP_SLOT inEquipSlot, int inAtt, int inHp, int inDef, bool inStackable, bool inHasShop) : name(), instanceId(inInstanceId), id(inId), price(inPrice), type(inType), equipSlot(inEquipSlot), att(inAtt), hp(inHp), def(inDef), stackable(inStackable), hasShop(inHasShop)
{
	strcpy_s(name, sizeof(name), inName);
}
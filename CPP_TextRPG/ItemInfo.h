#pragma once
#include "Type.h"
#include "ItemNumber.h"

// Item의 기본 정보를 담고있는 구조체
struct ItemInfo
{
	ItemInfo();
	ItemInfo(const char* inName, int inInstanceId, ITEM_NUMBER inId, int inPrice, ITEM_TYPE inType, EQUIP_SLOT inEquipSlot, int inAtt, int inHp, int inDef, bool inStackable, bool inHasShop);

	char name[64];
	int instanceId;
	ITEM_NUMBER id;
	int price;
	ITEM_TYPE type;
	EQUIP_SLOT equipSlot;
	int att;
	int hp;
	int def;
	bool stackable;
	bool hasShop;
};

// 아이템 테이블 
extern const ItemInfo itemTable[];
extern const int ITEM_TABLE_COUNT; 

const ItemInfo GetItemInfo(const ITEM_NUMBER& itemId);
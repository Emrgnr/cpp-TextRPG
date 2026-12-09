#pragma once
#include "ItemInfo.h"

// playerInfo.h와의 순환 참조 문제로 인한 전방 선언
// PlayerInfo라는 타입이 존재한다라는 정보만 알면 되는 경우에 쓰임


// PlayerInfo의 멤버에 접근한다던지, 전체 정의가 필요한 경우에는 전방 선언으로 해결 안됨.
// 포인터는 가리키는 대상이 뭐든 크기가 같으니까, 대상을 몰라도 상관이 없다.
struct PlayerInfo;

// 인벤토리 슬롯 멤버.
struct InventorySlot
{
	ItemInfo item;
	int count = 0;

	bool HasMutipleItems() const { return item.stackable && count > 1; }
};

// 인벤토리 공용 함수
int TryShowInventoryItem(PlayerInfo* playerInfo, int  itemMap[100]);
void CleanInventoryItem(ItemInfo* item);
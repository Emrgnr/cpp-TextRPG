#pragma once
#include "ItemInfo.h"

enum class InventoryAddItemState
{
	Stacked,
	EmptySlot,
	Full,
	Error
};
enum class InventoryMoveItemState
{
	EmptySlot,
	Stacked,
	Swapped,
	NotEnough,
	OutOfRange,
	SameSlot,
	SwapPartial,
	Error
};
enum class InventoryRemoveItemState
{
	Removed,
	NotFound,
	NotEnough,
	Error
};


// - Review
// GetMaxSlotCount로 접근하도록 만들 예정
constexpr int INVENTORY_ROW_COUNT = 10;
constexpr int INVENTORY_COL_COUNT = 10;

// 인벤토리 슬롯 멤버.
struct InventorySlot
{
	ItemInfo item;
	int count = 0;

	bool HasMutipleItems() const { return item.stackable && count > 1; }
	bool IsEmpty() const { return item.id == ITEM_NUMBER::NONE; }
};

// - Review
// 플레이어쪽에서 인벤토리에 접근하는 정보들을 옮길 클래스
// 돈을 거쳐야 하는 부분들을 플레이어쪽에, 이외의 인벤토리 정보는 InventoryInfo 클래스로 이동
class InventoryInfo
{
public:
	// 아이템 추가, 삭제, 이동 등 인벤토리 검증 등
	// - Review
	// 아이템 추가 부분 이동 +  호출처 변경
	// 아이템 이동 부분 이동 + 호출처 변경
	// 아이템 삭제 부분 이동 + 호출처 변경
	InventoryAddItemState TryAddItem(const ItemInfo& item, int count = 1);
	InventoryRemoveItemState TryRemoveItem(const ItemInfo& item, int count = 1);
	InventoryMoveItemState TryMoveItem(int fromIndex, int toIndex, int count);
	// - Review
	// 슬롯 Empty 체크 함수 이동 + 호출처 변경
	// 아이템 슬롯 교체 함수 이동 + 내부에서만 호출
	// 아이템 카운트 확인 함수 이동 + 호출처 변경
	// 아이템 매칭 맵 생성 함수 이동 + 호출처 변경


	const int GetItemCount(ITEM_NUMBER itemId) const;
	int BuildItemMap(int itemMap[]) const;
	// - Review
	// 범위를 초과했는지, 빈슬롯인지를 조건으로 두고 Slot의 포인터를 반환한다.
	// 아이템이 실제로 존재하는지를 검증하는 용도이다
	const InventorySlot* GetOccupiedSlot(int index) const;

	// 범위를 초과했는지만 본다. 말 그대로 정상적인 "슬롯"을 가져오는지 확인하고 포인터를 반환한다.

	const InventorySlot* GetSlot(int index) const;
	bool IsValidIndex(int index) const;
private:
	bool SwapInventoryItemSlot(int fromIndex, int toIndex);


private:
	struct SlotResultForAdd
	{
		int slotIndex;
		InventoryAddItemState state;
	};
	SlotResultForAdd FindSlotResultForAdd(const ItemInfo& item, int addCount) const;

	struct RemoveEntry
	{
		RemoveEntry() : slotIndex(0), count(0) {}
		RemoveEntry(int inSlotIndex, int inCount) : slotIndex(inSlotIndex), count(inCount) {}

		int slotIndex;
		int count;
	};
	struct SlotResultForRemove
	{
		SlotResultForRemove() : state(InventoryRemoveItemState::Error), entries(), entryCount(0) {}

		InventoryRemoveItemState state;
		RemoveEntry entries[INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT];
		int entryCount;
	};
	SlotResultForRemove FindSlotResultForRemove(const ItemInfo& item, int removeCount) const;

private:
	InventorySlot& At(int index) { return _slots[index]; }
	const InventorySlot& At(int index) const { return _slots[index]; }

	InventorySlot _slots[INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT];
};
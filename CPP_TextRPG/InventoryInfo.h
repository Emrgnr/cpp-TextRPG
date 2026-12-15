#pragma once
#include "ItemInfo.h"

enum class InventoryAddItemState
{
	Stacked,
	EmptySlot,
	Full,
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
};

// - Review
// 플레이어쪽에서 인벤토리에 접근하는 정보들을 옮길 클래스
// 돈을 거쳐야 하는 부분들을 플레이어쪽에, 이외의 인벤토리 정보는 InventoryInfo 클래스로 이동
class InventoryInfo
{
public:
	// 아이템 추가, 삭제, 이동 등 인벤토리 검증 등
	// - Review
	// 아이템 추가 부분 이동

	InventoryAddItemState TryAddItem(const ItemInfo& item, int count = 1);

	// 임시 public

private:
	struct SlotResultForAdd
	{
		int slotIndex;
		InventoryAddItemState state;
	};
	SlotResultForAdd FindSlotResultForAdd(const ItemInfo& item, int addCount) const;

public:
	InventorySlot& At(int index) { return _slots[index]; }
	const InventorySlot& At(int index) const { return _slots[index]; }

	InventorySlot _slots[INVENTORY_ROW_COUNT * INVENTORY_COL_COUNT];
};
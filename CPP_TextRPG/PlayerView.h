#pragma once

class PlayerInfo;

void PrintInventory(const PlayerInfo& playerInfo);
void PrintFilteringSlots(const PlayerInfo& playerInfo, const int filterMap[], int count);
void PrintStat(const PlayerInfo& playerInfo);
void PrintInventoryItemInfo(PlayerInfo& playerInfo, int inventorySlot);
void PrintEquipmentListInfo(PlayerInfo& playerInfo, int equipIndex);
void PrintCurrentEquipmentList(PlayerInfo& PlayerInfo);
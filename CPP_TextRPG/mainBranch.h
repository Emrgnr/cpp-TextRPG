#pragma once
class PlayerInfo;

// Main Branch
// 대상이 존재하지 않을 수 있다 : 포인터
// 대상이 반드시 존재할 수 있다 : 참조

// 구조의 가치 : 읽을 떄 몰라도 되는 범위가 넒어지게 만든다

void ChooseCharacter(PlayerInfo* playerInfo);
void GenerateCharacter(PlayerInfo* playerInfo, int playType);
void EnterTown(PlayerInfo& playerInfo);

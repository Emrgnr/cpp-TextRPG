#pragma once

struct CreatureStat;

constexpr float HP_GROWTH_RATE = 0.3f;
constexpr float ATT_GROWTH_RATE = 0.2f;
constexpr float DEF_GROWTH_RATE = 0.2f;

class CreatureInfo
{
public: 
	CreatureInfo();
	CreatureInfo(const CreatureStat& stat);

public:
	// 함수 뒤에 const -> 내부에서 멤버 변수 변환 없음(멤버를 건들지 않는다)
	const char* GetName() const { return _name; }
	int GetLevel() const { return _level; }
	int GetMaxExp() const { return _level * 100; }
	int GetHp() const { return _hp; }
	// 현재 레벨/장비 스탯만큼의 최대 체력 가져오기
	int GetMaxHp() const { return _baseHp + (int)(_baseHp * HP_GROWTH_RATE * (_level - 1)) + _equipBonusHp; }
	int GetAtt() const { return _baseAtt + (int)(_baseAtt * ATT_GROWTH_RATE * (_level - 1)) + _equipBonusAtt; }
	int GetDef() const { return _baseDef + (int)(_baseDef * DEF_GROWTH_RATE * (_level - 1)) + _equipBonusDef; }
	bool IsDead() const { return _hp <= 0; }

public:
	void HealHp(int amount);
	void TakeDamage(int dmg);
	void LevelUp();



protected:
	// 몬스터도 장비를 착용하는 경우가 있을 수 있다.
	void ApplyEquipBonus(int hp, int att, int def, int sign);

private:
	char _name[16];
	int _baseHp;
	int _hp;
	int _equipBonusHp;
	int _baseAtt;
	int _att;
	int _equipBonusAtt;
	int _baseDef;
	int _def;
	int _equipBonusDef;
	int _level;
	int _type;

};


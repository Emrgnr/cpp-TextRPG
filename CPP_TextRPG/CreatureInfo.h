#pragma once
#include "CreatureStat.h"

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

constexpr float HP_GROWTH_RATE = 0.3f;
constexpr float ATT_GROWTH_RATE = 0.2f;
constexpr float DEF_GROWTH_RATE = 0.2f;

class CreatureInfoT
{
public: 
	CreatureInfoT() : _name(), _level(1), _type(0), _baseHp(0), _hp(0), _att(0), _def(0)
	{

	}
	CreatureInfoT(const CreatureStat& stat)
		: _name(), _level(1), _type(stat.type), _baseHp(stat.hp), _hp(stat.hp), _equipBonusHp(0), _baseAtt(stat.att), _att(stat.att), _equipBonusAtt(0), _baseDef(stat.def), _def(stat.def), _equipBonusDef(0)
	{
		strcpy_s(_name, stat.name);
	}

public:
	// 함수 뒤에 const -> 내부에서 멤버 변수 변환 없음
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
	void HealHp(int amount)
	{
		_hp += amount;
		int maxHp = GetMaxHp();
		if (_hp > maxHp)
			_hp = maxHp;
	}
	void TakeDamage(int dmg)
	{
		if (dmg <= 0)
			dmg = 1;

		_hp -= dmg;

		if (_hp < 0)
			_hp = 0;
	}
	void LevelUp()
	{ 
		_level += 1;
		_hp = GetMaxHp();
	}


protected:
	// 몬스터도 장비를 착용하는 경우가 있을 수 있다.
	void ApplyEquipBonus(int hp, int att, int def, int sign)
	{
		_equipBonusHp += sign * hp;
		_equipBonusAtt += sign * att;
		_equipBonusDef += sign * def;
	}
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


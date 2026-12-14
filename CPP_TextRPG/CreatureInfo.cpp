#include "CreatureInfo.h"
#include "CreatureStat.h"

#include <cstring>

CreatureInfo::CreatureInfo() : _name(), _level(1), _type(0), _baseHp(0), _hp(0), _equipBonusHp(0), _baseAtt(0), _att(0), _equipBonusAtt(0), _baseDef(0), _def(0), _equipBonusDef(0)
{

}

void CreatureInfo::HealHp(int amount)
{
	_hp += amount;
	int maxHp = GetMaxHp();
	if (_hp > maxHp)
		_hp = maxHp;
}
void CreatureInfo::TakeDamage(int dmg)
{
	if (dmg <= 0)
		dmg = 1;

	_hp -= dmg;

	if (_hp < 0)
		_hp = 0;
}
void CreatureInfo::LevelUp()
{
	_level += 1;
	_hp = GetMaxHp();
}
void CreatureInfo::ApplyEquipBonus(int hp, int att, int def, int sign)
{
	_equipBonusHp += sign * hp;
	_equipBonusAtt += sign * att;
	_equipBonusDef += sign * def;
}

CreatureInfo::CreatureInfo(const CreatureStat& stat) : _name(), _level(1), _type(stat.type), _baseHp(stat.hp), _hp(stat.hp), _equipBonusHp(0), _baseAtt(stat.att), _att(stat.att), _equipBonusAtt(0), _baseDef(stat.def), _def(stat.def), _equipBonusDef(0)
{
	strcpy_s(_name, sizeof(_name), stat.name);
}
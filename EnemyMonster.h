#pragma once
#include <SFML/graphics.hpp>

using namespace sf;

class EnemyMonster
{
private:

	Texture m_Texture;
	Sprite m_Sprite;

	String e_Monster_Name;
	int e_Monster_MaxHealth;
	int e_Monster_CurrentHealth;

	int e_ExperienceGiven;

	int e_Attack;
	int e_Defence;
	int e_SpAttack;
	int e_SpDefence;
	int e_Speed;

public:

	EnemyMonster();

	void enemyAttack();

};
#pragma once
#include <SFML/graphics.hpp>

using namespace sf;

class PlayersMonster
{
private:

	Texture m_Texture;
	Sprite m_Sprite;
	String p_Monster_Name;
	int p_MonsterLevel = 1;

	int p_Monster_MaxHealth = 30;
	int p_Monster_CurrentHealth;
	int p_ExperiencePointGained;
	int p_ExperienceThreshold = 20;

	int p_Attack = 10;
	int p_Defence = 10;
	int p_SpAttack = 10;
	int p_SpDefence = 10;
	int p_Speed = 15;

public:

	PlayersMonster();

	void PlayerAttack();

	void PlayerRun();
};
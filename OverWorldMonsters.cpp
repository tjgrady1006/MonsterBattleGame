#include "OverWorldMonsters.h"
#include "DataInput.h"
#include <ctime>
#include <random>

#pragma warning (disable:4996)

// Constructor
OverWorldMonsters::OverWorldMonsters(void)
{
	m_Spawned = false;

	m_SecondsSinceSpawn = 0.0f;
	m_SecondsSinceDeSpawn = 0.0f;
	m_SecondsToLive = 3.25f;
	m_SecondsToWait = 0.5f;

	m_Speed = 0.0f;

	m_pMonster = NULL;
	m_pStat = NULL;
}

// Initalizer Function
void OverWorldMonsters::Init(void)
{
	std::random_device randTypes;
	std::uniform_int_distribution<int> between(0, 4);
	int randomTypes = between(randTypes);

	int randomNumberOfTypes = randomTypes % GlobalGameData->GetTotalMonsterTypes();

	m_pMonster = GlobalGameData->GetMonsterDatafromMonsters(randomNumberOfTypes);

	if (m_pMonster)
	{
		m_pStat = m_pMonster->GetRandomStatFromMonster();

		if (m_pStat == NULL)
		{
			std::cout << "There is an error" << std::endl;
		}

		char filePath[MAXFILENAMELENGHT];

	std:strcpy(filePath, GlobalGameData->TexDir);
		std::strcat(filePath, m_pMonster->getTextureName());

		m_Texture.loadFromFile(filePath);
		m_Sprite.setTexture(m_Texture);
		m_Sprite.setScale(1.2, 1.2);
	}
}

void OverWorldMonsters::setGameArea(IntRect arena)
{
	// Sets a game arena in which the player & monsters can spawn
	m_Arena.left = arena.left + 50;
	m_Arena.width = arena.width - 50;
	m_Arena.top = arena.top + 50;
	m_Arena.height = arena.height - 50;

	spawn();
}

void OverWorldMonsters::spawn()
{
	// Spawns in a random location within the game arena
	std::random_device randX;
	std::uniform_int_distribution<int> distX(40, 1200);
	int randomX = distX(randX);

	std::random_device randY;
	std::uniform_int_distribution<int> distY(40, 730);
	int randomY = distY(randY);

	m_SecondsSinceSpawn = 0;
	m_Spawned = true;

	m_Sprite.setPosition(randomX, randomY);
}

FloatRect OverWorldMonsters::getPosition()
{
	return m_Sprite.getGlobalBounds();
}

Sprite OverWorldMonsters::getSprite()
{
	return m_Sprite;
}

bool OverWorldMonsters::isSpawned()
{
	return m_Spawned;
}

void OverWorldMonsters::update(float elapsedTime)
{
	if (m_Spawned)
	{
		m_SecondsSinceSpawn += elapsedTime;
	}
	else
	{
		m_SecondsSinceDeSpawn += elapsedTime;
	}

	// Hide a Monster
	if (m_SecondsSinceSpawn > m_SecondsToLive && m_Spawned)
	{
		// Remove the monster 
		m_Spawned = false;
		m_SecondsSinceDeSpawn = 0;
	}

	// Spawn a Monster
	if (m_SecondsSinceDeSpawn > m_SecondsToWait && !m_Spawned)
	{
		// Spawn a monster and reset the timer
		spawn();
	}
}

#pragma once
#include <SFML/graphics.hpp>
#include "DataInput.h"

using namespace sf;

extern GameData* GlobalGameData;

class OverWorldMonsters
{
private:

	// Variables for how long the monsters stay on + off screen
	const int START_WAIT_TIME = 3;
	const int START_SECONDS_TO_LIVE = 4;

	// Monster Position
	Vector2f m_Position;

	// Monster Sprite
	Sprite m_Sprite;

	// Monster Texture
	Texture m_Texture;

	// The game Arena
	IntRect m_Arena;

	// Handle spawning and disappearing
	bool m_Spawned;

	float m_SecondsSinceSpawn;
	float m_SecondsSinceDeSpawn;
	float m_SecondsToLive;
	float m_SecondsToWait;

	// How fast can it move
	float m_Speed;

	// Setters
	MonsterData* m_pMonster;
	StatData* m_pStat;

public:

	//CONSTRUCTOR
	OverWorldMonsters(void);

	// Initializer function
	void Init(void);

	// Playing area
	void setGameArea(IntRect arena);

	// Spawn a monster
	void spawn();

	// Return a rectangle that is the position in the world
	FloatRect getPosition();

	// Get a copy of the sprite
	Sprite getSprite();

	bool isSpawned();

	// Update the monster each frame
	void update(float elapsedTime);

	// Getters
	MonsterData* getMonster() const { return m_pMonster; }
	StatData* getStat() const { return m_pStat; }
};
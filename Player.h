#pragma once
#include <SFML/graphics.hpp>
#include "DataInput.h"

using namespace sf;

class Player
{
private:

	// Player Position
	Vector2f m_Position;

	// Player Texture
	Texture m_Texture;

	//Player Sprite
	Sprite m_Sprite;

	// Base Speed of the character
	float CharacterSpeed = 150.0f;

	// Booleans for movement
	bool m_UpPressed;
	bool m_DownPressed;
	bool m_LeftPressed;
	bool m_RightPressed;

	// Setters
	MonsterData* m_pMonster;
	StatData* m_pStat;

public:

	// CONSTRUCTOR
	Player(float startX, float startY);

	void Init(void);

	// Where is the player now
	FloatRect getPosition();

	// Get the current sprite
	Sprite getSprite();

	// Move the player
	void moveLeft();
	void moveRight();
	void moveUp();
	void moveDown();

	// Stop the player moving
	void stopLeft();
	void stopRight();
	void stopUp();
	void stopDown();

	// Screen Boundaries
	void leftEdge();
	void rightEdge();
	void topEdge();
	void bottomEdge();

	// Update function each frame
	void update(float speedMultiplier);

	// Getters
	MonsterData* getMonster() const { return m_pMonster; }
	StatData* getStat() const { return m_pStat; }
};


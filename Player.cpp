#include "Player.h"
#include <iostream>
#include "OverWorldMonsters.h"

// Constructor
Player::Player(float startX, float startY)
{
	// Start co-ordinates
	m_Position.x = startX;
	m_Position.y = startY;

	// Loading and applying the sprite texture
	m_Texture.loadFromFile("graphics/Front_Still.png");
	m_Sprite.setTexture(m_Texture);
	m_Sprite.setScale(0.55, 0.55);
	m_Sprite.setPosition(m_Position);
}

// Need this for collisions
FloatRect Player::getPosition()
{
	return m_Sprite.getGlobalBounds();
}

Sprite Player::getSprite()
{
	return m_Sprite;
}

#pragma region Movement Functions

void Player::moveLeft()
{
	m_LeftPressed = true;

	// Apply a different sprite for the direction the character is moving
	m_Texture.loadFromFile("graphics/Left_Walk.png");
	m_Sprite.setTexture(m_Texture);
	m_Sprite.setScale(0.6, 0.6);
	m_Sprite.setPosition(m_Position);
}

void Player::moveRight()
{
	m_RightPressed = true;

	// Apply a different sprite for the direction the character is moving
	m_Texture.loadFromFile("graphics/Right_Walk.png");
	m_Sprite.setTexture(m_Texture);
	m_Sprite.setScale(0.6, 0.6);
	m_Sprite.setPosition(m_Position);
}

void Player::moveUp()
{
	m_UpPressed = true;

	// Apply a different sprite for the direction the character is moving
	m_Texture.loadFromFile("graphics/Back_Walk_1.png");
	m_Sprite.setTexture(m_Texture);
	m_Sprite.setScale(0.6, 0.6);
	m_Sprite.setPosition(m_Position);
}

void Player::moveDown()
{
	m_DownPressed = true;

	// Apply a different sprite for the direction the character is moving
	m_Texture.loadFromFile("graphics/Front_Walk_1.png");
	m_Sprite.setTexture(m_Texture);
	m_Sprite.setScale(0.6, 0.6);
	m_Sprite.setPosition(m_Position);
}

void Player::stopLeft()
{
	m_LeftPressed = false;
}

void Player::stopRight()
{
	m_RightPressed = false;
}

void Player::stopUp()
{
	m_UpPressed = false;
}

void Player::stopDown()
{
	m_DownPressed = false;
}

#pragma endregion

#pragma region Boundaries

void Player::leftEdge()
{
	if (m_Position.x <= 5)
	{
		m_LeftPressed = false;
	}
}

void Player::rightEdge()
{
	if (m_Position.x >= 1175)
	{
		m_RightPressed = false;
	}
}

void Player::topEdge()
{
	if (m_Position.y <= 5)
	{
		m_UpPressed = false;
	}
}

void Player::bottomEdge()
{
	if (m_Position.y >= 700)
	{
		m_DownPressed = false;
	}
}

#pragma endregion


void Player::update(float speedMultiplier)
{
	// First if statments are to stop 
	// diagonal movement / quicker movement
	// by just calling the stop functions 
	if (m_UpPressed && m_RightPressed)
	{
		Player::stopRight();
		Player::stopUp();
	}
	if (m_UpPressed && m_LeftPressed)
	{
		Player::stopLeft();
		Player::stopUp();
	}
	if (m_DownPressed && m_RightPressed)
	{
		Player::stopRight();
		Player::stopDown();
	}
	if (m_DownPressed && m_LeftPressed)
	{
		Player::stopLeft();
		Player::stopDown();
	}

	// Regular Movement logic
	if (m_UpPressed)
	{
		m_Position.y -= CharacterSpeed * speedMultiplier;
	}
	if (m_DownPressed)
	{
		m_Position.y += CharacterSpeed * speedMultiplier;
	}
	if (m_LeftPressed)
	{
		m_Position.x -= CharacterSpeed * speedMultiplier;
	}
	if (m_RightPressed)
	{
		m_Position.x += CharacterSpeed * speedMultiplier;
	}

	// Update the sprite position
	m_Sprite.setPosition(m_Position);
}
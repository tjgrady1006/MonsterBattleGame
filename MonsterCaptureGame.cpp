#include <iostream>
#include <sstream>
#include <fstream>
#include <SFML/graphics.hpp>
#include "Player.h"
#include "OverWorldMonsters.h"
#include "DataInput.h"
#include "BattleSystem.h"
#include "GameStates.h"

using namespace sf;
using namespace std;

// Making GameData Global and accessable anywhere
GameData* GlobalGameData;

int main()
{
	// Create a Video Mode Object
	VideoMode vm(1240, 765);

	// Create a window to display the game ::Default (Can set the size) or ::Fullscreen
	RenderWindow renderWindow(vm, "Monster Capture Game", Style::Default);

	// Call and load the data & stats file
	GlobalGameData = new GameData();
	GlobalGameData->loadMonsters();
	GlobalGameData->loadStats();

	// A spawn window for the monsters to spawn within
	IntRect arena(30, 30, 1210, 735);

	// Start with the HOME state
	State state = State::HOME;

	// Clock object to track everything
	Clock clock;

	// How long has the PLAYING state been active
	Time gameTimeTotal;

#pragma region Textures

	// Create a texture to hold a graphic on the GPU
	Texture textureBackground;
	// Load a graphic into the texture
	textureBackground.loadFromFile("graphics/background.png");
	// Create a sprite
	Sprite spriteBackground;
	// Attach the texture to the sprite
	spriteBackground.setTexture(textureBackground);
	// Set the spriteBackground to cover the screen
	spriteBackground.setPosition(0, 0);

	// Create a texture object for a paused screen
	Texture pausedTexture;
	// Create a sprite that holds the paused screen
	Sprite pausedSprite;
	// Load the texture
	pausedTexture.loadFromFile("graphics/Paused.png");
	// Apply the texture
	pausedSprite.setTexture(pausedTexture);
	// Set the position of the pause sprite
	pausedSprite.setPosition(400, 300);

	// Create a texture object for the home screen
	Texture homeScreenTexture;
	// Create a sprite for the home screen
	Sprite homeScreenSprite;
	// Load the texture
	homeScreenTexture.loadFromFile("graphics/HomeScreen.png");
	// Set the texture
	homeScreenSprite.setTexture(homeScreenTexture);
	// Set the position of the home screen
	homeScreenSprite.setPosition(0, 0);

	// Create a texture object for the home screen
	Texture howToPlayScreenTexture;
	// Create a sprite for the home screen
	Sprite howToPlayScreenSprite;
	// Load the texture
	howToPlayScreenTexture.loadFromFile("graphics/How_To_Play.png");
	// Set the texture
	howToPlayScreenSprite.setTexture(howToPlayScreenTexture);
	// Set the position of the home screen
	howToPlayScreenSprite.setPosition(0, 0);

#pragma endregion

	// Create an instance of the player class, Location center of the screen
	Player player(1240 / 2, 765 / 2);

	// Create instances of the monsters
	OverWorldMonsters monster_1;
	OverWorldMonsters monster_2;
	OverWorldMonsters monster_3;

	// Calling the Initalizer function
	monster_1.Init();
	monster_2.Init();
	monster_3.Init();

	// Set the arena size for the monsters to spawn inside of
	monster_1.setGameArea(arena);
	monster_2.setGameArea(arena);
	monster_3.setGameArea(arena);


	//	************************   MAIN GAME LOOP   **************************************

	while (renderWindow.isOpen())
	{
		Event event;
		while (renderWindow.pollEvent(event))
		{
			if (event.type == Event::KeyPressed)
			{
				// Pause the game while playing
				if (event.key.code == Keyboard::P && state == State::PLAYING)
				{
					state = State::PAUSED;
				}

				// Restart the game after paused
				else if (event.key.code == Keyboard::P && state == State::PAUSED)
				{
					state = State::PLAYING;
					// restart the clock so there isnt a frame jump
					clock.restart();
				}

				if (Keyboard::isKeyPressed(Keyboard::Escape))
				{
					// Quits the game when Escape is pressed
					state = State::HOME;
				}

				/*
				*******************
				Handle Input
				*******************
				*/

#pragma region Inputs
				if (state == State::PLAYING)
				{
					// Handle the pressing and releasing of the WASD keys
					if (Keyboard::isKeyPressed(Keyboard::W))
					{
						player.moveUp();
					}
					else
					{
						player.stopUp();
					}

					if (Keyboard::isKeyPressed(Keyboard::S))
					{
						player.moveDown();
					}
					else
					{
						player.stopDown();
					}

					if (Keyboard::isKeyPressed(Keyboard::A))
					{
						player.moveLeft();
					}
					else
					{
						player.stopLeft();
					}

					if (Keyboard::isKeyPressed(Keyboard::D))
					{
						player.moveRight();
					}
					else
					{
						player.stopRight();
					}

					// Stop the player going over the game boundaries
					player.bottomEdge();
					player.topEdge();
					player.leftEdge();
					player.rightEdge();
				}

				if (event.key.code == Keyboard::Num5 && state == State::BATTLE)
				{
					state = State::PLAYING;
				}

#pragma endregion

#pragma region HomeInputs

				// Handle Home screen inputs
				if (state == State::HOME)
				{
					// Home screen press 1 to start playing
					if (event.key.code == Keyboard::Num1)
					{
						state = State::PLAYING;
					}

					if (event.key.code == Keyboard::Num2)
					{
						state = State::HOWTOPLAY;
					}
					if (event.key.code == Keyboard::Num3)
					{
						// Quits the game when Escape is pressed
						renderWindow.close();
					}
				}

				// Handle Home screen inputs
				if (state == State::HOWTOPLAY)
				{
					// Home screen press 1 to start playing
					if (event.key.code == Keyboard::Escape)
					{
						state = State::HOME;
					}
				}
#pragma endregion

			}

			/*
			*******************
			Update the frame
			*******************
			*/
			if (state == State::PLAYING)
			{
				// Update the delta time
				Time dt = clock.restart();

				// Update the total game time
				gameTimeTotal += dt;

				// Make a decimal fraction of 1 from the delta time
				float dtAsSeconds = dt.asSeconds();

				// Float to multiply the speed by.
				float speedMultiplier = 0.025f;

				// Update the player instance
				player.update(speedMultiplier);

				// Update the monster instances
				monster_1.update(dtAsSeconds);
				monster_2.update(dtAsSeconds);
				monster_3.update(dtAsSeconds);

				if (player.getPosition().intersects(monster_1.getPosition()) && monster_1.isSpawned())
				{
					// Removes the playing screen
					renderWindow.clear();
					// Enter the battle
					state = State::BATTLE;
				}
				if (player.getPosition().intersects(monster_2.getPosition()) && monster_2.isSpawned())
				{
					// Removes the playing screen
					renderWindow.clear();
					// Enter the battle
					state = State::BATTLE;
				}
				if (player.getPosition().intersects(monster_3.getPosition()) && monster_3.isSpawned())
				{
					// Removes the playing screen
					renderWindow.clear();
					// Enter the battle
					state = State::BATTLE;
				}
			}
		}
		/*
		********************
		Draw the Scene
		********************
		*/
		if (state == State::PLAYING)
		{
			renderWindow.clear();
			// Draw the objects
			renderWindow.draw(spriteBackground);
			renderWindow.draw(player.getSprite());

			// Draws the monsters
			if (monster_1.isSpawned())
			{
				renderWindow.draw(monster_1.getSprite());
			}

			if (monster_2.isSpawned())
			{
				renderWindow.draw(monster_2.getSprite());
			}

			if (monster_3.isSpawned())
			{
				renderWindow.draw(monster_3.getSprite());
			}
		}

		if (state == State::HOME)
		{
			// Removes the playing screen
			renderWindow.clear();
			// Draws the home screen
			renderWindow.draw(homeScreenSprite);
		}

		if (state == State::HOWTOPLAY)
		{
			// Removes the playing screen
			renderWindow.clear();
			// Draws the home screen
			renderWindow.draw(howToPlayScreenSprite);
		}

		if (state == State::PAUSED)
		{
			// Draws the paused message
			renderWindow.draw(pausedSprite);
		}

		if (state == State::BATTLE)
		{
			// Removes the playing screen
			renderWindow.clear();

			// Start battle system
			StartBattle startBattle(state);
		}

		// Displays the window
		renderWindow.display();
	}
	return 0;
}
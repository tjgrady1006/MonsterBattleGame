#include "BattleSystem.h"
#include <windows.h>
#include <random>


// Function gets called from the main to start a battle
StartBattle::StartBattle(State& gameState) : GameState(gameState)
{
	std::cout << " *******************************************   BATTLE HAS STARTED  ********************************************* " << std::endl;

	// Assigns the stats to the player and enemy monster
	StatData* playerMonster = GlobalGameData->GetMonsterDatafromMonsters(3)->GetCurrentStatArray();
	StatData* enemyMonster = GlobalGameData->GetRandomMonster()->GetCurrentStatArray();

	// Calculates if the player goes first by the speed stat
	playersTurn = playerMonster->getMonsterSpeed() >= enemyMonster->getMonsterSpeed();

	std::cout << " " << std::endl;

	// Print out of the player's stats and the enemy's stats
	std::cout << "			***************************  Player's Stats  ***************************  " << std::endl;
	std::cout << "Player's Level: " << playerMonster->getMonsterLevel() << std::endl;
	std::cout << "player's Current XP: " << playerMonster->getMonsterExp() << std::endl;
	std::cout << "Player's Health: " << playerMonster->getMonsterHealth() << std::endl;
	std::cout << "Player's Attack: " << playerMonster->getMonsterAttack() << std::endl;
	std::cout << "Player's Defence: " << playerMonster->getMonsterDefence() << std::endl;
	std::cout << "Player's SpAttack: " << playerMonster->getMonsterSpAttack() << std::endl;
	std::cout << "Player's SpDefence: " << playerMonster->getMonsterSpDefence() << std::endl;
	std::cout << "Player's Speed: " << playerMonster->getMonsterSpeed() << std::endl;

	std::cout << "			***************************  Enemy's Stats  *************************** " << std::endl;
	std::cout << "Enemy Type: " << enemyMonster->getMonsterID() << "  //   0 = Alien, 1 = Monkey, 2 = Cat, 3 = Player" << std::endl;  // ERROR -> Should be able to hit player
	std::cout << "Enemy XP: " << enemyMonster->getMonsterExp() << std::endl;
	std::cout << "Enemy Level: " << enemyMonster->getMonsterLevel() << std::endl;
	std::cout << "Enemy Health: " << enemyMonster->getMonsterHealth() << std::endl;
	std::cout << "Enemy Attack: " << enemyMonster->getMonsterAttack() << std::endl;
	std::cout << "Enemy Defence: " << enemyMonster->getMonsterDefence() << std::endl;
	std::cout << "Enemy SpAttack: " << enemyMonster->getMonsterSpAttack() << std::endl;
	std::cout << "Enemy SpDefence: " << enemyMonster->getMonsterSpDefence() << std::endl;
	std::cout << "Enemy Speed: " << enemyMonster->getMonsterSpeed() << std::endl;
	std::cout << " ****************************************************************************************************** " << std::endl;
	std::cout << " " << std::endl;

	// Calls the SelectMove Function
	SelectMove(*playerMonster, *enemyMonster);
}

void StartBattle::SelectMove(StatData& attacker, StatData& defender)
{
	// Select between Atk or SpAtk
	// Enemy needs to select a random value between 1-2 (1 = defenceStat, 2 = SpDefenceStat)
	// 
	// Calculate damage taking the selected move value away from the enemy's selected defence value
	// Subtract damage from enemy's monster HP
	// 
	// Check if enemy's monster has fainted:
	//  
	//		If monster has fainted -> give exp points 
	//					Check if players monster has gained enough points to level up
	//					Display 'Monster is now level ___'
	//						BattleWon()
	// 
	// 
	//		If monster has NOT fainted 
	// Change to opposite turn (defend turn)


	// Store some original stats so that they can be reset easier
	StatData OriginalPlayerStats = attacker;
	int OriginalHealth = attacker.getMonsterHealth();
	StatData OriginalEnemyStats = defender;
	int OriginalEnemyHealth = defender.getMonsterHealth();

	while (attacker.getMonsterHealth() > 0)
	{
		if (playersTurn)
		{

			//			************************************************
			//			*********** PLAYER IS NOW Attacker *************
			//			************************************************

			std::cout << "Player is now ATTACKING" << std::endl;
			std::cout << " " << std::endl;

			int playerMove;
			std::cout << "Defender Health: " << defender.getMonsterHealth() << std::endl;
			std::cout << " " << std::endl;
			std::cout << "Attacker Health: " << attacker.getMonsterHealth() << std::endl;
			std::cout << " " << std::endl;
			std::cout << (playersTurn ? "Select move type (1 = Attack | 2 = SpAttack): " : "Select move type (1 = Defend | 2 = SpDefend): ");
			std::cin >> playerMove;
			Sleep(1000);

			std::random_device randMove;
			std::uniform_int_distribution<int> in(1, 2);
			int randomMove = in(randMove);
			int enemyMove = randomMove; // Selects a defence move randomly

			int damage;

			std::cout << " >> Player's Move: " << playerMove << "  ||  " << " >> Enemy's Move: " << enemyMove << std::endl;
			std::cout << " " << std::endl;
			std::cout << " " << std::endl;
			Sleep(1000);

			// Error checking - making sure the input is correct
			if ((playerMove != 1) && (playerMove != 2))
			{
				std::cout << " " << std::endl;
				std::cout << " " << std::endl;
				std::cout << " **** ERROR **** " << std::endl;
				std::cout << " Please Enter press 1 or 2 " << std::endl;
				std::cout << " " << std::endl;
				std::cout << " " << std::endl;
			}

			// Check if the player and computer have chosen the same option
			else if (playerMove == 1 && enemyMove == 1)
			{
				damage = attacker.getMonsterAttack() - defender.getMonsterDefence();

				// Check incase the damage is a negative number
				if (damage <= 0)
				{
					damage = 0;
				}

				std::cout << "  ****  THE ATTACK DID " << damage << " DAMAGE!  ****  " << std::endl;
				std::cout << " " << std::endl;
				defender.setMonsterHealth(defender.getMonsterHealth() - damage);
				std::cout << ">> NEW Defender's Health: " << defender.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << ">> NEW Attacker's Health: " << attacker.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << "		NEW TURN	 " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " " << std::endl;
				Sleep(1000);

				if (defender.getMonsterHealth() <= 0)
				{
					// Reset the players health for the next battle
					attacker.setMonsterHealth(OriginalHealth);

					BattleWon(attacker, defender);

					defender.setMonsterHealth(OriginalEnemyHealth);

					// Increase the difficulty if the player wins a battle
					defender.getMonsterLevel()++;

					defender.getMonsterAttack() += 2;
					defender.getMonsterDefence() += 2;
					defender.getMonsterSpAttack() += 2;
					defender.getMonsterSpDefence() += 2;
					defender.getMonsterHealth() += 5;
					defender.getMonsterSpeed() += 1;

					break;
				}
			}

			else if (playerMove == 2 && enemyMove == 2)
			{
				damage = attacker.getMonsterSpAttack() - defender.getMonsterSpDefence();

				// Check incase the damage is a negative number
				if (damage <= 0)
				{
					damage = 0;
				}

				std::cout << "  ****  THE ATTACK DID " << damage << " DAMAGE!  ****  " << std::endl;
				std::cout << " " << std::endl;
				defender.setMonsterHealth(defender.getMonsterHealth() - damage);
				std::cout << ">> NEW Defender's Health: " << defender.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << ">> NEW Attacker's Health: " << attacker.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << "		NEW TURN	 " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " " << std::endl;
				Sleep(1000);

				if (defender.getMonsterHealth() <= 0)
				{
					// Reset the players health for the next battle
					attacker.setMonsterHealth(OriginalHealth);

					BattleWon(attacker, defender);

					defender.setMonsterHealth(OriginalEnemyHealth);

					// Increase the difficulty if the player wins a battle
					defender.getMonsterLevel()++;

					defender.getMonsterAttack() += 2;
					defender.getMonsterDefence() += 2;
					defender.getMonsterSpAttack() += 2;
					defender.getMonsterSpDefence() += 2;
					defender.getMonsterHealth() += 5;
					defender.getMonsterSpeed() += 1;

					break;
				}
			}

			// else if the player and computer have chosen a different options
			else if (playerMove == 1 && enemyMove != 1)
			{
				damage = attacker.getMonsterAttack();

				// Check incase the damage is a negative number
				if (damage <= 0)
				{
					damage = 0;
				}

				std::cout << "  ****  THE ATTACK DID " << damage << " DAMAGE!  **** " << std::endl;
				std::cout << " " << std::endl;
				defender.setMonsterHealth(defender.getMonsterHealth() - damage);
				std::cout << ">> NEW Defender's Health: " << defender.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << ">> NEW Attacker's Health: " << attacker.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << "		NEW TURN	 " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " " << std::endl;
				Sleep(1000);

				if (defender.getMonsterHealth() <= 0)
				{
					// Reset the players health for the next battle
					attacker.setMonsterHealth(OriginalHealth);

					BattleWon(attacker, defender);

					defender.setMonsterHealth(OriginalEnemyHealth);

					// Increase the difficulty if the player wins a battle
					defender.getMonsterLevel()++;

					defender.getMonsterAttack() += 2;
					defender.getMonsterDefence() += 2;
					defender.getMonsterSpAttack() += 2;
					defender.getMonsterSpDefence() += 2;
					defender.getMonsterHealth() += 5;
					defender.getMonsterSpeed() += 1;

					break;
				}
			}

			else if (playerMove == 2 && enemyMove != 2)
			{
				damage = attacker.getMonsterSpAttack();

				// Check incase the damage is a negative number
				if (damage <= 0)
				{
					damage = 0;
				}

				std::cout << "  ****  THE ATTACK DID " << damage << " DAMAGE!  **** " << std::endl;
				std::cout << " " << std::endl;
				defender.setMonsterHealth(defender.getMonsterHealth() - damage);
				std::cout << ">> NEW Defender's Health: " << defender.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << ">> NEW Attacker's Health: " << attacker.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << "		NEW TURN	 " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " " << std::endl;
				Sleep(1000);

				if (defender.getMonsterHealth() <= 0)
				{
					// Reset the players health for the next battle
					attacker.setMonsterHealth(OriginalHealth);

					BattleWon(attacker, defender);

					defender.setMonsterHealth(OriginalEnemyHealth);

					// Increase the difficulty if the player wins a battle
					defender.getMonsterLevel()++;

					defender.getMonsterAttack() += 2;
					defender.getMonsterDefence() += 2;
					defender.getMonsterSpAttack() += 2;
					defender.getMonsterSpDefence() += 2;
					defender.getMonsterHealth() += 5;
					defender.getMonsterSpeed() += 1;

					break;
				}
			}
		}
		//		************************************************
		//		*********** PLAYER IS NOW DEFENDER *************
		//		************************************************

		else
		{
			std::cout << "Player is now DEFENDING" << std::endl;
			std::cout << " " << std::endl;

			int playerMove;
			std::cout << "Defender Health: " << attacker.getMonsterHealth() << std::endl;
			std::cout << " " << std::endl;
			std::cout << "Attacker Health: " << defender.getMonsterHealth() << std::endl;
			std::cout << " " << std::endl;
			std::cout << (playersTurn ? "Select move type (1 = Attack | 2 = SpAttack): " : "Select move type (1 = Defend | 2 = SpDefend): ");
			std::cin >> playerMove;
			Sleep(1000);

			std::random_device randMove;
			std::uniform_int_distribution<int> in(1, 2);
			int randomMove = in(randMove);
			int enemyMove = randomMove; // Selects a defence move randomly

			int damage;

			std::cout << " >> Player's Move: " << playerMove << "  ||  " << " >> Enemy's Move: " << enemyMove << std::endl;
			std::cout << " " << std::endl;
			std::cout << " " << std::endl;
			Sleep(1000);

			// Error checking - making sure the input is correct
			if ((playerMove != 1) && (playerMove != 2))
			{
				std::cout << " " << std::endl;
				std::cout << " " << std::endl;
				std::cout << " **** ERROR **** " << std::endl;
				std::cout << " Please Enter press 1 or 2 " << std::endl;
				std::cout << " " << std::endl;
				std::cout << " " << std::endl;
			}

			// Check if the player and computer have chosen the same option
			else if (playerMove == 1 && enemyMove == 1)
			{
				damage = defender.getMonsterAttack() - attacker.getMonsterDefence();

				// Check incase the damage is a negative number
				if (damage <= 0)
				{
					damage = 0;
				}

				std::cout << "  ****  THE ATTACK DID " << damage << " DAMAGE!  ****  " << std::endl;
				std::cout << " " << std::endl;
				attacker.setMonsterHealth(attacker.getMonsterHealth() - damage);
				std::cout << ">> NEW Defender's Health: " << attacker.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << ">> NEW Attacker's Health: " << defender.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << "		NEW TURN	 " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " " << std::endl;
				Sleep(1000);

				if (attacker.getMonsterHealth() <= 0)
				{
					// Reset the players health for the next battle
					defender.setMonsterHealth(OriginalHealth);

					if (attacker.getMonsterHealth() <= 0)
					{
						Sleep(2000);
						std::cout << "Player Has Fainted" << std::endl;
						std::cout << " " << std::endl;
						Sleep(2000);
						std::cout << "Resetting Game" << std::endl;
						std::cout << " " << std::endl;
						std::cout << " " << std::endl;
						std::cout << " ************** " << std::endl;
						Sleep(1000);
						std::cout << " ************************ " << std::endl;
						Sleep(1000);
						std::cout << " ********************************************** " << std::endl;
						Sleep(2000);

						// Resets all the player stats if the player loses 
						attacker = OriginalPlayerStats;

						// Returns the game to the overworld playing state
						GameState = State::PLAYING;
					}
					break;
				}
			}

			else if (playerMove == 2 && enemyMove == 2)
			{
				damage = defender.getMonsterSpAttack() - attacker.getMonsterSpDefence();

				// Check incase the damage is a negative number
				if (damage <= 0)
				{
					damage = 0;
				}

				std::cout << "  ****  THE ATTACK DID " << damage << " DAMAGE!  ****  " << std::endl;
				std::cout << " " << std::endl;
				attacker.setMonsterHealth(attacker.getMonsterHealth() - damage);
				std::cout << ">> NEW Defender's Health: " << attacker.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << ">> NEW Attacker's Health: " << defender.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << "		NEW TURN	 " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " " << std::endl;
				Sleep(1000);

				if (attacker.getMonsterHealth() <= 0)
				{
					// Reset the players health for the next battle
					defender.setMonsterHealth(OriginalHealth);

					if (attacker.getMonsterHealth() <= 0)
					{
						Sleep(2000);
						std::cout << "Player Has Fainted" << std::endl;
						std::cout << " " << std::endl;
						Sleep(2000);
						std::cout << "Resetting Game" << std::endl;
						std::cout << " " << std::endl;
						std::cout << " " << std::endl;
						std::cout << " ************** " << std::endl;
						Sleep(1000);
						std::cout << " ************************ " << std::endl;
						Sleep(1000);
						std::cout << " ********************************************** " << std::endl;
						Sleep(2000);

						// Resets all the player stats if the player loses 
						attacker = OriginalPlayerStats;

						// Returns the game to the overworld playing state
						GameState = State::PLAYING;
					}
					break;
				}
			}

			// else if the player and computer have chosen a different options
			else if (playerMove == 1 && enemyMove != 1)
			{
				damage = defender.getMonsterSpAttack();

				// Check incase the damage is a negative number
				if (damage <= 0)
				{
					damage = 0;
				}

				std::cout << "  ****  THE ATTACK DID " << damage << " DAMAGE!  **** " << std::endl;
				std::cout << " " << std::endl;
				attacker.setMonsterHealth(attacker.getMonsterHealth() - damage);
				std::cout << ">> NEW Defender's Health: " << attacker.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << ">> NEW Attacker's Health: " << defender.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << "		NEW TURN	 " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " " << std::endl;
				Sleep(1000);

				if (attacker.getMonsterHealth() <= 0)
				{
					// Reset the players health for the next battle
					defender.setMonsterHealth(OriginalHealth);

					if (attacker.getMonsterHealth() <= 0)
					{
						Sleep(2000);
						std::cout << "Player Has Fainted" << std::endl;
						std::cout << " " << std::endl;
						Sleep(2000);
						std::cout << "Resetting Game" << std::endl;
						std::cout << " " << std::endl;
						std::cout << " " << std::endl;
						std::cout << " ************** " << std::endl;
						Sleep(1000);
						std::cout << " ************************ " << std::endl;
						Sleep(1000);
						std::cout << " ********************************************** " << std::endl;
						Sleep(2000);

						// Resets all the player stats if the player loses 
						attacker = OriginalPlayerStats;

						// Returns the game to the overworld playing state
						GameState = State::PLAYING;
					}
					break;
				}
			}

			else if (playerMove == 2 && enemyMove != 2)
			{
				damage = defender.getMonsterAttack();

				// Check incase the damage is a negative number
				if (damage <= 0)
				{
					damage = 0;
				}

				std::cout << "  ****  THE ATTACK DID " << damage << " DAMAGE!  **** " << std::endl;
				std::cout << " " << std::endl;
				attacker.setMonsterHealth(attacker.getMonsterHealth() - damage);
				std::cout << ">> NEW Defender's Health: " << attacker.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << ">> NEW Attacker's Health: " << defender.getMonsterHealth() << std::endl;
				std::cout << " " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << "		NEW TURN	 " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " **************************************** " << std::endl;
				std::cout << " " << std::endl;
				Sleep(1000);

				if (attacker.getMonsterHealth() <= 0)
				{
					// Reset the players health for the next battle
					defender.setMonsterHealth(OriginalHealth);

					if (attacker.getMonsterHealth() <= 0)
					{
						std::cout << " >>>  Player Has Fainted ! ! ! !" << std::endl;
						std::cout << " " << std::endl;
						Sleep(2000);
						std::cout << ">>>> Resetting Game" << std::endl;
						std::cout << " " << std::endl;
						std::cout << " " << std::endl;
						std::cout << " ************** " << std::endl;
						Sleep(1000);
						std::cout << " ************************ " << std::endl;
						Sleep(1000);
						std::cout << " ********************************************** " << std::endl;
						Sleep(2000);

						// Resets all the player stats if the player loses 
						attacker = OriginalPlayerStats;

						// Returns the game to the overworld playing state
						GameState = State::PLAYING;
					}
					break;
				}
			}
		}
		// Updates the defending monsters health
		defender.setMonsterHealth(defender.getMonsterHealth());

		playersTurn = !playersTurn;
	}
}

void StartBattle::BattleWon(StatData& playersMonster, StatData& enemy)
{
	// Store some original stats so that they can be reset easier
	int OriginalHealth = playersMonster.getMonsterHealth();

	std::cout << "Enemy Has Fainted" << std::endl;
	std::cout << " " << std::endl;
	std::cout << " ********************************************************************** " << std::endl;
	std::cout << " " << std::endl;
	std::cout << " ********************************************************************** " << std::endl;
	std::cout << " " << std::endl;
	std::cout << "XP Gained: " << enemy.getMonsterExp();
	std::cout << " " << std::endl;

	// Add the enemy monsters EXP to the players
	playersMonster.getMonsterExp() += enemy.getMonsterExp();
	std::cout << "       ||   >> Total XP: " << playersMonster.getMonsterExp() << "       ||   >> XP Needed: 30" << std::endl;
	std::cout << " " << std::endl;
	std::cout << " " << std::endl;

	// Reset the players health for the next battle
	playersMonster.setMonsterHealth(OriginalHealth);

	// Increase all stats if the player has levelled up
	if (playersMonster.getMonsterExp() >= xpRequired)
	{

		Sleep(1000);
		std::cout << ">>>  WAIT ! ! !" << std::endl;
		Sleep(1000);
		std::cout << ">>>>>>  CONGRATULATIONS, YOU HAVE LEVELLED UP !" << std::endl;
		std::cout << " " << std::endl;
		Sleep(2000);

		LevelUp(playersMonster, enemy);
	}
	GameState = State::PLAYING;
}

void StartBattle::LevelUp(StatData& playersMonster, StatData& enemy)
{
	StatData* playerMonster = GlobalGameData->GetMonsterDatafromMonsters(3)->GetCurrentStatArray();

	// Print out of the player's stats and the enemy's stats
	std::cout << "			***************************  Player's OLD Stats  ***************************  " << std::endl;
	std::cout << "			*************************** ***************************  " << std::endl;
	std::cout << "Player's Level: " << playerMonster->getMonsterLevel() << std::endl;
	std::cout << " " << std::endl;
	Sleep(2000);
	std::cout << "Player's Health: " << playerMonster->getMonsterHealth() << std::endl;
	std::cout << "Player's Attack: " << playerMonster->getMonsterAttack() << std::endl;
	std::cout << "Player's Defence: " << playerMonster->getMonsterDefence() << std::endl;
	std::cout << "Player's SpAttack: " << playerMonster->getMonsterSpAttack() << std::endl;
	std::cout << "Player's SpDefence: " << playerMonster->getMonsterSpDefence() << std::endl;
	std::cout << "Player's Speed: " << playerMonster->getMonsterSpeed() << std::endl;
	Sleep(2000);


	playersMonster.getMonsterAttack() += 3;
	playersMonster.getMonsterDefence() += 3;
	playersMonster.getMonsterSpAttack() += 3;
	playersMonster.getMonsterSpDefence() += 3;
	playersMonster.getMonsterHealth() += 4;
	playersMonster.getMonsterSpeed() += 1;

	playersMonster.getMonsterLevel()++;

	std::cout << "			***************************  Player's NEW Stats  ***************************  " << std::endl;
	std::cout << "			*************************** ***************************  " << std::endl;
	std::cout << "Player's Level: " << playerMonster->getMonsterLevel() << std::endl;
	std::cout << " " << std::endl;
	Sleep(2000);
	std::cout << "Player's Health: " << playerMonster->getMonsterHealth() << std::endl;
	std::cout << "Player's Attack: " << playerMonster->getMonsterAttack() << std::endl;
	std::cout << "Player's Defence: " << playerMonster->getMonsterDefence() << std::endl;
	std::cout << "Player's SpAttack: " << playerMonster->getMonsterSpAttack() << std::endl;
	std::cout << "Player's SpDefence: " << playerMonster->getMonsterSpDefence() << std::endl;
	std::cout << "Player's Speed: " << playerMonster->getMonsterSpeed() << std::endl;
	Sleep(3000);

	playerMonster->setMonsterExp(0);

	xpRequired += 30;
}
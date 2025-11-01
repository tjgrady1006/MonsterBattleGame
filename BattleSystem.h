#pragma once
#include <SFML/graphics.hpp>
#include <iostream>
#include "DataInput.h"
#include "OverWorldMonsters.h"
#include "GameStates.h"

class StartBattle
{
public:
	bool playersTurn = false;
	bool levelledUp = false;
	bool battleStarted = false;

	int xpRequired = 30;

	// Reference to the GameState
	State& GameState;

	// Constructor
	StartBattle(State& gameState);

	// Main battle system, taking in the stats of a attacker and defender.
	void SelectMove(StatData& playersMonster, StatData& enemy);
	void BattleWon(StatData& playersMonster, StatData& enemy);
	void LevelUp(StatData& playersMonster, StatData& enemy);
};
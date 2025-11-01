#pragma once
#include <SFML/graphics.hpp>
#include <iostream>

#define MAXFILENAMELENGHT 256
#define MAX_MONSTERS 16
#define MAX_STATS 16

/*
*	This class holds all the monster stats
*/
class StatData
{
private:
	bool MonsterInitialised = false;

	// variables for the text file	{ label, ID, level, exp, health, attack, defence, spAttack, spDefence, speed }
	int MonsterID;
	int MonsterLevel;
	int MonsterExp;
	int MonsterHealth;
	int MonsterAttack;
	int MonsterDefence;
	int MonsterSpAttack;
	int MonsterSpDefence;
	int MonsterSpeed;

public:

	// Set/get those variables
	void setMonsterStatInit(bool init);
	bool getMonsterStatInit(void);

	void setMonsterID(int IDVal);
	int& getMonsterID();

	void setMonsterLevel(int levelVal);
	int& getMonsterLevel();

	void setMonsterExp(int expVal);
	int& getMonsterExp();

	void setMonsterHealth(int healthVal);
	int& getMonsterHealth();

	void setMonsterAttack(int attackVal);
	int& getMonsterAttack();

	void setMonsterDefence(int defenceVal);
	int& getMonsterDefence();

	void setMonsterSpAttack(int spAttackVal);
	int& getMonsterSpAttack();

	void setMonsterSpDefence(int spDefenceVal);
	int& getMonsterSpDefence();

	void setMonsterSpeed(int speedVal);
	int& getMonsterSpeed();

};

/*
*	This class holds all the monster data
*/
class MonsterData
{
	// Monster Type
	// 0 = Alien, 1 = Monkey, 2 = Cat, 3 = Player
	int m_Monsters;
	int TotalMonsterStats;

	// Store the Monsters name from the txt file
	char MonsterName[MAXFILENAMELENGHT];

	// Store each stat in an array
	StatData statArray[MAX_STATS];

public:
	MonsterData(void)
	{
		TotalMonsterStats = 0;
	}

	// Store the texture name from the txt file
	char TextureName[MAXFILENAMELENGHT];

	void InitMonsterStatArray(void);
	void setCurrentMonster(int type);
	void setMonsterName(const char* Name);
	void setTextureName(const char* Name);

	int getMonsters();

	char* getTextureName();

	StatData* GetCurrentStatArray();
	StatData* GetRandomStatFromMonster(void);

	void IncrementTotalMonsterStats(void);
	int GetTotalMonsterStats(void);
};

/*
*	This class holds all the game stats
*   and functions for the game reading the text files
*/
class GameData
{
private:
	int TotalMonsters;
	int TotalTypes;
	int TotalStats;

	MonsterData MonsterArray[MAX_MONSTERS];

public:
	char TexDir[MAXFILENAMELENGHT];

	GameData(void);

	void ParserMonsterFile(std::string filename);
	void ParserStatFile(std::string filename);

	void loadMonsters();
	void loadStats();

	void SetTotalMonsters(int total);
	int GetTotalMonsters(void);

	void SetTotalMonsterTypes(int total);
	int GetTotalMonsterTypes(void);

	MonsterData* GetMonsterDatafromMonsters(int type);
	MonsterData* GetRandomMonster();
};
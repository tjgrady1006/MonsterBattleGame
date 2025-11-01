#include <iostream>
#include <fstream>
#include <list>
#include <random>
#include "DataInput.h"
#include "OverWorldMonsters.h"

#pragma warning (disable:4996)

#pragma region EnemyStatData

#pragma region Set/Get Stats

void StatData::setMonsterStatInit(bool init)
{
    MonsterInitialised = init;
}

bool StatData::getMonsterStatInit(void)
{
    return MonsterInitialised;
}

void StatData::setMonsterID(int IDVal)
{
    MonsterID = IDVal;
}

int& StatData::getMonsterID()
{
    return MonsterID;
}

void StatData::setMonsterLevel(int levelVal)
{
    MonsterLevel = levelVal;
}

int& StatData::getMonsterLevel()
{
    return MonsterLevel;
}

void StatData::setMonsterExp(int expVal)
{
    MonsterExp = expVal;
}

int& StatData::getMonsterExp()
{
    return MonsterExp;
}

void StatData::setMonsterHealth(int healthVal)
{
    MonsterHealth = healthVal;
}

int& StatData::getMonsterHealth()
{
    return MonsterHealth;
}

void StatData::setMonsterAttack(int attackVal)
{
    MonsterAttack = attackVal;
}

int& StatData::getMonsterAttack()
{
    return MonsterAttack;
}

void StatData::setMonsterDefence(int defenceVal)
{
    MonsterDefence = defenceVal;
}

int& StatData::getMonsterDefence()
{
    return MonsterDefence;
}

void StatData::setMonsterSpAttack(int spAttackVal)
{
    MonsterSpAttack = spAttackVal;
}

int& StatData::getMonsterSpAttack()
{
    return MonsterSpAttack;
}

void StatData::setMonsterSpDefence(int spDefenceVal)
{
    MonsterSpDefence = spDefenceVal;
}

int& StatData::getMonsterSpDefence()
{
    return MonsterSpDefence;
}

void StatData::setMonsterSpeed(int speedVal)
{
    MonsterSpeed = speedVal;
}

int& StatData::getMonsterSpeed()
{
    return MonsterSpeed;
}

#pragma endregion

#pragma endregion


#pragma region MonsterData
void MonsterData::InitMonsterStatArray()
{
    int i;
    for (i = 0; i < MAX_STATS; i++)
    {
        statArray[i].setMonsterStatInit(false);
    }
}

void MonsterData::setCurrentMonster(int type)
{
    m_Monsters = type;
}

void MonsterData::setMonsterName(const char* Name)
{
    std::strcpy(MonsterName, Name);
}

void MonsterData::setTextureName(const char* Name)
{
    std::strcpy(TextureName, Name);
}

int MonsterData::getMonsters()
{
    return m_Monsters;
}

char* MonsterData::getTextureName()
{
    return TextureName;
}

StatData* MonsterData::GetCurrentStatArray()
{
    int i;
    for (i = 0; i < MAX_STATS; i++)
    {
        if (statArray[i].getMonsterStatInit() == false)
        {
            return &statArray[i];
        }
    }
    return NULL;
}

StatData* MonsterData::GetRandomStatFromMonster(void)
{
    std::random_device randStat;
    std::uniform_int_distribution<int> inbetween(1, 3);
    int randomStat = inbetween(randStat);

    if (statArray[randomStat].getMonsterStatInit() == false)
    {
        return &statArray[randomStat];
    }
    return NULL;
}

#pragma endregion


#pragma region GameData
GameData::GameData(void)
{
    TotalMonsters = 0;
    TotalStats = 0;
}

// Get the data from an external text file
void GameData::ParserMonsterFile(std::string filename)
{
    std::string TextDirString;
    std::string MonsterNameString;
    std::string TextureNameString;
    std::string line;
    std::ifstream file;
    int currType = 0;
    int currTotalMonsters = 0;

    // Open the .txt file
    file.open(filename);

    if (file.is_open())
    {
        // Reads the text file line by line using the 'getline' function
        while (std::getline(file, line, ' '))
        {
            // 'strcmp' compares the line being read against a given string, 
            // if it matches enter the if statement
            if (std::strcmp(line.c_str(), "TextureDir") == 0)
            {
                // Assigns what is being read to the variable
                std::getline(file, TextDirString, '\n');
                std::strcpy(TexDir, TextDirString.c_str());
            }

            if (std::strcmp(line.c_str(), "Type") == 0)
            {
                // Current type is initalily set to 0
                MonsterArray[currType].setCurrentMonster(currType);

                // Assigns the name from the data file to the variable 
                std::getline(file, MonsterNameString, ' ');
                MonsterArray[currType].setMonsterName(MonsterNameString.c_str());

                std::getline(file, TextureNameString, '\n');
                MonsterArray[currType].setTextureName(TextureNameString.c_str());

                currTotalMonsters++;
                currType++;
            }
        }
    }

    SetTotalMonsterTypes(currTotalMonsters);
}

// Get the data from an external text file
void GameData::ParserStatFile(std::string filename)
{
    std::string line;
    std::string typeString;
    std::ifstream file;
    std::string MonsterID;
    std::string MonsterLevelString;
    std::string MonsterXpString;
    std::string MonsterHealthString;
    std::string MonsterAttackString;
    std::string MonsterDefenceString;
    std::string MonsterSpAtkString;
    std::string MonsterSpDefString;
    std::string MonsterSpeedString;

    MonsterData* monsterData = NULL;

    int currentMonster = 0;

    // Open the .txt file
    file.open(filename);

    if (file.is_open())
    {
        // Loops through the .txt file and uses a space as a delimitor
        while (std::getline(file, line, ' '))
        {
            // Loop through the .txt file and find 'Monster'
            if (std::strcmp(line.c_str(), "Monster") == 0)
            {
                // Loops through the .txt file and uses a space as a delimitor
                // atoi -> convert alphabet to integar
                std::getline(file, typeString, ' ');
                currentMonster = std::atoi(typeString.c_str());

                monsterData = GetMonsterDatafromMonsters(currentMonster);

                if (monsterData)
                {
                    monsterData->InitMonsterStatArray();
                    TotalMonsters++;

                    monsterData->IncrementTotalMonsterStats();

                    // Set initaliser to True
                    StatData* getMonsterStatInit();

                    // Create a variable to hold the stat data
                    StatData* nextValidStatData = monsterData->GetCurrentStatArray();
                    nextValidStatData->setMonsterID(currentMonster);

                    if (nextValidStatData)
                    {
                        // While loop iterates through the text file
                        // Looks for the stat label e.g. 'level' or 'exp'
                        // Assigns the next value to that stat
                        while (std::getline(file, line, ' '))
                        {
                            // Strcmp == 0 -> true -> enter if statement
                            // atoi -> convert alphabet to integar
                            if (std::strcmp(line.c_str(), "level") == 0)
                            {
                                std::getline(file, MonsterLevelString, ' ');
                                int currentlevel = std::atoi(MonsterLevelString.c_str());
                                nextValidStatData->setMonsterLevel(currentlevel);
                            }

                            if (std::strcmp(line.c_str(), "exp") == 0)
                            {
                                std::getline(file, MonsterXpString, ' ');
                                int currentXP = std::atoi(MonsterXpString.c_str());
                                nextValidStatData->setMonsterExp(currentXP);
                            }

                            if (std::strcmp(line.c_str(), "health") == 0)
                            {
                                std::getline(file, MonsterHealthString, ' ');
                                int currentHealth = std::atoi(MonsterHealthString.c_str());
                                nextValidStatData->setMonsterHealth(currentHealth);
                            }

                            if (std::strcmp(line.c_str(), "attack") == 0)
                            {
                                std::getline(file, MonsterAttackString, ' ');
                                int currentAttack = std::atoi(MonsterAttackString.c_str());
                                nextValidStatData->setMonsterAttack(currentAttack);
                            }

                            if (std::strcmp(line.c_str(), "defence") == 0)
                            {
                                std::getline(file, MonsterDefenceString, ' ');
                                int currentDefence = std::atoi(MonsterDefenceString.c_str());
                                nextValidStatData->setMonsterDefence(currentDefence);
                            }

                            if (std::strcmp(line.c_str(), "spAttack") == 0)
                            {
                                std::getline(file, MonsterSpAtkString, ' ');
                                int currentSpAtk = std::atoi(MonsterSpAtkString.c_str());
                                nextValidStatData->setMonsterSpAttack(currentSpAtk);
                            }

                            if (std::strcmp(line.c_str(), "spDefence") == 0)
                            {
                                std::getline(file, MonsterSpDefString, ' ');
                                int currentSpDef = std::atoi(MonsterSpDefString.c_str());
                                nextValidStatData->setMonsterSpDefence(currentSpDef);
                            }

                            if (std::strcmp(line.c_str(), "speed") == 0)
                            {
                                // For last stat in the txt file.
                                std::getline(file, MonsterSpeedString, '\n');
                                int currentSpeed = std::atoi(MonsterSpeedString.c_str());
                                nextValidStatData->setMonsterSpeed(currentSpeed);

                                TotalStats++;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}

// Calls the parse function
void GameData::loadMonsters()
{
    ParserMonsterFile("textData/types.txt");
}

// Calls the parse function
void GameData::loadStats()
{
    ParserStatFile("textData/stats.txt");
}

void GameData::SetTotalMonsters(int total)
{
    TotalMonsters = total;
}

// Gets the total number of types
int GameData::GetTotalMonsters(void)
{
    return TotalMonsters;
}

void GameData::SetTotalMonsterTypes(int total)
{
    TotalTypes = total;
}

// Gets the total number of types
int GameData::GetTotalMonsterTypes(void)
{
    return TotalTypes;
}

MonsterData* GameData::GetMonsterDatafromMonsters(int type)
{
    int i;

    for (i = 0; i < GetTotalMonsterTypes(); i++)
    {
        if (MonsterArray[i].getMonsters() == type)
        {
            return &MonsterArray[i];
        }
    }
    return nullptr;
}

MonsterData* GameData::GetRandomMonster()
{
    std::random_device randMonster;
    std::uniform_int_distribution<int> between(0, 2);
    int randomTypes = between(randMonster);

    return &MonsterArray[randomTypes];
}


void MonsterData::IncrementTotalMonsterStats(void)
{
    TotalMonsterStats++;
}

int MonsterData::GetTotalMonsterStats(void)
{
    return TotalMonsterStats;
}

#pragma endregion

#pragma once

#include <string>
#include <vector>
#include "Utils/json.hpp"

struct SaveData
{
    int level = 1;
    int exp = 0;
    int gold = 0;

	int currentStage = 1;

    int monsterUpgradeLevel = 0;

    std::vector<std::string> unlockedMonsters;
    std::vector<std::string> unlockedTraps;
    std::vector<std::string> selectedMonsterIds;
	std::vector<std::string> selectedTrapIds;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
    SaveData,
    level,
    exp,
    gold,
    currentStage,
    monsterUpgradeLevel,
    unlockedMonsters,
    unlockedTraps,
    selectedMonsterIds,
    selectedTrapIds
)
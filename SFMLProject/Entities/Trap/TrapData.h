#pragma once

#include <string>
#include "Utils/json.hpp"

struct TrapData
{
    int damage = 0;
    int manaCost = 0;

    int unlockCost = 0;

    std::string texturePath;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(TrapData, damage, manaCost, unlockCost, texturePath)

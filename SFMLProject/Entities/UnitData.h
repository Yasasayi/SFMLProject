#pragma once

#include <string>
#include "Utils/json.hpp"

struct UnitData
{
    int hp = 0;
    int atk = 0;
    int def = 0;

    float attackSpeed = 0.f;
    float moveSpeed = 0.f;

	float attackRange = 0.f;

	std::string idleTexturePath = "";
	std::string moveTexturePath = "";
	std::string attackTexturePath = "";
	std::string effectTexturePath = "";
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(
	UnitData, hp, atk, def, attackSpeed, moveSpeed, attackRange,
    idleTexturePath, moveTexturePath, attackTexturePath, effectTexturePath)
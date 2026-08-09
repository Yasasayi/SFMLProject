#pragma once

#include "Entities/UnitData.h"

struct MonsterData
{
	UnitData unitData;

	int soulCost = 0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MonsterData, unitData, soulCost)
#pragma once

#include "Entities/UnitData.h"

struct HeroData
{
	UnitData unitData;

	// int soulReward = 0;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(HeroData, unitData)
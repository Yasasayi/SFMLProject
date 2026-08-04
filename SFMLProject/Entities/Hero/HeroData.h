#pragma once

#include "Entities/UnitData.h"

struct HeroData
{
	UnitData unitData;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(HeroData, unitData)
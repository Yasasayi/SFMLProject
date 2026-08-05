#pragma once

#include "Entities/UnitData.h"

struct DarkLordData
{
	UnitData unitData;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(DarkLordData, unitData)
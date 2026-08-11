#pragma once

#include "Entities/UnitData.h"

struct DarkLordData
{
	UnitData unitData;
};

inline void from_json(const nlohmann::json& j, DarkLordData& data)
{
	data.unitData = j.get<UnitData>();
}
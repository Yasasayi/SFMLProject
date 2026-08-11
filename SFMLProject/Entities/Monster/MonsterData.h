#pragma once

#include "Entities/UnitData.h"

struct MonsterData
{
	UnitData unitData;

	int soulCost = 0;
};

inline void from_json(const nlohmann::json& j, MonsterData& data)
{
	data.unitData = j.get<UnitData>();
	j.at("soulCost").get_to(data.soulCost);
}
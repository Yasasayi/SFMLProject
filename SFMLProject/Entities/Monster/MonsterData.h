#pragma once

#include "Entities/UnitData.h"

struct MonsterData
{
	UnitData unitData;

	int soulCost = 0;
	int unlockCost = 0;
};

inline void from_json(const nlohmann::json& j, MonsterData& data)
{
	data.unitData = j.get<UnitData>();
	j.at("unlockCost").get_to(data.unlockCost);
	j.at("soulCost").get_to(data.soulCost);
}
#pragma once

#include "Entities/UnitData.h"

struct HeroData
{
	UnitData unitData;

	int tier = 1;

	int expReward = 0;
	int goldReward = 0;
	int soulReward = 0;
};

inline void from_json(const nlohmann::json& j, HeroData& data)
{
	data.unitData = j.get<UnitData>();

	j.at("tier").get_to(data.tier);

	j.at("expReward").get_to(data.expReward);
	j.at("goldReward").get_to(data.goldReward);
	j.at("soulReward").get_to(data.soulReward);
}
#pragma once

#include <string>
#include "Utils/json.hpp"

enum class TrapType
{
    Damage,
    Poison,
    Slow
};

struct TrapData
{
    std::string name;

	TrapType type = TrapType::Damage;

    int damage = 0;

    int effectDamage = 0;
    float effectValue = 0.f;
    float effectDuration = 0.f;

    int manaCost = 0;
    int unlockCost = 0;

    std::string texturePath;
};

inline void from_json(const nlohmann::json& j, TrapData& data)
{
	j.at("name").get_to(data.name);

	const std::string typeStr = j.at("type").get<std::string>();

    if (typeStr == "Damage")
    {
        data.type = TrapType::Damage;
    }
    else if (typeStr == "Poison")
    {
        data.type = TrapType::Poison;
    }
    else if (typeStr == "Slow")
    {
        data.type = TrapType::Slow;
    }
    else
    {
        throw std::invalid_argument("Invalid trap type: " + typeStr);
	}

    j.at("damage").get_to(data.damage);
    j.at("effectDamage").get_to(data.effectDamage);
    j.at("effectValue").get_to(data.effectValue);
    j.at("effectDuration").get_to(data.effectDuration);
    j.at("manaCost").get_to(data.manaCost);
    j.at("unlockCost").get_to(data.unlockCost);
    j.at("texturePath").get_to(data.texturePath);
}
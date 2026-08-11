#include <fstream>
#include <stdexcept>
#include <utility>
#include "MonsterDataLoader.h"
#include "Utils/json.hpp"

void MonsterDataLoader::LoadFromFile(const std::string& filePath)
{
	std::ifstream file(filePath);
	if (!file.is_open())
	{
		throw std::runtime_error("Could not open monster data file: " + filePath);
	}

	nlohmann::json jsonData;

	try
	{
		file >> jsonData;
	}
	catch (const nlohmann::json::parse_error& e)
	{
		throw std::runtime_error("JSON parse error in hero data file: " + std::string(e.what()));
	}

	if (!jsonData.is_object())
	{
		throw std::runtime_error("Invalid hero data format in file: " + filePath);
	}

	monsterDataMap.clear();

	try
	{
		for (const auto& [monsterId, monsterDataJson] : jsonData.items())
		{
			MonsterData monsterData = monsterDataJson.get<MonsterData>();

			const auto& [iterator, inserted] = monsterDataMap.emplace(monsterId, std::move(monsterData));
			if (!inserted)
			{
				throw std::runtime_error("Duplicate monster ID found in monster data file: " + monsterId);
			}
		}
	}
	catch (const nlohmann::json::type_error& e)
	{
		throw std::runtime_error("JSON type error in hero data file: " + std::string(e.what()));
	}
}

const MonsterData& MonsterDataLoader::GetMonsterData(const std::string& monsterId) const
{
	const auto it = monsterDataMap.find(monsterId);

	if (it == monsterDataMap.end())
	{
		throw std::runtime_error("Monster ID not found: " + monsterId);
	}

	return it->second;
}

bool MonsterDataLoader::Contains(const std::string& monsterId) const
{
	return monsterDataMap.contains(monsterId);
}

std::vector<std::string> MonsterDataLoader::GetAllMonsterIds() const
{
	std::vector<std::string> monsterIds;
	monsterIds.reserve(monsterDataMap.size());

	for (const auto& [monsterId, _] : monsterDataMap)
	{
		monsterIds.push_back(monsterId);
	}

	return monsterIds;
}
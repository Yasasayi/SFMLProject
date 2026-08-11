#include <fstream>
#include <stdexcept>
#include <utility>
#include "Entities/Hero/HeroDataLoader.h"
#include "Utils/json.hpp"

void HeroDataLoader::LoadFromFile(const std::string& filePath)
{
	std::ifstream file(filePath);
	if (!file.is_open())
	{
		throw std::runtime_error("Could not open hero data file: " + filePath);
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

	heroDataMap.clear();

	try
	{
		for (const auto& [heroId, heroDataJson] : jsonData.items())
		{
			HeroData heroData = heroDataJson.get<HeroData>();

			const auto& [iterator, inserted] = heroDataMap.emplace(heroId, std::move(heroData));

			if (!inserted)
			{
				throw std::runtime_error("Duplicate hero ID found in hero data file: " + heroId);
			}
		}
	}
	catch (const nlohmann::json::type_error& e)
	{
		throw std::runtime_error("JSON type error in hero data file: " + std::string(e.what()));
	}
}

const HeroData& HeroDataLoader::GetHeroData(const std::string& heroId) const
{
	const auto it = heroDataMap.find(heroId);

	if (it == heroDataMap.end())
	{
		throw std::runtime_error("Hero ID not found: " + heroId);
	}

	return it->second;
}

const std::unordered_map<std::string, HeroData>& HeroDataLoader::GetAllHeroData() const
{
	return heroDataMap;
}

bool HeroDataLoader::Contains(const std::string& heroId) const
{
	return heroDataMap.contains(heroId);
}
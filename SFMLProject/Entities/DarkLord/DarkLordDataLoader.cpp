#include <fstream>
#include <stdexcept>
#include <utility>
#include "DarkLordDataLoader.h"
#include "Utils/json.hpp"

void DarkLordDataLoader::LoadFromFile(const std::string& filePath)
{
	std::ifstream file(filePath);
	if (!file.is_open())
	{
		throw std::runtime_error("Could not open dark lord data file: " + filePath);
	}

	nlohmann::json jsonData;

	try
	{
		file >> jsonData;
	}
	catch (const nlohmann::json::parse_error& e)
	{
		throw std::runtime_error("JSON parse error in dark lord data file: " + std::string(e.what()));
	}

	if (!jsonData.is_object())
	{
		throw std::runtime_error("Invalid dark lord data format in file: " + filePath);
	}

	darkLordDataMap.clear();

	try
	{
		for (const auto& [darkLordId, darkLordDataJson] : jsonData.items())
		{
			DarkLordData darkLordData = darkLordDataJson.get<DarkLordData>();
			const auto& [iterator, inserted] = darkLordDataMap.emplace(darkLordId, std::move(darkLordData));
			if (!inserted)
			{
				throw std::runtime_error("Duplicate dark lord ID found in dark lord data file: " + darkLordId);
			}
		}
	}
	catch (const nlohmann::json::type_error& e)
	{
		throw std::runtime_error("JSON type error in dark lord data file: " + std::string(e.what()));
	}
}

const DarkLordData& DarkLordDataLoader::GetDarkLordData(const std::string& darkLordId) const
{
	const auto it = darkLordDataMap.find(darkLordId);

	if (it == darkLordDataMap.end())
	{
		throw std::runtime_error("Dark lord ID not found: " + darkLordId);
	}

	return it->second;
}

bool DarkLordDataLoader::Contains(const std::string& darkLordId) const
{
	return darkLordDataMap.contains(darkLordId);
}
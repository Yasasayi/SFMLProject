#pragma once

#include <string>
#include <unordered_map>
#include "Entities/UnitData.h"

class HeroDataLoader
{
private:
	std::unordered_map<std::string, UnitData> heroDataMap;
public:
	void LoadFromFile(const std::string& filePath);
	const UnitData& GetHeroData(const std::string& heroId) const;
	bool Contains(const std::string& heroId) const;
};
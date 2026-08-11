#pragma once

#include <string>
#include <unordered_map>
#include "Entities/Hero/HeroData.h"

class HeroDataLoader
{
private:
	std::unordered_map<std::string, HeroData> heroDataMap;
public:
	void LoadFromFile(const std::string& filePath);
	const HeroData& GetHeroData(const std::string& heroId) const;
	const std::unordered_map<std::string, HeroData>& GetAllHeroData() const;
	bool Contains(const std::string& heroId) const;
};
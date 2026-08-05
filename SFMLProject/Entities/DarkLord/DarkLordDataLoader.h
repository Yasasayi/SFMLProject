#pragma once

#include <string>
#include <unordered_map>
#include "Entities/UnitData.h"

class DarkLordDataLoader
{
private:
	std::unordered_map<std::string, UnitData> darkLordDataMap;
public:
	void LoadFromFile(const std::string& filePath);
	const UnitData& GetDarkLordData(const std::string& darkLordId) const;
	bool Contains(const std::string& darkLordId) const;
};


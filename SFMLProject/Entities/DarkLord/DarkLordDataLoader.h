#pragma once

#include <string>
#include <unordered_map>
#include "Entities/DarkLord/DarkLordData.h"

class DarkLordDataLoader
{
private:
	std::unordered_map<std::string, DarkLordData> darkLordDataMap;
public:
	void LoadFromFile(const std::string& filePath);
	const DarkLordData& GetDarkLordData(const std::string& darkLordId) const;
	bool Contains(const std::string& darkLordId) const;
};


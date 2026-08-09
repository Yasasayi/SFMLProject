#pragma once

#include <string>
#include <unordered_map>
#include "Entities/UnitData.h"

class MonsterDataLoader
{
private:
	std::unordered_map<std::string, UnitData> monsterDataMap;
public:
	void LoadFromFile(const std::string& filePath);
	const UnitData& GetMonsterData(const std::string& monsterId) const;
	bool Contains(const std::string& monsterId) const;
};


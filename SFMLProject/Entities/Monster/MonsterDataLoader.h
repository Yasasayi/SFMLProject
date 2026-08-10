#pragma once

#include <string>
#include <unordered_map>
#include "Entities/Monster/MonsterData.h"

class MonsterDataLoader
{
private:
	std::unordered_map<std::string, MonsterData> monsterDataMap;
public:
	void LoadFromFile(const std::string& filePath);
	const MonsterData& GetMonsterData(const std::string& monsterId) const;
	bool Contains(const std::string& monsterId) const;
	std::vector<std::string> GetAllMonsterIds() const;
};


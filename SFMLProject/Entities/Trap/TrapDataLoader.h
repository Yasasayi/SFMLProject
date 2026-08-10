#pragma once

#include <string>
#include <unordered_map>
#include "TrapData.h"

class TrapDataLoader
{
private:
    std::unordered_map<std::string, TrapData> trapDataMap;

public:
    void LoadFromFile(const std::string& filePath);
    const TrapData& GetTrapData(const std::string& trapId) const;
    bool Contains(const std::string& trapId) const;
	std::vector<std::string> GetAllTrapIds() const;
};
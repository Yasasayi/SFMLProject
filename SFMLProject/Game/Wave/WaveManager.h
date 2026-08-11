#pragma once

#include <string>
#include <vector>
#include <optional>

class HeroDataLoader;

class WaveManager
{
private:
    int waveLevel = 0;

    int totalSpawnCount = 0;
    int spawnedCount = 0;

    float spawnInterval = 1.f;
    float spawnTimer = 0.f;

    bool finished = true;

    std::vector<std::string> tier1Heroes;
    std::vector<std::string> tier2Heroes;
    std::vector<std::string> tier3Heroes;
    std::vector<std::string> tier4Heroes;
    std::vector<std::string> tier5Heroes;

    void GenerateWave(const HeroDataLoader& heroDataLoader);

    std::string RollHeroType() const;
public:
	WaveManager();

	void StartWave(int newWaveLevel, const HeroDataLoader& heroDataLoader);

	std::optional<std::string> Update(float deltaTime);

	int GetWaveLevel() const;
	int GetSoulReward() const;

	bool IsFinished() const;
};


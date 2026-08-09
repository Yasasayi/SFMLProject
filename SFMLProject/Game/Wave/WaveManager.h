#pragma once

#include <string>
#include <vector>
#include <optional>

struct HeroSpawnData
{
	std::string heroTypeId;
	int count;
};

struct WaveData
{
	std::vector<HeroSpawnData> heroes;

	float spawnInterval = 1.f;
	float nextWaveDelay = 5.f;
};

class WaveManager
{
private:
	WaveData currentWave;

	int waveLevel = 0;

	int currentSpawnGroupIndex = 0;
	int spawnedCurrentGroup = 0;

	float spawnTimer = 0.f;

	bool finished = true;

	void GenerateWave();
public:
	WaveManager();

	void StartWave(int newWaveLevel);

	std::optional<std::string> Update(float deltaTime);

	int GetWaveLevel() const;
	int GetSoulReward() const;

	bool IsFinished() const;
};


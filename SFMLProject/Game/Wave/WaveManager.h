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
	std::vector<WaveData> waves;

	int currentWaveIndex;
	int currentSpawnGroupIndex;
	int spawnedCurrentGroup;

	float spawnTimer;
	float waveDelayTimer;

	bool waitingNextWave;
	bool finished;
public:
	WaveManager();

	std::optional<std::string> Update(float deltaTime);

	int GetCurrentWave() const;
	bool IsFinished() const;
};


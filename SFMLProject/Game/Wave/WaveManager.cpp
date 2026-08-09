#include "WaveManager.h"

WaveManager::WaveManager() {}

void WaveManager::StartWave(int newWaveLevel)
{
    waveLevel = newWaveLevel;

    currentSpawnGroupIndex = 0;
    spawnedCurrentGroup = 0;
    spawnTimer = 0.f;

    finished = false;

    GenerateWave();
}

void WaveManager::GenerateWave()
{
    currentWave.heroes.clear();

    currentWave.heroes.push_back(
        { "adventurer", 30 }
    );

    currentWave.spawnInterval = 1.f;
}

std::optional<std::string> WaveManager::Update(float deltaTime)
{
    if (finished)
    {
        return std::nullopt;
    }

    if (currentSpawnGroupIndex >= static_cast<int>(currentWave.heroes.size()))
    {
        finished = true;
        return std::nullopt;
    }

    HeroSpawnData& spawnGroup = currentWave.heroes[currentSpawnGroupIndex];

    spawnTimer += deltaTime;

    if (spawnTimer < currentWave.spawnInterval)
    {
        return std::nullopt;
    }

    spawnTimer -= currentWave.spawnInterval;

    const std::string heroTypeId = spawnGroup.heroTypeId;

    ++spawnedCurrentGroup;

    if (spawnedCurrentGroup >= spawnGroup.count)
    {
        ++currentSpawnGroupIndex;
        spawnedCurrentGroup = 0;

        if (currentSpawnGroupIndex >= static_cast<int>(currentWave.heroes.size()))
        {
            finished = true;
        }
    }

    return heroTypeId;
}

int WaveManager::GetWaveLevel() const
{
    return waveLevel;
}

int WaveManager::GetSoulReward() const
{
    return 10 + (waveLevel - 1);
}

bool WaveManager::IsFinished() const
{
    return finished;
}
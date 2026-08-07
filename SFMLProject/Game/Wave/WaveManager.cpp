#include "WaveManager.h"

WaveManager::WaveManager() : 
    currentWaveIndex(0), currentSpawnGroupIndex(0), spawnedCurrentGroup(0), 
    spawnTimer(0.f), waveDelayTimer(0.f), waitingNextWave(false), finished(false)
{
	// Initialize waves here or load from a configuration file
	// Example initialization:
    waves =
    {
        {
            {
                { "adventurer", 15 }
            },
            1.f,
            5.f
        },

        {
            {
                { "adventurer", 25 }
            },
            0.8f,
            5.f
        },

        {
            {
                { "adventurer", 40 }
            },
            0.6f,
            5.f
        }
    };
}

std::optional<std::string> WaveManager::Update(float deltaTime)
{
    if (finished || waves.empty())
    {
		return std::nullopt;
    }

    if (currentWaveIndex >= static_cast<int>(waves.size()))
    {
        waitingNextWave = true;
        waveDelayTimer = 0.f;

        return std::nullopt;
	}

	WaveData& wave = waves[currentWaveIndex];

    if (waitingNextWave)
    {
        waveDelayTimer += deltaTime;

        if (waveDelayTimer < wave.nextWaveDelay)
        {
            return std::nullopt;
		}

        ++currentWaveIndex;

		currentSpawnGroupIndex = 0;
		spawnedCurrentGroup = 0;

		spawnTimer = 0.f;
        waveDelayTimer = 0.f;

		waitingNextWave = false;

        if (currentWaveIndex >= static_cast<int>(waves.size()))
        {
            finished = true;
		}

        return std::nullopt;
	}

    if (currentSpawnGroupIndex >= static_cast<int>(wave.heroes.size()))
    {
        waitingNextWave = true;
        waveDelayTimer = 0.f;

        return std::nullopt;
    }

	HeroSpawnData& spawnGroup = wave.heroes[currentSpawnGroupIndex];

	spawnTimer += deltaTime;

    if (spawnTimer < wave.spawnInterval)
    {
        return std::nullopt;
    }

	spawnTimer -= wave.spawnInterval;

	const std::string heroTypeId = spawnGroup.heroTypeId;

	++spawnedCurrentGroup;

    if (spawnedCurrentGroup >= spawnGroup.count)
    {
        ++currentSpawnGroupIndex;
        spawnedCurrentGroup = 0;
	}

	return heroTypeId;
}

int WaveManager::GetCurrentWave() const
{
    if (waves.empty())
    {
        return 0;
	}

	return std::min(currentWaveIndex + 1, static_cast<int>(waves.size()));
}

bool WaveManager::IsFinished() const
{
    return finished;
}
#include "WaveManager.h"

#include <algorithm>
#include "Entities/Hero/HeroDataLoader.h"
#include "Utils/Random.h"

WaveManager::WaveManager() {}

void WaveManager::StartWave(int newWaveLevel, const HeroDataLoader& heroDataLoader)
{
    waveLevel = newWaveLevel;

	spawnedCount = 0;
	spawnTimer = 0.f;

	finished = false;

	GenerateWave(heroDataLoader);
}

void WaveManager::GenerateWave(const HeroDataLoader& heroDataLoader)
{
    tier1Heroes.clear();
    tier2Heroes.clear();
    tier3Heroes.clear();
    tier4Heroes.clear();
    tier5Heroes.clear();

    for (const auto& [heroId, data] : heroDataLoader.GetAllHeroData())
    {
        switch (data.tier)
        {
        case 1:
            tier1Heroes.push_back(heroId);
            break;

        case 2:
            tier2Heroes.push_back(heroId);
            break;

        case 3:
            tier3Heroes.push_back(heroId);
            break;

        case 4:
            tier4Heroes.push_back(heroId);
            break;

        case 5:
            tier5Heroes.push_back(heroId);
            break;
        }
    }

    totalSpawnCount = 5 + (waveLevel - 1) * 2;

    spawnInterval = std::max(0.35f, 1.2f - waveLevel * 0.03f);
}

std::string WaveManager::RollHeroType() const
{
    int tier1Weight = 100;
    int tier2Weight = 0;
    int tier3Weight = 0;
    int tier4Weight = 0;
    int tier5Weight = 0;

    if (waveLevel >= 3)
    {
		tier2Weight = std::min(40, (waveLevel - 2) * 5);
	}

    if (waveLevel >= 5)
    {
		tier3Weight = std::min(35, (waveLevel - 4) * 4);
    }

    if (waveLevel >= 10)
    {
		tier4Weight = std::min(25, (waveLevel - 9) * 3);
    }

    if (waveLevel >= 15)
    {
		tier5Weight = std::min(15, (waveLevel - 14) * 2);
    }

	tier1Weight = std::max(10, 100 - tier2Weight - tier3Weight - tier4Weight - tier5Weight);

	const int totalWeight = tier1Weight + tier2Weight + tier3Weight + tier4Weight + tier5Weight;

	int roll = Random::Range(1, totalWeight);
    int tier = 1;

    if (roll <= tier1Weight)
    {
        tier = 1;
    }
    else if (roll - tier1Weight <= tier2Weight)
    {
        tier = 2;
    }
    else if (roll - tier1Weight - tier2Weight <= tier3Weight)
    {
        tier = 3;
    }
    else if (roll - tier1Weight - tier2Weight - tier3Weight <= tier4Weight)
    {
        tier = 4;
    }
    else
    {
        tier = 5;
	}

	const std::vector<std::string>* heroList = nullptr;

    switch (tier)
    {
    case 1:
        heroList = &tier1Heroes;
        break;
    case 2:
        heroList = &tier2Heroes;
        break;
    case 3:
        heroList = &tier3Heroes;
        break;
    case 4:
        heroList = &tier4Heroes;
        break;
    case 5:
        heroList = &tier5Heroes;
        break;
	}

    if (heroList != nullptr && !heroList->empty())
    {
        int index = Random::Range(0, static_cast<int>(heroList->size()) - 1);
        return (*heroList)[index];
    }

	// Fallback to lower tiers if the selected tier has no heroes
    if (!tier1Heroes.empty())
    {
        int index = Random::Range(0, static_cast<int>(tier1Heroes.size()) - 1);
        return tier1Heroes[index];
	}

	return "adventurer";
}

std::optional<std::string> WaveManager::Update(float deltaTime)
{
    if (finished)
    {
        return std::nullopt;
    }

	spawnTimer += deltaTime;

    if (spawnTimer < spawnInterval)
    {
		return std::nullopt;
	}

	spawnTimer -= spawnInterval;

	const std::string heroTypeId = RollHeroType();

    ++spawnedCount;

    if (spawnedCount >= totalSpawnCount)
    {
        finished = true;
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
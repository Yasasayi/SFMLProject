#include "UpgradeManager.h"

UpgradeManager::UpgradeManager()
{
    Reset();
}

void UpgradeManager::Reset()
{
    unlockedMonsters.clear();
    unlockedTraps.clear();

    unlockedMonsters.insert("slime");
    unlockedMonsters.insert("goblin");
    unlockedMonsters.insert("imp");

    unlockedTraps.insert("spike_trap");

    monsterUpgradeLevel = 0;
}

bool UpgradeManager::IsMonsterUnlocked(const std::string& id) const
{
    return unlockedMonsters.contains(id);
}

bool UpgradeManager::IsTrapUnlocked(const std::string& id) const
{
    return unlockedTraps.contains(id);
}

void UpgradeManager::UnlockMonster(const std::string& id)
{
    unlockedMonsters.insert(id);
}

void UpgradeManager::UnlockTrap(const std::string& id)
{
    unlockedTraps.insert(id);
}

const std::unordered_set<std::string>& UpgradeManager::GetUnlockedMonsters() const
{
    return unlockedMonsters;
}

const std::unordered_set<std::string>& UpgradeManager::GetUnlockedTraps() const
{
    return unlockedTraps;
}

int UpgradeManager::GetMonsterUpgradeLevel() const
{
    return monsterUpgradeLevel;
}

int UpgradeManager::GetMonsterUpgradeCost() const
{
    return 300 + monsterUpgradeLevel * 200;
}

void UpgradeManager::UpgradeMonsters()
{
    ++monsterUpgradeLevel;
}

void UpgradeManager::SetProgress(
    int upgradeLevel,
    const std::vector<std::string>& unlockedMonsters,
    const std::vector<std::string>& unlockedTraps
)
{
    monsterUpgradeLevel = std::max(0, upgradeLevel);

	this->unlockedMonsters.clear();
    for (const auto& monsterId : unlockedMonsters)
    {
        this->unlockedMonsters.insert(monsterId);
	}

	this->unlockedTraps.clear();
    for (const auto& trapId : unlockedTraps)
    {
        this->unlockedTraps.insert(trapId);
    }
}
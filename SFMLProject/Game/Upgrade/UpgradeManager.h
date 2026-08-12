#pragma once

#include <string>
#include <unordered_set>

class UpgradeManager
{
private:
    std::unordered_set<std::string> unlockedMonsters;
    std::unordered_set<std::string> unlockedTraps;

    int monsterUpgradeLevel = 0;

public:
    UpgradeManager();

    bool IsMonsterUnlocked(const std::string& id) const;

    bool IsTrapUnlocked(const std::string& id) const;
    void UnlockMonster(const std::string& id);
    void UnlockTrap(const std::string& id);

    const std::unordered_set<std::string>& GetUnlockedMonsters() const;
    const std::unordered_set<std::string>& GetUnlockedTraps() const;

    int GetMonsterUpgradeLevel() const;
    int GetMonsterUpgradeCost() const;

    void UpgradeMonsters();

    void SetProgress(
        int upgradeLevel,
        const std::vector<std::string>& unlockedMonsters,
        const std::vector<std::string>& unlockedTraps
	);

    void Reset();
};
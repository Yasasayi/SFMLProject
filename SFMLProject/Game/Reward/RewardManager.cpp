#include <algorithm>
#include "RewardManager.h"

int RewardManager::GetLevel() const
{
    return level;
}

int RewardManager::GetExp() const
{
    return exp;
}

int RewardManager::GetGold() const
{
    return gold;
}

int RewardManager::GetExpToNextLevel() const
{
    return level * 100;
}

int RewardManager::GetStageExp() const
{
    return stageExp;
}

int RewardManager::GetStageGold() const
{
    return stageGold;
}

int RewardManager::GetBonusExp() const
{
    return bonusExp;
}

int RewardManager::GetBonusGold() const
{
    return bonusGold;
}

void RewardManager::AddGold(int amount)
{
    if (amount > 0)
    {
        gold += amount;
    }
}

void RewardManager::AddExp(int amount)
{
    if (amount <= 0)
    {
        return;
    }

    exp += amount;

    while (exp >= GetExpToNextLevel())
    {
        exp -= GetExpToNextLevel();
        ++level;
    }
}

void RewardManager::AddHeroReward(int exp, int gold)
{
    if (exp > 0)
    {
        stageExp += exp;
    }
    if (gold > 0)
    {
        stageGold += gold;
    }

	AddExp(exp);
	AddGold(gold);
}

void RewardManager::AddStageReward(int exp, int gold)
{
    if (exp > 0)
    {
        bonusExp += exp;
    }
    if (gold > 0)
    {
        bonusGold += gold;
    }

	AddExp(exp);
	AddGold(gold);
}

bool RewardManager::SpendGold(int amount)
{
    if (amount <= 0 || amount > gold)
    {
        return false;
    }

    gold -= amount;

    return true;
}

void RewardManager::SetProgress(int level, int exp, int gold)
{
    this->level = std::max(1, level);
    this->exp = std::max(0, exp);
    this->gold = std::max(0, gold);

    ResetStageRewards();
}

void RewardManager::ResetStageRewards()
{
    stageExp = 0;
    stageGold = 0;
    bonusExp = 0;
    bonusGold = 0;
}

void RewardManager::Reset()
{
    level = 1;
    exp = 0;
    gold = 0;

	ResetStageRewards();
}
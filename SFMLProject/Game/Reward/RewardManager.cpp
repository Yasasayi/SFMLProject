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

void RewardManager::AddHeroReward(int exp, int gold, int stage)
{
	int heroRewardExp = exp + stage;
	int heroRewardGold = gold + stage;

    if (exp > 0)
    {
        stageExp += heroRewardExp;
    }
    if (gold > 0)
    {
        stageGold += heroRewardGold;
    }

	AddExp(heroRewardExp);
	AddExp(heroRewardGold);
}

void RewardManager::AddStageReward(int exp, int gold, int stage)
{
    if (exp > 0)
    {
        bonusExp += (exp * stage);
    }
    if (gold > 0)
    {
        bonusGold += (gold * stage);
    }

	AddExp(bonusExp);
	AddExp(bonusGold);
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
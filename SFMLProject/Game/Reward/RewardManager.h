#pragma once

class RewardManager
{
private:
    int level = 1;
    int exp = 0;
    int gold = 0;

    int stageExp = 0;
	int stageGold = 0;
    
	int bonusExp = 0;
	int bonusGold = 0;
public:
    int GetLevel() const;
    int GetExp() const;
    int GetGold() const;

    int GetExpToNextLevel() const;

	int GetStageExp() const;
	int GetStageGold() const;

	int GetBonusExp() const;
	int GetBonusGold() const;

    void AddExp(int amount);
    void AddGold(int amount);

	void AddHeroReward(int exp, int gold);
	void AddStageReward(int exp, int gold);

	bool SpendGold(int amount);

	void SetProgress(int level, int exp, int gold);

	void ResetStageRewards();
    void Reset();
};
#pragma once

enum class GamePhase
{
	Day,
	Night,
	GameOver
};

class StageManager
{
private:
	static constexpr int DaysPerStage = 5; // 1 stage = 5 days

	int currentStage = 1;
	int currentDay = 0;

	GamePhase phase = GamePhase::Night;
public:
	int GetCurrentStage() const;
	int GetCurrentDay() const;
	int GetWaveLevel() const;

	bool IsDay() const;
	bool IsNight() const;
	bool IsGameOver() const;
	bool IsStageCleared() const;

	void StartDay();
	void StartNight();
	void StartNextStage();
	void RestartStage();
	void GameOver();

	void SetProgress(int stage);

	void Reset();
};


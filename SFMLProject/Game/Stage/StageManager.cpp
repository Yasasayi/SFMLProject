#include <algorithm>
#include "StageManager.h"

int StageManager::GetCurrentStage() const
{
	return currentStage;
}

int StageManager::GetCurrentDay() const
{
	return currentDay;
}

int StageManager::GetWaveLevel() const
{
	return (currentStage - 1) * DaysPerStage + currentDay;
}

bool StageManager::IsDay() const
{
	return phase == GamePhase::Day;
}

bool StageManager::IsNight() const
{
	return phase == GamePhase::Night;
}

bool StageManager::IsGameOver() const
{
	return phase == GamePhase::GameOver;
}

bool StageManager::IsStageCleared() const
{
	return currentDay >= DaysPerStage;
}

void StageManager::StartDay()
{
	++currentDay;
	phase = GamePhase::Day;
}

void StageManager::StartNight()
{
	phase = GamePhase::Night;
}

void StageManager::StartNextStage()
{
	++currentStage;
	currentDay = 0;
	StartNight();
}

void StageManager::RestartStage()
{
	currentDay = 0;
	StartNight();
}

void StageManager::GameOver()
{
	phase = GamePhase::GameOver;
}

void StageManager::SetProgress(int stage)
{
	currentStage = std::max(1, stage);
	currentDay = 0;
	StartNight();
}

void StageManager::Reset()
{
	currentStage = 1;
	currentDay = 0;
	phase = GamePhase::Night;
}
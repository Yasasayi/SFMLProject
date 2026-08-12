#pragma once

#include <vector>
#include "Entities/Unit.h"
#include "Entities/Hero/HeroData.h"

class Dungeon;

class Hero : public Unit
{
private:
	std::uint32_t id;

	std::vector<sf::Vector2i> navigationPath;
	std::size_t navigationIndex;

	sf::Vector2i nextRoom;
	bool hasNextRoom;

	int expReward;
	int goldReward;
	int soulReward;

	int poisonDamage = 0;
	float poisonDuration = 0.f;
	float poisonTickTimer = 0.f;

	float slowMultiplier = 1.f;
	float slowDuration = 0.f;

	bool enteringDungeon = false;

	void UpdateMovement(float deltaTime) override;
	void UpdateAnimation(float deltaTime) override;
public:
	Hero(const HeroData& data, 
		const sf::Texture& idleTexture, 
		const sf::Texture& moveTexture, 
		const sf::Texture& attackTexture,
		const sf::Texture& effectTexture,
		sf::Vector2f startPosition);

	void SetState(State newState) override;

	void SetNavigationPath(std::vector<sf::Vector2i> path);
	void PrepareNextRoom(const Dungeon& dungeon);

	bool CheckRoomArrival();
	bool HasNextRoom() const;
	bool HasNavigationPath() const;
	void ClearNavigationPath();
	const sf::Vector2i& GetNextRoom() const;

	bool NeedNavigationPath() const;

	std::uint32_t GetId() const;
	void SetId(std::uint32_t id);

	int GetExpReward() const;
	int GetGoldReward() const;
	int GetSoulReward() const;

	void ApplyPoison(int damagePerTick, float duration);
	void ApplySlow(float slowAmount, float duration);
	void UpdateStatusEffects(float deltaTime);

	void StartEnteringDungeon(sf::Vector2f entrancePosition);
	bool IsEnteringDungeon() const;

	void UpdateEnteringDungeon();
};


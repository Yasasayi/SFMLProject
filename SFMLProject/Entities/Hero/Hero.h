#pragma once

#include <vector>
#include "Entities/Unit.h"

class Dungeon;

class Hero : public Unit
{
private:
	std::vector<sf::Vector2i> navigationPath;
	std::size_t navigationIndex;

	sf::Vector2i nextRoom;
	bool hasNextRoom;

	void UpdateMovement(float deltaTime) override;
	void UpdateAnimation(float deltaTime) override;
public:
	Hero(const UnitData& data, 
		const sf::Texture& idleTexture, 
		const sf::Texture& moveTexture, 
		const sf::Texture& attackTexture,
		const sf::Texture& effectTexture,
		sf::Vector2f startPosition);

	void Update(float deltaTime, const Dungeon& dungeon) override;
	void SetState(State newState) override;

	void SetNavigationPath(std::vector<sf::Vector2i> path);
	void PrepareNextRoom(const Dungeon& dungeon);
	bool CheckRoomArrival();
};


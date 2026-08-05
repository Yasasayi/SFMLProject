#pragma once

#include "Entities/Unit.h"

class Hero : public Unit
{
private:
	void UpdateMovement(float deltaTime) override;
	void UpdateAnimation(float deltaTime) override;
	void UpdateAttack(float deltaTime) override;
public:
	Hero(const UnitData& data, 
		const sf::Texture& idleTexture, 
		const sf::Texture& moveTexture, 
		const sf::Texture& attackTexture,
		const sf::Texture& effectTexture,
		sf::Vector2f startPosition);

	void Update(float deltaTime, const Dungeon& dungeon) override;
	void SetState(State newState) override;
};


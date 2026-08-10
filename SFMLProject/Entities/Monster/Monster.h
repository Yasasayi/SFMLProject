#pragma once

#include "Entities/Unit.h"
#include "Entities/Monster/MonsterData.h"

class Monster : public Unit
{
private:
	void UpdateMovement(float deltaTime) override;
	void UpdateAnimation(float deltaTime) override;
public:
	Monster(const MonsterData& data, 
		const sf::Texture& idleTexture, 
		const sf::Texture& moveTexture, 
		const sf::Texture& attackTexture,
		const sf::Texture& effectTexture,
		sf::Vector2f startPosition);

	void SetState(State newState) override;
};
#pragma once

#include "Entities/Unit.h"

class DarkLord : public Unit
{
private:
	void UpdateMovement(float deltaTime) override;
	void UpdateAnimation(float deltaTime) override;
	void UpdateAttack(float deltaTime) override;
public:
	DarkLord(const UnitData& data, 
		const sf::Texture& idleTexture, 
		const sf::Texture& moveTexture, 
		const sf::Texture& attackTexture, 
		const sf::Texture& effectTexture,
		sf::Vector2f startPosition);

	void SetState(State newState) override;
};
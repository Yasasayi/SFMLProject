#pragma once

#include "Entities/Unit.h"

class Hero : public Unit
{
private:
public:
	Hero(const UnitData& data, 
		const sf::Texture& idleTexture, 
		const sf::Texture& moveTexture, 
		const sf::Texture& attackTexture, 
		sf::Vector2f startPosition);

	void Update(float deltaTime, const Dungeon& dungeon) override;
};


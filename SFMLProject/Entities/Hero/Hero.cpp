#include "Hero.h"

Hero::Hero(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture, 
	sf::Vector2f startPosition) 
	: Unit(data, idleTexture, moveTexture, attackTexture, startPosition) {}

void Hero::Update(float deltaTime, const Dungeon& dungeon)
{
	Unit::Update(deltaTime, dungeon);
	// Additional hero-specific update logic can be added here
}
#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Unit
{
protected:
	int hp;
	int atk;
	int def;
	float attackSpeed;
	std::string texturePath;
public:
	Unit();
	Unit(int hp, int atk, int def, float attackSpeed, std::string texturePath);
	~Unit();

	void Render(sf::RenderTarget& window);
};


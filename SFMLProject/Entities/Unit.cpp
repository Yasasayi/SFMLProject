#include "Entities/Unit.h"

Unit::Unit() : hp(100), atk(10), def(5), attackSpeed(1.0f), texturePath("default.png") {}
Unit::Unit(int hp, int atk, int def, float attackSpeed, std::string texturePath)
	: hp(hp), atk(atk), def(def), attackSpeed(attackSpeed), texturePath(texturePath) {}
Unit::~Unit() {}

void Unit::Render(sf::RenderTarget& window)
{
	// Render the unit here
}
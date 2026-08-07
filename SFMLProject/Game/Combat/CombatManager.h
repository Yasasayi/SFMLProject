#pragma once

#include <vector>
#include "Entities/Unit.h"

class CombatManager
{
private:
	bool IsValidTarget(const Unit& attacker, const Unit& target) const;
	sf::Vector2f CalculateAttackPosition(const Unit& attacker, const Unit& target) const;
public:
	void UpdateUnit(Unit& unit, const std::vector<Unit*>& possibleTargets);
	Unit* FindNearestTarget(const Unit& attacker, const std::vector<Unit*>& possibleTargets) const;
};


#include <limits>
#include <iostream> // debug
#include "CombatManager.h"

bool CombatManager::IsValidTarget(const Unit& attacker, const Unit& target) const
{
	if (!attacker.IsAlive() || !target.IsAlive() || &attacker == &target)
	{
		return false;
	}
	if (attacker.GetUnitType() == target.GetUnitType())
	{
		return false; // Same type, not a valid target
	}

	if (attacker.GetCurrentRoom() != target.GetCurrentRoom())
	{
		return false; // Not in the same room
	}

	return true;
}

sf::Vector2f CombatManager::CalculateAttackPosition(const Unit& attacker, const Unit& target) const
{
	const sf::Vector2f attackerPosition = attacker.GetPosition();
	const sf::Vector2f targetPosition = target.GetPosition();
	const sf::Vector2f delta = targetPosition - attackerPosition;
	const float distance = std::sqrt(delta.x * delta.x + delta.y * delta.y);

	if (distance <= 0.001f)
	{
		return attackerPosition; // Already at the target's position
	}

	const sf::Vector2f direction = delta / distance;
	const float stopDistance = attacker.GetEffectiveAttackRangeTo(target) * 0.99f;

	return targetPosition - direction * stopDistance;
}

void CombatManager::UpdateUnit(Unit& unit, const std::vector<Unit*>& possibleTargets)
{
	if (!unit.IsAlive() || unit.IsAttacking())
	{
		return;
	}

	Unit* nearestTarget = FindNearestTarget(unit, possibleTargets);

	if (nearestTarget == nullptr)
	{
		return;
	}

	const float distance = unit.GetDistanceTo(*nearestTarget);
	const float effectiveAttackRange = unit.GetEffectiveAttackRangeTo(*nearestTarget);

	if (distance <= effectiveAttackRange)
	{
		unit.StopMoving();
		unit.StartAttack(*nearestTarget);
	}
	else
	{
		const sf::Vector2f attackPosition = CalculateAttackPosition(unit, *nearestTarget);

		std::cout
			<< "unit position: "
			<< unit.GetPosition().x << ", "
			<< unit.GetPosition().y
			<< " / target position: "
			<< nearestTarget->GetPosition().x << ", "
			<< nearestTarget->GetPosition().y
			<< " / attackRange: "
			<< unit.GetAttackRange()
			<< " / moveTarget: "
			<< attackPosition.x << ", "
			<< attackPosition.y
			<< '\n';

		unit.SetMoveTarget(attackPosition);
	}
}

Unit* CombatManager::FindNearestTarget(const Unit& attacker, const std::vector<Unit*>& possibleTargets) const
{
	Unit* nearestTarget = nullptr;
	float nearestDistance = std::numeric_limits<float>::max();

	for (Unit* target : possibleTargets)
	{
		if (!IsValidTarget(attacker, *target))
		{
			continue;
		}

		const float distance = attacker.GetDistanceTo(*target);

		if (distance < nearestDistance)
		{
			nearestDistance = distance;
			nearestTarget = target;
		}
	}

	return nearestTarget;
}
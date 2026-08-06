#include <limits>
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

	if (distance <= unit.GetAttackRange())
	{
		unit.StopMoving();
		unit.StartAttack(*nearestTarget);
	}
	else
	{
		unit.SetMoveTarget(nearestTarget->GetPosition());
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
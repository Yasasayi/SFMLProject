#include "CurrencyManager.h"

void CurrencyManager::Initialize(int initialSoul, int initialMana)
{
	soul = initialSoul;
	mana = initialMana;
}

int CurrencyManager::GetSoul() const
{
	return soul;
}

int CurrencyManager::GetMana() const
{
	return mana;
}

void CurrencyManager::AddSoul(int amount)
{
	soul += amount;
}

void CurrencyManager::AddMana(int amount)
{
	mana += amount;
}

bool CurrencyManager::SpendSoul(int amount)
{
	if (amount < 0 || soul < amount)
	{
		return false;
	}

	soul -= amount;
	return true;
}

bool CurrencyManager::SpendMana(int amount)
{
	if (amount < 0 || mana < amount)
	{
		return false;
	}
	mana -= amount;
	return true;
}
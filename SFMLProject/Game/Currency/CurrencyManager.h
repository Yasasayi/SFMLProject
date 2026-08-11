#pragma once

class CurrencyManager
{
private:
	int soul = 0;
	int mana = 0;
public:
	void Initialize(int initialSoul, int initialMana);

	int GetSoul() const;
	int GetMana() const;

	void AddSoul(int amount);
	void AddMana(int amount);

	bool SpendSoul(int amount);
	bool SpendMana(int amount);
};


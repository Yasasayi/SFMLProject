#include "Room.h"
#include "Entities/Monster/Monster.h"

Room::Room(sf::Vector2i position) : gridPosition(position), monster(nullptr), trap(nullptr) {}

const sf::Vector2i& Room::GetGridPosition() const
{
	return gridPosition;
}

bool Room::IsOpenUp() const
{
	return openUp;
}

bool Room::IsOpenDown() const
{
	return openDown;
}

bool Room::IsOpenLeft() const
{
	return openLeft;
}

bool Room::IsOpenRight() const
{
	return openRight;
}

void Room::SetOpenUp(bool open)
{
	openUp = open;
}

void Room::SetOpenDown(bool open)
{
	openDown = open;
}

void Room::SetOpenLeft(bool open)
{
	openLeft = open;
}

void Room::SetOpenRight(bool open)
{
	openRight = open;
}

bool Room::PlaceMonster(Monster& monster)
{
	if (this->monster != nullptr)
	{
		return false;
	}

	this->monster = &monster;
	 
	return true;
}

void Room::ClearMonster()
{
	monster = nullptr;
}

Monster* Room::GetMonster() const
{
	return monster;
}

Monster* Room::GetFirstAliveMonster() const
{
	if (monster == nullptr)
	{
		return nullptr;
	}

	if (!monster->IsAlive())
	{
		return nullptr;
	}

	return monster;
}

bool Room::HasMonster() const
{
	return monster != nullptr;
}

bool Room::HasAliveMonster() const
{
	return monster != nullptr && monster->IsAlive();
}

bool Room::PlaceTrap(Trap& trap)
{
	if (this->trap != nullptr)
	{
		return false;
	}

	this->trap = &trap;

	return true;
}

void Room::ClearTrap()
{
	trap = nullptr;
}

Trap* Room::GetTrap() const
{
	return trap;
}

bool Room::HasTrap() const
{
	return trap != nullptr;
}
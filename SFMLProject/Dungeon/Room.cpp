#include "Room.h"
#include "Entities/Monster/Monster.h"

Room::Room(sf::Vector2i position) : gridPosition(position) {}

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

void Room::AddMonster(Monster& monster)
{
	monsters.push_back(&monster);
}

Monster* Room::GetFirstAliveMonster() const
{
	for (const auto& monster : monsters)
	{
		if (monster->IsAlive())
		{
			return monster;
		}
	}
	return nullptr;
}

bool Room::HasAliveMonster() const
{
	for (const auto& monster : monsters)
	{
		if (monster->IsAlive())
		{
			return true;
		}
	}
	return false;
}
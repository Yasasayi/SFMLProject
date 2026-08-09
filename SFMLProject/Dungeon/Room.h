#pragma once

#include <SFML/System/Vector2.hpp>
#include <vector>

class Monster;
class Trap;

class Room // room is a node in the dungeon graph
{
private:
	sf::Vector2i gridPosition; // Position of the room in the grid

	bool openUp = false;
	bool openDown = false;
	bool openLeft = false;
	bool openRight = false;

	Monster* monster;
	Trap* trap;
public:
	explicit Room(sf::Vector2i position);

	const sf::Vector2i& GetGridPosition() const;

	bool IsOpenUp() const;
	bool IsOpenDown() const;
	bool IsOpenLeft() const;
	bool IsOpenRight() const;

	void SetOpenUp(bool open);
	void SetOpenDown(bool open);
	void SetOpenLeft(bool open);
	void SetOpenRight(bool open);

	// monster
	bool PlaceMonster(Monster& monster);
	void ClearMonster();

	Monster* GetMonster() const;
	Monster* GetFirstAliveMonster() const;

	bool HasMonster() const;
	bool HasAliveMonster() const;

	// trap
	bool PlaceTrap(Trap& trap);
	void ClearTrap();

	Trap* GetTrap() const;

	bool HasTrap() const;
};
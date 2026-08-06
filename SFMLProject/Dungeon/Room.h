#pragma once

#include <SFML/System/Vector2.hpp>
#include <vector>

class Monster;

class Room // room is a node in the dungeon graph
{
private:
	sf::Vector2i gridPosition; // Position of the room in the grid

	bool openUp = false;
	bool openDown = false;
	bool openLeft = false;
	bool openRight = false;

	std::vector<Monster*> monsters; // List of monsters in the room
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

	void AddMonster(Monster& monster);

	Monster* GetFirstAliveMonster() const;
	bool HasAliveMonster() const;
};
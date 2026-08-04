#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <optional>
#include "Dungeon/Room.h"
#include "Game/GameConfig.h"

class Dungeon
{
private:
	std::array<std::array<Room, Config::DungeonColumns>, Config::DungeonRows> rooms;
public:
	Dungeon();
	~Dungeon();

	void Render(sf::RenderTarget& window, int hoverX, int hoverY) const;
	sf::Vector2f GridToWorld(sf::Vector2i gridPosion) const;
	std::optional<sf::Vector2i> GetNextRoom(sf::Vector2i currentRoom) const;
};


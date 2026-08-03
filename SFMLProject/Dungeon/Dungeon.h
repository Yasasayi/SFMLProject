#pragma once

#include <SFML/Graphics.hpp>
#include <array>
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
};


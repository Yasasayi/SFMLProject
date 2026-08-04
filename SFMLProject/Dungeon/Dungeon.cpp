#include "Dungeon.h"

Dungeon::Dungeon() {}
Dungeon::~Dungeon() {}

void Dungeon::Render(sf::RenderTarget& window, int hoverX, int hoverY) const
{
	for (int y = 0; y < Config::DungeonRows; ++y)
	{
		for (int x = 0; x < Config::DungeonColumns; ++x)
		{
			const Room& room = rooms[y][x];

			sf::RectangleShape tile({Config::TileSize - Config::TileGap, Config::TileSize - Config::TileGap});
			tile.setPosition({ 
				Config::GridStartX + static_cast<float>(x) * Config::TileSize, 
				Config::GridStartY + static_cast<float>(y) * Config::TileSize });

			// test
			switch (room.type)
			{
			case RoomType::Empty:
				tile.setFillColor(sf::Color::Black);
				break;
			case RoomType::Test:
				tile.setFillColor(sf::Color::Green);
				break;
			default:
				tile.setFillColor(sf::Color::Red);
				break;
			}

			tile.setOutlineThickness(2.f);
			tile.setOutlineColor(sf::Color(140, 140, 150));

			// mouse hover effect
			if (x == hoverX && y == hoverY)
			{
				tile.setOutlineColor(sf::Color::Yellow);
				tile.setOutlineThickness(4.f);
			}

			window.draw(tile);
		}
	}
}

sf::Vector2f Dungeon::GridToWorld(sf::Vector2i gridPosition) const
{
	return {
		Config::GridStartX + static_cast<float>(gridPosition.x) * Config::TileSize + (Config::TileSize - Config::TileGap) / 2.f,
		Config::GridStartY + static_cast<float>(gridPosition.y) * Config::TileSize + (Config::TileSize - Config::TileGap) / 2.f
	};
}

std::optional<sf::Vector2i> Dungeon::GetNextRoom(sf::Vector2i currentRoom) const
{
	// For now, just return the next room in the row-major order
	const sf::Vector2i next{ currentRoom.x + 1, currentRoom.y };

	/*if (!IsInside(next))
	{
		return std::nullopt;
	}*/

	return next;
}
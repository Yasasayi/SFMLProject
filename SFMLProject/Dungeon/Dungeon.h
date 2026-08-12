#pragma once

#include <SFML/Graphics.hpp>
// #include <SFML/System/Vector2.hpp>
#include <vector>
#include "Dungeon/Room.h"
#include "Game/GameConfig.h"

// class Room;

class Dungeon // dungeon is graph
{
private:
	int size;

	sf::Vector2i startRoomPosition;
	sf::Vector2i bossRoomPosition;

	std::vector<std::vector<Room>> rooms; // = rooms

	sf::Texture heroSpawnRoomTexture;
	sf::Texture bossRoomTexture;

	void OpenPassage(sf::Vector2i first, sf::Vector2i second); // open passage between two rooms
	void RenderSpecialRoom(sf::RenderTarget& target, const sf::Texture& heroSpawnRoomTexture, const sf::Texture& bossRoomTexture) const;
public:
	explicit Dungeon(int size);

	void GenerateDungeon();

	sf::Vector2f GridToWorld(sf::Vector2i gridPosion) const;
	std::optional<sf::Vector2i> WorldToGrid(sf::Vector2f worldPosition) const;

	Room& GetRoom(sf::Vector2i roomPosition); // non-const version(can be called on non-const Dungeon)
	const Room& GetRoom(sf::Vector2i roomPosition) const; // const version(can be called on const Dungeon)

	bool IsValidRoom(sf::Vector2i roomPosition) const;

	int GetRoomIndex(sf::Vector2i roomPosition) const; // return the index of the room in the rooms vector
	sf::Vector2i GetRoomPosition(int index) const; // return the position of the room in the grid
	std::vector<sf::Vector2i> GetConnectedRooms(sf::Vector2i roomPosition) const;
	std::vector<sf::Vector2i> findPath(sf::Vector2i start, sf::Vector2i end) const;
	sf::Vector2f GetRoomCenter(sf::Vector2i roomPosition) const;
	
	sf::Vector2i GetStartRoom() const;
	int GetBossRoom() const;
	int GetRoomCount() const;
	int GetSize() const;

	sf::Vector2f GetBossPosition() const;
	sf::Vector2f GetHeroSpawnPosition() const;

	void ClearDungeon(); // clear the dungeon and reset the rooms
	void CloseAllPassages(); // close all passages in the dungeon

	void Render(sf::RenderTarget& target, int hoverX, int hoverY, const sf::Texture& heroSpawnRoomTexture, const sf::Texture& bossRoomTexture) const;

	bool ValidateConnections() const; // check if the dungeon is fully connected
};

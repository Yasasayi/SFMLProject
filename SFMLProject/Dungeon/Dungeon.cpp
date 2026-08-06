#include <algorithm>
#include <queue>
#include "Dungeon.h"

Dungeon::Dungeon(int size) : size(size), bossRoomPosition({ 0,0 }), rooms(size, std::vector<Room>(size, Room({ 0, 0 })))
{
	for (int y = 0; y < size; ++y)
	{
		for (int x = 0; x < size; ++x)
		{
			rooms[y][x] = Room({ x, y });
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

Room& Dungeon::GetRoom(sf::Vector2i roomPosition)
{
	if (!IsValidRoom(roomPosition))
	{
		throw std::out_of_range("Invalid room position");
	}
	return rooms[roomPosition.y][roomPosition.x];
}

const Room& Dungeon::GetRoom(sf::Vector2i roomPosition) const
{
	if (!IsValidRoom(roomPosition))
	{
		throw std::out_of_range("Invalid room position");
	}
	return rooms[roomPosition.y][roomPosition.x];
}

bool Dungeon::IsValidRoom(sf::Vector2i roomPosition) const
{
	return roomPosition.x >= 0 && roomPosition.x < Config::DungeonColumns &&
		roomPosition.y >= 0 && roomPosition.y < Config::DungeonRows;
	// config will be change to size
}

std::vector<sf::Vector2i> Dungeon::GetConnectedRooms(sf::Vector2i roomPosition) const
{
	std::vector<sf::Vector2i> connectedRooms;

	if (!IsValidRoom(roomPosition))
	{
		return connectedRooms; // Return empty if the room position is invalid
	}

	const Room& room = GetRoom(roomPosition);

	const sf::Vector2i up{ roomPosition.x, roomPosition.y - 1 };
	const sf::Vector2i down{ roomPosition.x, roomPosition.y + 1 };
	const sf::Vector2i left{ roomPosition.x - 1, roomPosition.y };
	const sf::Vector2i right{ roomPosition.x + 1, roomPosition.y };

	if (room.IsOpenUp() && IsValidRoom(up))
	{
		connectedRooms.push_back(up);
	}

	if (room.IsOpenDown() && IsValidRoom(down))
	{
		connectedRooms.push_back(down);
	}

	if (room.IsOpenLeft() && IsValidRoom(left))
	{
		connectedRooms.push_back(left);
	}

	if (room.IsOpenRight() && IsValidRoom(right))
	{
		connectedRooms.push_back(right);
	}

	return connectedRooms;
}

int Dungeon::GetRoomIndex(sf::Vector2i roomPosition) const
{
	if (!IsValidRoom(roomPosition))
	{
		throw std::out_of_range("Invalid room position");
	}

	return roomPosition.y * size + roomPosition.x;
}

sf::Vector2i Dungeon::GetRoomPosition(int index) const
{
	if (index < 0 || index >= size * size)
	{
		throw std::out_of_range("Invalid room index");
	}

	return { index % size, index / size };
}

std::vector<sf::Vector2i> Dungeon::findPath(sf::Vector2i start, sf::Vector2i end) const
{
	std::vector<sf::Vector2i> emptyPath;

	if (!IsValidRoom(start) || !IsValidRoom(end))
	{
		return emptyPath; // Return empty if start or end is invalid
	}

	const int roomCount = size * size;
	
	std::vector<bool> visited(roomCount, false);
	std::vector<sf::Vector2i> previous(roomCount, { -1, -1 });

	std::queue<sf::Vector2i> openRooms;

	openRooms.push(start);
	visited[GetRoomIndex(start)] = true;

	bool pathFound = false;

	while (!openRooms.empty())
	{
		const sf::Vector2i currentRoom = openRooms.front();
		openRooms.pop();

		if (currentRoom == end)
		{
			pathFound = true;
			break;
		}

		for (const auto& neighbor : GetConnectedRooms(currentRoom))
		{
			const int neighborIndex = GetRoomIndex(neighbor);

			if (visited[neighborIndex])
			{
				continue;
			}

			visited[neighborIndex] = true;
			previous[neighborIndex] = currentRoom;

			openRooms.push(neighbor);
		}
	}

	if (!pathFound)
	{
		return emptyPath; // Return empty if no path found
	}

	std::vector<sf::Vector2i> path;
	sf::Vector2i current = end;

	while (current != start)
	{
		path.push_back(current);
		current = previous[GetRoomIndex(current)];
	}

	path.push_back(start);
	std::reverse(path.begin(), path.end());

	return path;
}

sf::Vector2f Dungeon::GetRoomCenter(sf::Vector2i roomPosition) const
{
	return GridToWorld(roomPosition);
	// return { dungeonOrigin.x + roomPosition.x * width + width / 2.f, dungeonOrigin.y + roomPosition.y * height + height / 2.f };
}

int Dungeon::GetBossRoom() const
{
	return GetRoomIndex(bossRoomPosition);
}

int Dungeon::GetRoomCount() const
{
	return size * size;
}
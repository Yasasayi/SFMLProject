#include <queue>
#include <algorithm>
#include "ExplorationManager.h"
#include "Dungeon/Dungeon.h"

std::optional<sf::Vector2i> ExplorationManager::TryReserveExit(std::uint32_t heroId, sf::Vector2i currentRoom, const Dungeon& dungeon)
{
	const int currentIndex = dungeon.GetRoomIndex(currentRoom);

	heroReservations.erase(heroId); // Remove any previous reservation for this hero

	std::vector<int> availableRooms;

	for (int neighborIndex : unexploredNeighbors[currentIndex])
	{
		if (roomStates[neighborIndex] != ExplorationState::Unknown || IsRoomReserved(neighborIndex))
		{
			continue;
		}

		availableRooms.push_back(neighborIndex);
	}

	if (availableRooms.empty())
	{
		return std::nullopt; // No available rooms to reserve
	}

	const int selectedIndex = availableRooms[Random::Range(0, static_cast<int>(availableRooms.size()) - 1)];
	heroReservations[heroId] = selectedIndex;

	return dungeon.GetRoomPosition(selectedIndex);
}

void ExplorationManager::ConfirmArrival(std::uint32_t heroId, sf::Vector2i fromRoom, sf::Vector2i arrivedRoom, const Dungeon& dungeon)
{
	const int fromIndex = dungeon.GetRoomIndex(fromRoom);
	const int arrivedIndex = dungeon.GetRoomIndex(arrivedRoom);
	auto& unexplored = unexploredNeighbors[fromIndex];
	
	// roomStates[arrivedIndex] = ExplorationState::Discovered;

	std::erase(unexplored, arrivedIndex);

	heroReservations.erase(heroId);

	DiscoverRoom(arrivedRoom, dungeon);

	if (arrivedIndex == dungeon.GetBossRoom())
	{
		bossFound = true;
		bossRoomIndex = arrivedIndex;
	}

	if (unexplored.empty())
	{
		roomStates[fromIndex] = ExplorationState::Exhausted;
	}
}

std::vector<sf::Vector2i> ExplorationManager::FindPathToNearestFrontier(sf::Vector2i startRoom, const Dungeon& dungeon) const
{
	const int startIndex = dungeon.GetRoomIndex(startRoom);
	const int roomCount = dungeon.GetRoomCount();

	std::queue<int> open;
	std::vector<bool> visited(roomCount, false);
	std::vector<int> previous(roomCount, -1);
	open.push(startIndex);
	visited[startIndex] = true;

	int destination = -1;

	while (!open.empty())
	{
		const int currentIndex = open.front();
		open.pop();

		bool hasAvailableExit = false;

		for (const int neighborIndex : unexploredNeighbors[currentIndex])
		{
			if (roomStates[neighborIndex] == ExplorationState::Unknown && !IsRoomReserved(neighborIndex))
			{
				hasAvailableExit = true;
				break;
			}
		}

		if (hasAvailableExit)
		{
			destination = currentIndex;
			break;
		}

		const sf::Vector2i currentRoom = dungeon.GetRoomPosition(currentIndex);

		for (const auto& neighbor : dungeon.GetConnectedRooms(currentRoom))
		{
			const int neighborIndex = dungeon.GetRoomIndex(neighbor);

			if (roomStates[neighborIndex] == ExplorationState::Unknown || visited[neighborIndex])
			{
				continue;
			}

			visited[neighborIndex] = true;
			previous[neighborIndex] = currentIndex;
			open.push(neighborIndex);
		}
	}

	if (destination == -1)
	{
		return {}; // No path found
	}

	std::vector<sf::Vector2i> path;

	for (int current = destination; current != -1; current = previous[current])
	{
		path.push_back(dungeon.GetRoomPosition(current));

		if (current == startIndex)
		{
			break;
		}
	}

	std::reverse(path.begin(), path.end());

	return path;
}

void ExplorationManager::CancelReservation(std::uint32_t heroId)
{
	heroReservations.erase(heroId);
}

bool ExplorationManager::HasFoundBossRoom() const
{
	return bossFound;
}

void ExplorationManager::Reset(sf::Vector2i startRoom, const Dungeon& dungeon)
{
	if (!dungeon.IsValidRoom(startRoom))
	{
		throw std::runtime_error("Invalid start room position for exploration reset.");
	}

	const int roomCount = dungeon.GetRoomCount();

	roomStates.assign(roomCount, ExplorationState::Unknown);
	unexploredNeighbors.assign(roomCount, std::vector<int>());
	heroReservations.clear();

	bossFound = false;
	bossRoomIndex = -1;

	DiscoverRoom(startRoom, dungeon);

	if (dungeon.GetRoomIndex(startRoom) == dungeon.GetBossRoom())
	{
		bossFound = true;
		bossRoomIndex = dungeon.GetRoomIndex(startRoom);
	}
}

void ExplorationManager::DiscoverRoom(sf::Vector2i roomPosition, const Dungeon& dungeon)
{
	const int roomIndex = dungeon.GetRoomIndex(roomPosition);

	if (roomStates[roomIndex] != ExplorationState::Unknown)
	{
		return; // Room already discovered
	}

	roomStates[roomIndex] = ExplorationState::Discovered;

	auto& unexplored = unexploredNeighbors[roomIndex];

	unexplored.clear();

	for (const auto& neighbor : dungeon.GetConnectedRooms(roomPosition))
	{
		const int neighborIndex = dungeon.GetRoomIndex(neighbor);

		if (roomStates[neighborIndex] == ExplorationState::Unknown)
		{
			unexplored.push_back(neighborIndex);
		}
	}

	if (unexplored.empty())
	{
		roomStates[roomIndex] = ExplorationState::Exhausted;
	}
}

bool ExplorationManager::IsRoomReserved(int roomIndex) const
{
	for (const auto& [heroId, reservedRoom] : heroReservations)
	{
		if (reservedRoom == roomIndex)
		{
			return true;
		}
	}
	return false;
}

std::vector<sf::Vector2i> ExplorationManager::FindPathToBossRoom(sf::Vector2i startRoom, const Dungeon& dungeon) const
{
	if (!bossFound || bossRoomIndex < 0)
	{
		return {}; // Boss room not found
	}

	const int startIndex = dungeon.GetRoomIndex(startRoom);
	const int roomCount = dungeon.GetRoomCount();

	if (roomStates[startIndex] == ExplorationState::Unknown)
	{
		return {}; // Start room is unknown, cannot find path
	}

	std::queue<int> open;
	std::vector<bool> visited(roomCount, false);
	std::vector<int> previous(roomCount, -1);

	open.push(startIndex);
	visited[startIndex] = true;

	bool pathFound = false;

	while (!open.empty())
	{
		const int currentIndex = open.front();
		open.pop();

		if (currentIndex == bossRoomIndex)
		{
			pathFound = true;
			break;
		}

		const sf::Vector2i currentRoom = dungeon.GetRoomPosition(currentIndex);

		for (const auto& neighbor : dungeon.GetConnectedRooms(currentRoom))
		{
			const int neighborIndex = dungeon.GetRoomIndex(neighbor);

			if (visited[neighborIndex] || roomStates[neighborIndex] == ExplorationState::Unknown)
			{
				continue;
			}

			visited[neighborIndex] = true;
			previous[neighborIndex] = currentIndex;
			open.push(neighborIndex);
		}
	}

	if (!pathFound)
	{
		return {}; // No path found to boss room
	}

	std::vector<sf::Vector2i> path;

	for (int current = bossRoomIndex; current != -1; current = previous[current])
	{
		path.push_back(dungeon.GetRoomPosition(current));

		if (current == startIndex)
		{
			break;
		}
	}

	if (path.empty() || path.back() != startRoom)
	{
		return {}; // Path does not lead back to start room
	}

	std::reverse(path.begin(), path.end());

	return path;
}

std::optional<sf::Vector2i>
ExplorationManager::FindReservedExit(
	sf::Vector2i currentRoom,
	const Dungeon& dungeon) const
{
	const int currentIndex =
		dungeon.GetRoomIndex(
			currentRoom
		);

	for (const int neighborIndex :
	unexploredNeighbors[currentIndex])
	{
		if (roomStates[neighborIndex] !=
			ExplorationState::Unknown)
		{
			continue;
		}

		if (!IsRoomReserved(
			neighborIndex))
		{
			continue;
		}

		return
			dungeon.GetRoomPosition(
				neighborIndex
			);
	}

	return std::nullopt;
}
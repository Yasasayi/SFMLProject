#pragma once

#include <SFML/System/Vector2.hpp>
#include <optional>
#include <random>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "Utils/Random.h"

class Dungeon;

enum class ExplorationState
{
	Unknown,
	Discovered,
	Exhausted
};

struct Passage
{
    sf::Vector2i from;
    sf::Vector2i to;

    bool explored = false;
    bool reserved = false;

    std::uint32_t reservedHeroId = 0;
};

class ExplorationManager
{
private:
	std::vector<ExplorationState> roomStates;
    std::vector<std::vector<int>> unexploredNeighbors;
	std::unordered_map<std::uint32_t, int> heroReservations;

    bool bossFound = false;
	int bossRoomIndex = -1;

	void DiscoverRoom(sf::Vector2i roomPosition, const Dungeon& dungeon);
	bool IsRoomReserved(int roomIndex) const;
public:
	void Reset(sf::Vector2i startRoom, const Dungeon& dungeon);
	std::optional<sf::Vector2i> TryReserveExit(std::uint32_t heroId, sf::Vector2i currentRoom, const Dungeon& dungeon);
	void ConfirmArrival(std::uint32_t heroId, sf::Vector2i fromRoom, sf::Vector2i arrivedRoom, const Dungeon& dungeon);
	void CancelReservation(std::uint32_t heroId);
	std::vector<sf::Vector2i> FindPathToNearestFrontier(sf::Vector2i startRoom, const Dungeon& dungeon) const;
	std::vector<sf::Vector2i> FindPathToBossRoom(sf::Vector2i startRoom, const Dungeon& dungeon) const;
	bool HasFoundBossRoom() const;
	std::optional<sf::Vector2i>
		FindReservedExit(
			sf::Vector2i currentRoom,
			const Dungeon& dungeon
		) const;
};


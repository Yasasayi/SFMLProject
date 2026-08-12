#include <algorithm>
#include <queue>
#include <stdexcept>
#include <array>
#include <iostream>
#include <stack>
#include "Dungeon.h"
#include "Utils/Random.h"

Dungeon::Dungeon(int size) : size(size), startRoomPosition({ size - 1, size / 2 }), bossRoomPosition({0, size / 2}), rooms(size, std::vector<Room>(size, Room({0, 0})))
{
	if (size <= 0)
	{
		throw std::invalid_argument("Dungeon size must be positive");
	}

	for (int y = 0; y < size; ++y)
	{
		for (int x = 0; x < size; ++x)
		{
			rooms[y][x] = Room({ x, y });
		}
	}

	//GenerateDungeon();
}

void Dungeon::OpenPassage(sf::Vector2i first, sf::Vector2i second)
{
	if (!IsValidRoom(first) || !IsValidRoom(second))
	{
		throw std::out_of_range("Invalid room position");
	}

	const sf::Vector2i diff = second - first;

	Room& firstRoom = GetRoom(first);
	Room& secondRoom = GetRoom(second);

	if (diff == sf::Vector2i{0, -1})
	{
		firstRoom.SetOpenUp(true);
		secondRoom.SetOpenDown(true);
	}
	else if (diff == sf::Vector2i{0, 1})
	{
		firstRoom.SetOpenDown(true);
		secondRoom.SetOpenUp(true);
	}
	else if (diff == sf::Vector2i{-1, 0})
	{
		firstRoom.SetOpenLeft(true);
		secondRoom.SetOpenRight(true);
	}
	else if (diff == sf::Vector2i{1, 0})
	{
		firstRoom.SetOpenRight(true);
		secondRoom.SetOpenLeft(true);
	}
	else
	{
		throw std::invalid_argument("Rooms are not adjacent");
	}
}

void Dungeon::GenerateDungeon()
{
	if (size != 10)
	{
		throw std::logic_error(
			"GenerateDungeon requires size 10."
		);
	}

	startRoomPosition = { 9, 5 };
	bossRoomPosition = { 0, 5 };

	constexpr int MinPathLength = 25;
	constexpr int MaxPathLength = 50;

	constexpr int MaxGenerateAttempts = 100;

	std::random_device randomDevice;
	std::mt19937 randomEngine(randomDevice());

	const std::array<sf::Vector2i, 4> directions{
		sf::Vector2i{ 0, -1 },
		sf::Vector2i{ 0, 1 },
		sf::Vector2i{ -1, 0 },
		sf::Vector2i{ 1, 0 }
	};

	for (int attempt = 1; attempt <= MaxGenerateAttempts; ++attempt)
	{
		CloseAllPassages();

		const int roomCount =
			GetRoomCount();

		std::vector<bool> visited(
			roomCount,
			false
		);

		std::vector<sf::Vector2i> stack;

		stack.reserve(roomCount);

		stack.push_back(startRoomPosition);

		visited[GetRoomIndex(startRoomPosition)] = true;

		int openedPassageCount = 0;

		while (!stack.empty())
		{
			const sf::Vector2i current =
				stack.back();

			std::vector<sf::Vector2i>
				candidates;

			for (const sf::Vector2i& direction : directions)
			{
				const sf::Vector2i neighbor = current + direction;

				if (!IsValidRoom(neighbor))
				{
					continue;
				}

				const int neighborIndex =
					GetRoomIndex(
						neighbor
					);

				if (visited[neighborIndex])
				{
					continue;
				}

				candidates.push_back(
					neighbor
				);
			}

			if (candidates.empty())
			{
				stack.pop_back();
				continue;
			}

			std::shuffle(
				candidates.begin(),
				candidates.end(),
				randomEngine
			);

			const sf::Vector2i selected =
				candidates.front();

			OpenPassage(
				current,
				selected
			);

			visited[
				GetRoomIndex(
					selected
				)
			] = true;

			stack.push_back(
				selected
			);

			++openedPassageCount;
		}

		const std::vector<sf::Vector2i>
			bossPath =
			findPath(
				startRoomPosition,
				bossRoomPosition
			);

		if (bossPath.empty())
		{
			std::cout
				<< "[Dungeon] Attempt "
				<< attempt
				<< " failed: no boss path.\n";

			continue;
		}
		const int pathLength =
			static_cast<int>(
				bossPath.size()
				) - 1;

		std::cout
			<< "[Dungeon] Attempt "
			<< attempt
			<< " | Boss path length: "
			<< pathLength
			<< '\n';

		if (pathLength < MinPathLength || pathLength > MaxPathLength)
		{
			continue;
		}

		if (!ValidateConnections())
		{
			std::cout
				<< "[Dungeon] Invalid connections. "
				<< "Regenerating...\n";

			continue;
		}

		std::cout
			<< "[Dungeon] Generation success.\n"
			<< "Path length: "
			<< pathLength
			<< '\n'
			<< "Opened passages: "
			<< openedPassageCount
			<< '\n'
			<< "Attempts: "
			<< attempt
			<< '\n';

		return;
	}

	throw std::runtime_error(
		"Failed to generate dungeon "
		"within path length range."
	);
}

sf::Vector2f Dungeon::GridToWorld(sf::Vector2i gridPosition) const
{
	return {
		Config::GridStartX + static_cast<float>(gridPosition.x) * Config::TileSize + (Config::TileSize - Config::TileGap) / 2.f,
		Config::GridStartY + static_cast<float>(gridPosition.y) * Config::TileSize + (Config::TileSize - Config::TileGap) / 2.f
	};
}

std::optional<sf::Vector2i> Dungeon::WorldToGrid(sf::Vector2f worldPosition) const
{
	const float localX = worldPosition.x - Config::GridStartX;

	const float localY = worldPosition.y - Config::GridStartY;

	if (localX < 0.f || localY < 0.f)
	{
		return std::nullopt;
	}

	const sf::Vector2i roomPosition
	{
		static_cast<int>(localX / Config::TileSize),
		static_cast<int>(localY / Config::TileSize)
	};

	if (!IsValidRoom(roomPosition))
	{
		return std::nullopt;
	}

	return roomPosition;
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
	return roomPosition.x >= 0 && roomPosition.x < size && roomPosition.y >= 0 && roomPosition.y < size;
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

std::vector<sf::Vector2i> Dungeon::findPath(sf::Vector2i start, sf::Vector2i end) const // bfs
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

sf::Vector2i Dungeon::GetStartRoom() const
{
	return startRoomPosition;
}

int Dungeon::GetBossRoom() const
{
	return GetRoomIndex(bossRoomPosition);
}

int Dungeon::GetRoomCount() const
{
	return size * size;
}

bool Dungeon::ValidateConnections() const
{
	if (!IsValidRoom(startRoomPosition))
	{
		std::cerr
			<< "Invalid start room: ("
			<< startRoomPosition.x << ", "
			<< startRoomPosition.y << ")\n";

		return false;
	}

	const int roomCount = GetRoomCount();

	std::vector<bool> visited(
		roomCount,
		false
	);

	std::queue<sf::Vector2i> open;

	open.push(startRoomPosition);
	visited[GetRoomIndex(startRoomPosition)] = true;

	int visitedCount = 0;

	while (!open.empty())
	{
		const sf::Vector2i current =
			open.front();

		open.pop();
		++visitedCount;

		const auto connectedRooms =
			GetConnectedRooms(current);

		std::cout
			<< "Validate room ("
			<< current.x << ", "
			<< current.y << "), connections: "
			<< connectedRooms.size()
			<< '\n';

		for (const sf::Vector2i& neighbor :
			connectedRooms)
		{
			if (!IsValidRoom(neighbor))
			{
				std::cerr
					<< "Invalid connected room from ("
					<< current.x << ", "
					<< current.y << ") to ("
					<< neighbor.x << ", "
					<< neighbor.y << ")\n";

				continue;
			}

			const int neighborIndex =
				GetRoomIndex(neighbor);

			if (visited[neighborIndex])
			{
				continue;
			}

			visited[neighborIndex] = true;
			open.push(neighbor);
		}
	}

	std::cout
		<< "Reachable rooms: "
		<< visitedCount
		<< " / "
		<< roomCount
		<< '\n';

	for (int index = 0;
		index < roomCount;
		++index)
	{
		if (visited[index])
		{
			continue;
		}

		const sf::Vector2i room =
			GetRoomPosition(index);

		std::cerr
			<< "Unreachable room: ("
			<< room.x << ", "
			<< room.y << ")\n";
	}

	return visitedCount == roomCount;
}

int Dungeon::GetSize() const
{
	return size;
}

void Dungeon::Render(sf::RenderTarget& target, int hoverX, int hoverY, const sf::Texture& heroSpawnRoomTexture, const sf::Texture& bossRoomTexture) const
{
	const float roomSize = Config::TileSize - Config::TileGap;

	const float passageThickness = roomSize * 0.38f;
	const float roomOutlineThickness = 8.f;

	const sf::Color wallColor = sf::Color::Transparent;
	const sf::Color floorColor = sf::Color(120, 120, 120, 120);
	const sf::Color hoverWallColor = sf::Color(80, 80, 95, 80);
	const sf::Color hoverFloorColor = sf::Color(190, 190, 200, 180);

	for (int y = 0; y < size; ++y)
	{
		for (int x = 0; x < size; ++x)
		{
			// draw passages
			const sf::Vector2i roomPosition{ x, y };
			const Room& room = GetRoom(roomPosition);
			const sf::Vector2f center = GetRoomCenter(roomPosition);

			if (room.IsOpenRight())
			{
				const sf::Vector2i rightPosition{ x + 1, y };

				if (IsValidRoom(rightPosition))
				{
					const sf::Vector2f rightCenter = GetRoomCenter(rightPosition);
					const float startX = center.x + roomSize * 0.5f;
					const float endX = rightCenter.x - roomSize * 0.5f;
					const float length = endX - startX;

					sf::RectangleShape passage({ length, passageThickness });

					passage.setOrigin({ 0.f, passageThickness * 0.5f });
					passage.setPosition({ startX, center.y });
					passage.setFillColor(floorColor);

					target.draw(passage);
				}
			}

			if (room.IsOpenDown())
			{
				const sf::Vector2i downPosition{ x, y + 1 };

				if (IsValidRoom(downPosition))
				{
					const sf::Vector2f downCenter = GetRoomCenter(downPosition);
					const float startY = center.y + roomSize * 0.5f;
					const float endY = downCenter.y - roomSize * 0.5f;
					const float length = endY - startY;

					sf::RectangleShape passage({ passageThickness, length });

					passage.setOrigin({ passageThickness * 0.5f, 0.f });
					passage.setPosition({ center.x, startY });
					passage.setFillColor(floorColor);

					target.draw(passage);
				}
			}
		}
	}
	// path to boss room
	{
		const sf::Vector2f bossEntranceCenter = GetRoomCenter(bossRoomPosition);
		const sf::Vector2f bossCenter = GetBossPosition();
		
		const float bossRoomSize = Config::TileSize * 2.5f;

		const float startX = bossEntranceCenter.x - roomSize * 0.5f;
		const float endX = bossCenter.x + bossRoomSize * 0.5f;
		const float length = startX - endX;

		if (length > 0.f)
		{
			sf::RectangleShape passage({ length, passageThickness });

			passage.setOrigin({ 0.f, passageThickness * 0.5f });
			passage.setPosition({ endX, bossEntranceCenter.y });
			passage.setFillColor(floorColor);

			target.draw(passage);
		}
	}
	// path to dungeon from hero spawn room
	{
		const sf::Vector2f heroEntranceCenter = GetRoomCenter(startRoomPosition);
		const sf::Vector2f heroCenter = GetHeroSpawnPosition();

		const float heroRoomSize = Config::TileSize * 2.5f;

		const float startX = heroEntranceCenter.x + roomSize * 0.5f;
		const float endX = heroCenter.x - heroRoomSize * 0.5f;
		const float length = endX - startX;

		if (length > 0.f)
		{
			sf::RectangleShape passage({ length, passageThickness });

			passage.setOrigin({ 0.f, passageThickness * 0.5f });
			passage.setPosition({ startX, heroEntranceCenter.y });
			passage.setFillColor(floorColor);

			target.draw(passage);
		}
	}

	// draw rooms
	for (int y = 0; y < size; ++y)
	{
		for (int x = 0; x < size; ++x)
		{
			const sf::Vector2i roomPosition{ x, y };
			const Room& room = GetRoom(roomPosition);

			const sf::Vector2f center = GetRoomCenter(roomPosition);

			const float halfRoom = roomSize * 0.5f;

			const bool hovered =
				x == hoverX &&
				y == hoverY;

			const sf::Color currentWallColor =
				hovered
				? hoverWallColor
				: wallColor;

			const sf::Color currentFloorColor =
				hovered
				? hoverFloorColor
				: floorColor;

			sf::RectangleShape roomShape({ roomSize, roomSize });

			roomShape.setOrigin({ halfRoom, halfRoom });
			roomShape.setPosition(center);
			roomShape.setFillColor(currentWallColor);

			roomShape.setOutlineThickness(hovered ? roomOutlineThickness + 4.f : roomOutlineThickness);
			roomShape.setOutlineColor(hovered ? sf::Color(230, 210, 120) : sf::Color( 100, 100, 100 ));

			target.draw(roomShape);

			// draw path in room
			sf::RectangleShape centerFloor({ passageThickness, passageThickness });

			centerFloor.setOrigin({ passageThickness * 0.5f, passageThickness * 0.5f });
			centerFloor.setPosition(center);
			centerFloor.setFillColor(currentFloorColor);

			target.draw(centerFloor);

			if (room.IsOpenUp())
			{
				sf::RectangleShape upFloor({ passageThickness, halfRoom });

				upFloor.setOrigin({ passageThickness * 0.5f, halfRoom });
				upFloor.setPosition(center);
				upFloor.setFillColor(currentFloorColor);

				target.draw(upFloor);
			}

			if (room.IsOpenDown())
			{
				sf::RectangleShape downFloor({ passageThickness, halfRoom });

				downFloor.setOrigin({ passageThickness * 0.5f, 0.f });
				downFloor.setPosition(center);
				downFloor.setFillColor(currentFloorColor);

				target.draw(downFloor);
			}

			if (room.IsOpenLeft() || roomPosition == bossRoomPosition)
			{
				sf::RectangleShape leftFloor({ halfRoom, passageThickness });

				leftFloor.setOrigin({ halfRoom, passageThickness * 0.5f });
				leftFloor.setPosition(center);
				leftFloor.setFillColor(currentFloorColor);

				target.draw(leftFloor);
			}

			if (room.IsOpenRight() || roomPosition == startRoomPosition)
			{
				sf::RectangleShape rightFloor({ halfRoom, passageThickness });

				rightFloor.setOrigin({ 0.f, passageThickness * 0.5f });
				rightFloor.setPosition(center);
				rightFloor.setFillColor(currentFloorColor);

				target.draw(rightFloor);
			}
		}
	}

	RenderSpecialRoom(target, heroSpawnRoomTexture, bossRoomTexture);
}

sf::Vector2f Dungeon::GetBossPosition() const
{
	sf::Vector2f position = GetRoomCenter(bossRoomPosition);
	position.x -= Config::TileSize * 5.f;

	return position;
}

sf::Vector2f Dungeon::GetHeroSpawnPosition() const
{
	sf::Vector2f position = GetRoomCenter(startRoomPosition);
	position.x += Config::TileSize * 5.f;

	return position;
}

void Dungeon::RenderSpecialRoom(sf::RenderTarget& target, const sf::Texture& heroSpawnRoomTexture, const sf::Texture& bossRoomTexture) const
{
	const float specialRoomSize = Config::TileSize;

	// Boss Room
	{
		sf::Sprite sprite(bossRoomTexture);

		const sf::Vector2u textureSize = bossRoomTexture.getSize();

		sprite.setOrigin({
			textureSize.x * 0.5f,
			textureSize.y * 0.5f
			});

		sprite.setScale({
			specialRoomSize / static_cast<float>(textureSize.x) * 2.5f,
			specialRoomSize / static_cast<float>(textureSize.y) * 2.5f
			});

		sprite.setPosition(GetBossPosition());

		target.draw(sprite);
	}

	// Hero Spawn Room
	{
		sf::Sprite sprite(heroSpawnRoomTexture);

		const sf::Vector2u textureSize = heroSpawnRoomTexture.getSize();

		sprite.setOrigin({
			textureSize.x * 0.5f,
			textureSize.y * 0.5f
			});

		sprite.setScale({
			specialRoomSize / static_cast<float>(textureSize.x) * 2.5f,
			specialRoomSize / static_cast<float>(textureSize.y) * 2.5f
			});

		sprite.setPosition(GetHeroSpawnPosition());

		target.draw(sprite);
	}
}

void Dungeon::ClearDungeon()
{
	for (int y = 0; y < size; ++y)
	{
		for (int x = 0; x < size; ++x)
		{
			Room& room = GetRoom({ x, y });

			room.ClearMonster();
			room.ClearTrap();
		}
	}
}

void Dungeon::CloseAllPassages()
{
	for (int y = 0; y < size; ++y)
	{
		for (int x = 0; x < size; ++x)
		{
			Room& room = GetRoom({ x, y });
			room.SetOpenUp(false);
			room.SetOpenDown(false);
			room.SetOpenLeft(false);
			room.SetOpenRight(false);
		}
	}
}
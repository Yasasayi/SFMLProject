#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game/Game.h"
#include "Game/GameConfig.h"

Game::Game() : 
	window(sf::VideoMode({ Config::WindowWidth, Config::WindowHeight }), "Dungeon Maker"), dungeon(10) // temp size = 10
{
	heroDataLoader.LoadFromFile("Data/Entities/heroes.json");
	darkLordDataLoader.LoadFromFile("Data/Entities/dark_lords.json");

	explorationManager.Reset(dungeon.GetStartRoom(), dungeon); // Reset exploration manager with the starting room

	SpawnDarkLord(); // Spawn the Dark Lord at the beginning of the game

	// init camera controller
	cameraController.Initialize(window.getDefaultView());
	if (darkLord.has_value())
	{
		cameraController.SetCenter(darkLord->GetPosition());
	}

	// init currency
	currencyManager.Initialize(100); // test initial currency
}
Game::~Game() {}

void Game::Run()
{
	sf::Clock clock;

	PrintDungeonConnections(); // for debug
	PrintTestPath(); // for debug

	while (window.isOpen())
	{
		const float deltaTime = clock.restart().asSeconds();

		ProcessEvents();
		Update(deltaTime);
		Render();
	}
}

void Game::Render()
{
	window.clear();
	window.setView(cameraController.GetView());

	// render dungeon, hero and etc...
	dungeon.Render(window, -1, -1); // For now, no hover effect
	if (darkLord.has_value())
	{
		darkLord->Render(window);
	}

	for (auto& hero : heroes)
	{
		hero.Render(window);
	}

	window.setView(window.getDefaultView());
	window.display();
}

void Game::ProcessEvents()
{ 
	while (const auto event = window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			window.close();
		}

		if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>())
		{
			cameraController.HandleZoom(wheel->delta);
		}
	}
}

void Game::Update(float deltaTime)
{
	// update dungeon, hero and etc...
	
	// spawn heroes(wave)
	if (const auto spawnHeroId = waveManager.Update(deltaTime))
	{
		SpawnHero(spawnHeroId.value());
	}

	for (auto& hero : heroes)
	{
		UpdateHero(hero, deltaTime);
	}
	UpdateVillains(deltaTime);

	ProcessDeadHeroes(); // Process dead heroes and reward currency

	cameraController.Update(deltaTime);
}

void Game::SpawnHero(const std::string& heroTypeId)
{
	if (!heroDataLoader.Contains(heroTypeId))
	{
		throw std::runtime_error("Hero ID not found: " + heroTypeId);
	}

	const UnitData& data = heroDataLoader.GetHeroData(heroTypeId);
	const sf::Texture& idleTexture = textureManager.GetTexture(data.idleTexturePath);
	const sf::Texture& moveTexture = textureManager.GetTexture(data.moveTexturePath);
	const sf::Texture& attackTexture = textureManager.GetTexture(data.attackTexturePath);
	const sf::Texture& effectTexture = textureManager.GetTexture(data.effectTexturePath);

	const sf::Vector2f spawnPosition = dungeon.GetRoomCenter(dungeon.GetStartRoom());

	heroes.emplace_back(data, idleTexture, moveTexture, attackTexture, effectTexture, spawnPosition);

	Hero& newHero = heroes.back();

	newHero.SetId(nextHeroId++);
	newHero.SetCurrentRoom(dungeon.GetStartRoom());
}

void Game::SpawnHero(const std::string& heroId, sf::Vector2f position)
{
	if (!heroDataLoader.Contains(heroId))
	{
		throw std::runtime_error("Hero ID not found: " + heroId);
	}

	const UnitData& data = heroDataLoader.GetHeroData(heroId);
	const sf::Texture& idleTexture = textureManager.GetTexture(data.idleTexturePath);
	const sf::Texture& moveTexture = textureManager.GetTexture(data.moveTexturePath);
	const sf::Texture& attackTexture = textureManager.GetTexture(data.attackTexturePath);
	const sf::Texture& effectTexture = textureManager.GetTexture(data.effectTexturePath);

	heroes.emplace_back(data, idleTexture, moveTexture, attackTexture, effectTexture, position);
}

void Game::SpawnDarkLord()
{
	if (darkLord.has_value())
	{
		return; // Dark Lord already exists
	}
	const std::string darkLordId = "little_elizabeth"; // Assuming a single Dark Lord ID for now
	if (!darkLordDataLoader.Contains(darkLordId))
	{
		throw std::runtime_error("Dark Lord ID not found: " + darkLordId);
	}

	const UnitData& data = darkLordDataLoader.GetDarkLordData(darkLordId);
	const sf::Texture& idleTexture = textureManager.GetTexture(data.idleTexturePath);
	const sf::Texture& moveTexture = textureManager.GetTexture(data.moveTexturePath);
	const sf::Texture& attackTexture = textureManager.GetTexture(data.attackTexturePath);
	const sf::Texture& effectTexture = textureManager.GetTexture(data.effectTexturePath);

	const sf::Vector2i bossRoom = dungeon.GetRoomPosition(dungeon.GetBossRoom());
	sf::Vector2f bossPosition = dungeon.GetRoomCenter(bossRoom);
	bossPosition.x -= Config::TileSize;

	darkLord.emplace(data, idleTexture, moveTexture, attackTexture, effectTexture, bossPosition);

	darkLord->SetCurrentRoom(bossRoom);
}

void Game::PrepareHeroNavigation(Hero& hero)
{
	auto roomPosition = hero.GetCurrentRoom();

	if (!hero.NeedNavigationPath() || dungeon.GetRoom(roomPosition).HasAliveMonster())
	{
		return;
	}

	if (explorationManager.HasFoundBossRoom())
	{
		auto path = explorationManager.FindPathToBossRoom(roomPosition, dungeon);

		if (!path.empty())
		{
			hero.SetNavigationPath(std::move(path));
			hero.PrepareNextRoom(dungeon);
		}

		return;
	}

	const auto reservedRoom = explorationManager.TryReserveExit(hero.GetId(), roomPosition, dungeon);

	if (reservedRoom.has_value())
	{
		hero.SetNavigationPath({ roomPosition, reservedRoom.value() });
		hero.PrepareNextRoom(dungeon);

		return;
	}

	auto path = explorationManager.FindPathToNearestFrontier(roomPosition, dungeon);

	if (!path.empty())
	{
		hero.SetNavigationPath(std::move(path));
		hero.PrepareNextRoom(dungeon);
	}
}

void Game::UpdateHero(Hero& hero, float deltaTime)
{
	if (!hero.IsAlive())
	{
		// explorationManager.CancelReservation(hero.GetId());

		return;
	}

	const sf::Vector2i currentRoomPosition = hero.GetCurrentRoom();
	Room& currentRoom = dungeon.GetRoom(currentRoomPosition);

	std::vector<Unit*> possibleTargets;

	if (Monster* monster = currentRoom.GetFirstAliveMonster())
	{
		possibleTargets.push_back(monster);
	}

	if (darkLord.has_value() && darkLord->IsAlive() 
		&& dungeon.GetRoomIndex(currentRoomPosition) == dungeon.GetBossRoom())
	{
		possibleTargets.push_back(&darkLord.value());
	}

	if (!possibleTargets.empty())
	{
		combatManager.UpdateUnit(hero, possibleTargets);
		hero.Update(deltaTime, dungeon);

		return;
	}

	PrepareHeroNavigation(hero);

	const sf::Vector2i previousRoom = hero.GetCurrentRoom();

	hero.Update(deltaTime, dungeon);

	if (!hero.CheckRoomArrival())
	{
		return;
	}

	const sf::Vector2i arrivedRoom = hero.GetCurrentRoom();

	explorationManager.ConfirmArrival(hero.GetId(), previousRoom, arrivedRoom, dungeon);

	std::cout
		<< "Hero " << hero.GetId()
		<< ": ("
		<< previousRoom.x << ", "
		<< previousRoom.y << ") -> ("
		<< arrivedRoom.x << ", "
		<< arrivedRoom.y << ")\n";

	if (arrivedRoom == dungeon.GetRoomPosition(dungeon.GetBossRoom()))
	{
		std::cout << "Hero " << hero.GetId() << " has reached the boss room!\n";
	}

	if (hero.HasNavigationPath())
	{
		hero.PrepareNextRoom(dungeon);
	}
}

void Game::UpdateVillains(float deltaTime)
{
	std::vector<Unit*> possibleTargets;

	for (Hero& hero : heroes)
	{
		if (hero.IsAlive())
		{
			possibleTargets.push_back(&hero);
		}
	}

	for (Hero& hero : heroes)
	{
		if (!hero.IsAlive())
		{
			continue;
		}

		Room& currentRoom = dungeon.GetRoom(hero.GetCurrentRoom());
		Monster* monster = currentRoom.GetFirstAliveMonster();

		if (monster == nullptr)
		{
			continue;
		}

		combatManager.UpdateUnit(*monster, possibleTargets);
		monster->Update(deltaTime, dungeon);
	}

	if (darkLord.has_value() && darkLord->IsAlive())
	{
		combatManager.UpdateUnit(*darkLord, possibleTargets);
		darkLord->Update(deltaTime, dungeon);
	}
}

void Game::ProcessDeadHeroes()
{
	for (const Hero& hero : heroes)
	{
		if (hero.IsAlive() || rewardedHeroIds.contains(hero.GetId()))
		{
			continue;
		}

		rewardedHeroIds.insert(hero.GetId());

		explorationManager.CancelReservation(hero.GetId());

		const int soulReward = 10; // Example reward value

		currencyManager.AddSoul(soulReward);

		// debug
		std::cout << "Hero " << hero.GetId() << " defeated! +" << soulReward << " Soul\n";
	}
}

// debug functions
void Game::PrintDungeonConnections() const
{
	for (int y = 0; y < 10; ++y)
	{
		for (int x = 0; x < 10; ++x)
		{
			const sf::Vector2i room{ x, y };

			std::cout
				<< "Room ("
				<< x << ", " << y
				<< "): ";

			const auto connectedRooms =
				dungeon.GetConnectedRooms(room);

			for (const auto& connected :
				connectedRooms)
			{
				std::cout
					<< "("
					<< connected.x << ", "
					<< connected.y << ") ";
			}

			std::cout << '\n';
		}
	}
}

void Game::PrintTestPath() const
{
	const sf::Vector2i start =
		dungeon.GetStartRoom();

	const sf::Vector2i boss =
		dungeon.GetRoomPosition(
			dungeon.GetBossRoom()
		);

	const auto path =
		dungeon.findPath(start, boss);

	std::cout << "Dungeon test path: ";

	for (const auto& room : path)
	{
		std::cout
			<< "("
			<< room.x << ", "
			<< room.y << ") ";
	}

	std::cout << '\n';
}
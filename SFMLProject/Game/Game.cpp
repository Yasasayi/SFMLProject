#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game/Game.h"
#include "Game/GameConfig.h"

Game::Game() : 
	window(sf::VideoMode({ Config::WindowWidth, Config::WindowHeight }), "Dungeon Maker"), dungeon(10), // temp size = 10
	selectedPlacement(PlacementCategory::None)
{
	heroDataLoader.LoadFromFile("Data/Entities/heroes.json");
	darkLordDataLoader.LoadFromFile("Data/Entities/dark_lords.json");
	monsterDataLoader.LoadFromFile("Data/Entities/monsters.json");
	trapDataLoader.LoadFromFile("Data/Entities/traps.json");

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

	// init ui
	uiManager.Initialize("assets/font/neodgm.ttf");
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
		const float scaledDeltaTime = deltaTime * gameSpeed; // Scale deltaTime by gameSpeed

		ProcessEvents();
		Update(scaledDeltaTime);
		Render();
	}
}

void Game::Render()
{
	window.clear();
	window.setView(cameraController.GetView());

	// render dungeon, hero and etc...
	dungeon.Render(window, -1, -1); // For now, no hover effect

	for (const auto& trap : traps)
	{
		trap->Render(window);
	}

	for (const auto& monster : monsters)
	{
		monster->Render(window);
	}

	if (darkLord.has_value())
	{
		darkLord->Render(window);
	}

	for (auto& hero : heroes)
	{
		hero.Render(window);
	}

	window.setView(window.getDefaultView());
	uiManager.Render(window);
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
		if (!window.hasFocus())
		{
			continue;
		}
		// zoom in/out
		if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>())
		{
			cameraController.HandleZoom(wheel->delta);
		}
		if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
		{
			// start day
			if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
			{
				if (stageManager.IsNight())
				{
					StartNextDay();
				}
			}
			// change game speed
			if (keyPressed->scancode ==
				sf::Keyboard::Scancode::Num1)
			{
				gameSpeed = 1.f;
			}
			if (keyPressed->scancode ==
				sf::Keyboard::Scancode::Num2)
			{
				gameSpeed = 2.f;
			}
			if (keyPressed->scancode ==
				sf::Keyboard::Scancode::Num3)
			{
				gameSpeed = 4.f;
			}
		}
		if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>())
		{
			const sf::Vector2f uiPosition = window.mapPixelToCoords(sf::Mouse::getPosition(window), window.getDefaultView());

			if (mouse->button == sf::Mouse::Button::Left)
			{
				const auto action = uiManager.HandleMousePressed(uiPosition);

				if (action.has_value())
				{
					switch (action.value())
					{
						case UIAction::SelectMonster:
							selectedPlacement = PlacementCategory::Monster;
							break;
						case UIAction::SelectTrap:
							selectedPlacement = PlacementCategory::Trap;
							break;
						case UIAction::Speed1:
							gameSpeed = 1.f;
							break;
						case UIAction::Speed2:
							gameSpeed = 2.f;
							break;
						case UIAction::Speed4:
							gameSpeed = 4.f;
							break;
						default:
							break;
					}

					continue;
				}
			}

			if (!stageManager.IsNight())
			{
				continue;
			}

			const sf::Vector2f worldPosition = window.mapPixelToCoords(mouse->position, cameraController.GetView());
			const auto roomPosition = dungeon.WorldToGrid(worldPosition);

			if (!roomPosition.has_value())
			{
				continue;
			}

			if (mouse->button == sf::Mouse::Button::Left)
			{
				if (selectedPlacement == PlacementCategory::Monster)
				{
					PlaceMonster("slime", roomPosition.value());
				}
				else if (selectedPlacement == PlacementCategory::Trap)
				{
					PlaceTrap("spike_trap", roomPosition.value());
				}
			}
		}

	}
}

void Game::Update(float deltaTime)
{
	// update dungeon, hero and etc...
	if (stageManager.IsDay())
	{
		UpdateDay(deltaTime);
	}
	else if (stageManager.IsNight())
	{
		UpdateNight(deltaTime);
	}

	if (window.hasFocus())
	{
		cameraController.Update(deltaTime); // move camera
	}

	const sf::Vector2f mousePixel = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
	const sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window), cameraController.GetView());

	uiManager.Update(mousePosition, stageManager, currencyManager, gameSpeed);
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

bool Game::PlaceMonster(const std::string& monsterId, sf::Vector2i roomPosition)
{
	if (!stageManager.IsNight())
	{
		return false;
	}

	if (!dungeon.IsValidRoom(roomPosition))
	{
		return false;
	}

	Room& room = dungeon.GetRoom(roomPosition);

	if (room.HasMonster())
	{
		return false;
	}

	if (!monsterDataLoader.Contains(monsterId))
	{
		return false;
	}

	const UnitData& data = monsterDataLoader.GetMonsterData(monsterId);

	constexpr int soulCost = 20; // 임시

	if (!currencyManager.SpendSoul(soulCost))
	{
		return false;
	}

	const sf::Texture& idleTexture = textureManager.GetTexture(data.idleTexturePath);
	const sf::Texture& moveTexture = textureManager.GetTexture(data.moveTexturePath);
	const sf::Texture& attackTexture = textureManager.GetTexture(data.attackTexturePath);
	const sf::Texture& effectTexture = textureManager.GetTexture(data.effectTexturePath);
	const sf::Vector2f position = dungeon.GetRoomCenter(roomPosition);

	auto monster =
		std::make_unique<Monster>(
			data,
			idleTexture,
			moveTexture,
			attackTexture,
			effectTexture,
			position
		);

	monster->SetCurrentRoom(roomPosition);

	Monster* monsterPtr = monster.get();

	if (!room.PlaceMonster(*monsterPtr))
	{
		return false;
	}

	monsters.push_back(std::move(monster));
	// currencyManager.SpendSoul(soulCost);

	return true;
}

void Game::RemoveDeadMonsters()
{
	for (auto& monster : monsters)
	{
		if (monster->IsAlive())
		{
			continue;
		}

		Room& room = dungeon.GetRoom(monster->GetCurrentRoom());

		room.ClearMonster();
	}

	std::erase_if(monsters, [](const std::unique_ptr<Monster>& monster)
		{
			return !monster->IsAlive();
		}
	);
}

bool Game::PlaceTrap(const std::string& trapId, sf::Vector2i roomPosition)
{
	if (!stageManager.IsNight())
	{
		return false;
	}

	if (!dungeon.IsValidRoom(roomPosition))
	{
		return false;
	}

	Room& room = dungeon.GetRoom(roomPosition);

	if (room.HasTrap())
	{
		return false;
	}

	if (!trapDataLoader.Contains(trapId))
	{
		return false;
	}

	const TrapData& data = trapDataLoader.GetTrapData(trapId);

	if (!currencyManager.SpendMana(data.manaCost))
	{
		return false;
	}

	const sf::Texture& texture = textureManager.GetTexture(data.texturePath);

	const sf::Vector2f position = dungeon.GetRoomCenter(roomPosition);

	auto trap =
		std::make_unique<Trap>(
			data,
			texture,
			position
		);

	trap->SetCurrentRoom(roomPosition);

	Trap* trapPtr = trap.get();

	if (!room.PlaceTrap(*trapPtr))
	{
		// 배치 실패 시 Mana 환불
		currencyManager.AddMana(data.manaCost);
		return false;
	}

	traps.push_back(std::move(trap));

	return true;
}

void Game::PrepareHeroNavigation(Hero& hero)
{
	if (!hero.IsAlive() || hero.IsAttacking())
	{
		return;
	}

	const sf::Vector2i roomPosition = hero.GetCurrentRoom();

	if (dungeon.GetRoom(roomPosition).HasAliveMonster())
	{
		return;
	}

	if (hero.HasNextRoom())
	{
		return;
	}

	if (hero.HasNavigationPath())
	{
		hero.PrepareNextRoom(dungeon);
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

	auto path =
		explorationManager.FindPathToNearestFrontier(roomPosition, dungeon);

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
		hero.Update(deltaTime);

		return;
	}

	PrepareHeroNavigation(hero);

	const sf::Vector2i previousRoom = hero.GetCurrentRoom();

	hero.Update(deltaTime);

	if (!hero.CheckRoomArrival())
	{
		return;
	}

	const sf::Vector2i arrivedRoom = hero.GetCurrentRoom();
	Room& arrivedRoomData = dungeon.GetRoom(arrivedRoom);

	if (Trap* trap = arrivedRoomData.GetTrap())
	{
		trap->Trigger(hero);

		std::cout
			<< "Hero "
			<< hero.GetId()
			<< " triggered trap at ("
			<< arrivedRoom.x << ", "
			<< arrivedRoom.y << ")\n";

		if (!hero.IsAlive())
		{
			return;
		}
	}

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

	if (!arrivedRoomData.HasAliveMonster() && hero.HasNavigationPath())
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

	for (auto& monster : monsters)
	{
		if (!monster->IsAlive())
		{
			continue;
		}

		combatManager.UpdateUnit(*monster, possibleTargets
);

		monster->Update(deltaTime);
	}

	if (darkLord.has_value() && darkLord->IsAlive())
	{
		combatManager.UpdateUnit(*darkLord, possibleTargets);
		darkLord->Update(deltaTime);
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

		const int soulReward = waveManager.GetSoulReward(); // Example reward value

		currencyManager.AddSoul(soulReward);

		// debug
		std::cout << "Hero " << hero.GetId() << " defeated! +" << soulReward << " Soul\n";
	}
}

void Game::UpdateDay(float deltaTime)
{
	// Implement day-specific logic here
	if (const auto spawnHeroId = waveManager.Update(deltaTime))
	{
		SpawnHero(spawnHeroId.value());
	}

	for (auto& hero : heroes)
	{
		UpdateHero(hero, deltaTime);
	}
	SeperateHeroes();
	UpdateVillains(deltaTime);

	ProcessDeadHeroes(); // Process dead heroes and reward currency

	if (waveManager.IsFinished() && AreAllHeroesDead())
	{
		RemoveDeadMonsters();

		stageManager.StartNight();
		std::cout << "Day " << stageManager.GetCurrentDay() << " finished\n";
	}
}

void Game::UpdateNight(float deltaTime)
{
	// Implement night-specific logic here
	if (darkLord.has_value() && darkLord->IsAlive())
	{
		darkLord->Update(deltaTime);
	}

	for (auto& monster : monsters)
	{
		monster->Update(deltaTime);
	}
}

bool Game::AreAllHeroesDead() const
{
	for (const Hero& hero : heroes)
	{
		if (hero.IsAlive())
		{
			return false;
		}
	}
	return true;
}

void Game::StartNextDay()
{
	heroes.clear();
	rewardedHeroIds.clear();

	explorationManager.Reset(dungeon.GetStartRoom(), dungeon);

	stageManager.StartDay();

	waveManager.StartWave(stageManager.GetWaveLevel());

	std::cout
		<< "Day "
		<< stageManager.GetCurrentDay()
		<< " started"
		<< " / Wave Level "
		<< stageManager.GetWaveLevel()
		<< '\n';
}

void Game::SeperateHeroes()
{
	constexpr float MinDistance = 36.f;
	constexpr float SeparationStrength = 0.25f;

	for (std::size_t i = 0; i < heroes.size(); ++i)
	{
		Hero& heroA = heroes[i];

		if (!heroA.IsAlive() || !heroA.IsMoving())
		{
			continue;
		}

		for (std::size_t j = i + 1; j < heroes.size(); ++j)
		{
			Hero& heroB = heroes[j];

			if (!heroB.IsAlive() || !heroB.IsMoving())
			{
				continue;
			}

			if (heroA.GetCurrentRoom() != heroB.GetCurrentRoom())
			{
				continue;
			}

			sf::Vector2f delta = heroA.GetPosition() - heroB.GetPosition();

			float distanceSquared = delta.x * delta.x + delta.y * delta.y;

			if (distanceSquared <= 0.0001f)
			{
				if ((heroA.GetId() + heroB.GetId()) % 2 == 0)


				{
					delta = { 1.f, 0.f };
				}
				else
				{
					delta = { 0.f, 1.f };
				}

				distanceSquared = 1.f;
			}

			if (distanceSquared >= MinDistance * MinDistance)
			{
				continue;
			}

			const float distance = std::sqrt(distanceSquared);
			const sf::Vector2f direction = delta / distance;
			const float overlap = MinDistance - distance;
			const sf::Vector2f push = direction * overlap * SeparationStrength;

			heroA.SetPosition(heroA.GetPosition() + push);
			heroB.SetPosition(heroB.GetPosition() - push);
		}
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
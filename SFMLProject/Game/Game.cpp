#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game/Game.h"
#include "Game/GameConfig.h"

Game::Game() : 
	window(sf::VideoMode({ Config::WindowWidth, Config::WindowHeight }), "Dungeon Maker"), dungeon(10), // temp size = 10
	backgroundManager(textureManager)
{
	heroDataLoader.LoadFromFile("Data/Entities/heroes.json");
	darkLordDataLoader.LoadFromFile("Data/Entities/dark_lords.json");
	monsterDataLoader.LoadFromFile("Data/Entities/monsters.json");
	trapDataLoader.LoadFromFile("Data/Entities/traps.json");

	// init font
	if (!font.openFromFile("assets/font/neodgm.ttf"))
	{
		std::cerr << "Failed to load font" << std::endl;
	}

	// init camera controller
	cameraController.Initialize(window.getDefaultView());
	if (darkLord.has_value())
	{
		cameraController.SetCenter(darkLord->GetPosition());
	}

	// init ui
	uiManager.Initialize(
		"assets/font/neodgm.ttf", 
		monsterDataLoader.GetAllMonsterIds(), 
		trapDataLoader.GetAllTrapIds(),
		monsterDataLoader,
		trapDataLoader,
		textureManager,
		saveManager);

	// init background texture
	InitializeMainMenuBackground();
	// InitializeDungeonBackground();

}
Game::~Game() {}

void Game::Run()
{
	sf::Clock clock;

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

	const UIScreen screen = uiManager.GetCurrentScreen();

	if (screen == UIScreen::InGame) // world view
	{
		window.setView(cameraController.GetView());
		backgroundManager.Render(window);

		const sf::Texture& heroSpawnRoomTexture = textureManager.GetTexture("assets/tile/rooms/hero_room.png");
		const sf::Texture& bossRoomTexture = textureManager.GetTexture("assets/tile/rooms/boss_room.png");

		int hoverX = -1;
		int hoverY = -1;

		if (window.hasFocus())
		{
			const sf::Vector2f mouseWorldPosition =
				window.mapPixelToCoords(
					sf::Mouse::getPosition(window),
					cameraController.GetView()
				);

			const auto hoveredRoom = dungeon.WorldToGrid(mouseWorldPosition);

			if (hoveredRoom.has_value())
			{
				const sf::Vector2f center = dungeon.GetRoomCenter(hoveredRoom.value());

				const float roomSize = Config::TileSize - Config::TileGap;
				const float halfRoom = roomSize * 0.5f;

				const bool insideRoom =
					mouseWorldPosition.x >= center.x - halfRoom &&
					mouseWorldPosition.x <= center.x + halfRoom &&
					mouseWorldPosition.y >= center.y - halfRoom &&
					mouseWorldPosition.y <= center.y + halfRoom;

				if (insideRoom)
				{
					hoverX = hoveredRoom->x;
					hoverY = hoveredRoom->y;
				}
			}
		}

		dungeon.Render(window, hoverX, hoverY, heroSpawnRoomTexture, bossRoomTexture);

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

		RenderRewardPopups();
	}
	else // default view
	{
		window.setView(window.getDefaultView());
		backgroundManager.Render(window);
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
			if (uiManager.GetCurrentScreen() == UIScreen::InGame)
			{
				cameraController.HandleZoom(wheel->delta);
			}
		}
		if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
		{
			// skip intro
			if (uiManager.GetCurrentScreen() == UIScreen::Intro)
			{
				if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
				{
					InitializeNewGame();
					uiManager.SetScreen(UIScreen::Lobby);
					InitializeLobbyBackground();
				}

				continue;
			}
			// start day
			if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
			{
				if (stageManager.IsNight())
				{
					StartNextDay();
				}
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
						// main menu
						case UIAction::NewGame:
							// start intro
							uiManager.ResetIntro();
							uiManager.SetScreen(UIScreen::Intro);
							break;
						case UIAction::ContinueGame:
						{
							// load last save
							const auto latestSlot = saveManager.GetLatestSlot();

							if (latestSlot.has_value())
							{
								LoadGame(latestSlot.value());
							}
							else
							{
								std::cout << "No save data found." << std::endl;
							}

							break;
						}
						case UIAction::LoadGame:
							uiManager.OpenLoadSlots();
							break;
						case UIAction::ExitGame:
							// exit game
							window.close();
							break;
						// lobby
						case UIAction::OpenShop:
							uiManager.SetScreen(UIScreen::Shop);
							InitializeShopBackground();
							break;
						case UIAction::StartStage:
							// StartStage();
						{
							const auto unlockedMonsterIds = GetUnlockedMonsterIds();
							const auto unlockedTrapIds = GetUnlockedTrapIds();
							uiManager.OpenLoadout(unlockedMonsterIds, unlockedTrapIds, selectedMonsterIds, selectedTrapIds);
							break;
						}
						case UIAction::SaveGame:
							uiManager.OpenSaveSlots();
							break;
						case UIAction::SelectSaveSlot:
						{
							const auto slot = uiManager.ConsumeSaveSlot();

							if (!slot.has_value())
							{
								break;
							}

							if (uiManager.GetSaveSlotMode() == SaveSlotMode::Save)
							{
								if (SaveGame(slot.value()))
								{
									std::cout << "Game saved to slot " << slot.value() << std::endl;
									uiManager.SetScreen(UIScreen::Lobby);
									InitializeLobbyBackground();
								}
							}
							else if (uiManager.GetSaveSlotMode() == SaveSlotMode::Load)
							{
								LoadGame(slot.value());
							}

							break;
						}
						case UIAction::DeleteSaveSlot:
						{
							const auto slot = uiManager.ConsumeDeleteSaveSlot();

							if (!slot.has_value())
							{
								break;
							}

							saveManager.Delete(slot.value());
							uiManager.RefreshSaveSlots();

							break;
						}
						case UIAction::CancelSaveSlot:
						{
							if (uiManager.GetSaveSlotMode() == SaveSlotMode::Save)
							{
								uiManager.SetScreen(UIScreen::Lobby);
								InitializeLobbyBackground();
							}
							else if (uiManager.GetSaveSlotMode() == SaveSlotMode::Load)
							{
								uiManager.SetScreen(UIScreen::MainMenu);
								InitializeMainMenuBackground();
							}
						}
						// loadout
						case UIAction::ToggleLoadoutMonster:
							break;
						case UIAction::ToggleLoadoutTrap:
							break;
						case UIAction::ConfirmLoadout:
						{
							selectedMonsterIds = uiManager.GetSelectedLoadoutMonsters();
							selectedTrapIds = uiManager.GetSelectedLoadoutTraps();
							uiManager.SetInGameLoadout(selectedMonsterIds, selectedTrapIds);
							StartStage();
							break;
						}
						case UIAction::CancelLoadout:
							uiManager.SetScreen(UIScreen::Lobby);
							InitializeLobbyBackground();
							break;
						// shop
						case UIAction::BuyMonsterUnlock:
						{
							const auto monsterId = uiManager.ConsumeShopMonsterId();

							if (monsterId.has_value())
							{
								BuyMonsterUnlock(monsterId.value());
							}

							break;
						}
						case UIAction::BuyTrapUnlock:
						{
							const auto trapId = uiManager.ConsumeShopTrapId();

							if (trapId.has_value())
							{
								BuyTrapUnlock(trapId.value());
							}

							break;
						}
						case UIAction::UpgradeMonsters:
							BuyMonsterUpgrade();
							break;
						// reward
						case UIAction::ClaimReward:
							stageManager.StartNextStage();
							uiManager.SetScreen(UIScreen::Lobby);
							InitializeLobbyBackground();
							break;
						// game over
						case UIAction::ReturnToLobby:
							uiManager.SetScreen(UIScreen::Lobby);
							InitializeLobbyBackground();
							break;
						// in game
						case UIAction::SelectMonster:
							break;
						case UIAction::SelectTrap:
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

					const auto placement = uiManager.ConsumeSelection();

					if (placement.has_value())
					{
						selectedPlacement = placement.value();
					}

					continue;
				}
			}

			if (uiManager.GetCurrentScreen() == UIScreen::InGame)
			{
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
					if (selectedPlacement.category == PlacementCategory::Monster)
					{
						PlaceMonster(selectedPlacement.id, roomPosition.value());
					}
					else if (selectedPlacement.category == PlacementCategory::Trap)
					{
						PlaceTrap(selectedPlacement.id, roomPosition.value());
					}
				}
			}
		}

	}
}

void Game::Update(float deltaTime)
{
	const UIScreen screen = uiManager.GetCurrentScreen();

	if (screen == UIScreen::InGame)
	{
		if (stageManager.IsDay())
		{
			UpdateDay(deltaTime);
		}
		else if (stageManager.IsNight())
		{
			UpdateNight(deltaTime);
		}

		UpdateRewardPopups(deltaTime); // Update reward popups

		if (window.hasFocus())
		{
			cameraController.Update(deltaTime); // move camera
		}
	}

	// const sf::Vector2f mousePixel = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));
	// const sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window), cameraController.GetView());
	const sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window), window.getDefaultView());
	const bool introFastForward = sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Space);
	const bool hasSaveData = !saveManager.GetExistingSlots().empty();

	uiManager.Update(deltaTime, mousePosition, stageManager, currencyManager, rewardManager,
		upgradeManager, monsterDataLoader, trapDataLoader, gameSpeed, hasSaveData, introFastForward);

	if (uiManager.GetCurrentScreen() == UIScreen::Intro && uiManager.IsIntroFinished())
	{
		InitializeNewGame();
		uiManager.SetScreen(UIScreen::Lobby);
		InitializeLobbyBackground();
	}
}

void Game::SpawnHero(const std::string& heroTypeId)
{
	if (!heroDataLoader.Contains(heroTypeId))
	{
		throw std::runtime_error("Hero ID not found: " + heroTypeId);
	}

	const HeroData& data = heroDataLoader.GetHeroData(heroTypeId);
	const sf::Texture& idleTexture = textureManager.GetTexture(data.unitData.idleTexturePath);
	const sf::Texture& moveTexture = textureManager.GetTexture(data.unitData.moveTexturePath);
	const sf::Texture& attackTexture = textureManager.GetTexture(data.unitData.attackTexturePath);
	const sf::Texture& effectTexture = textureManager.GetTexture(data.unitData.effectTexturePath);
	const sf::Vector2f spawnPosition = dungeon.GetHeroSpawnPosition();

	heroes.emplace_back(data, idleTexture, moveTexture, attackTexture, effectTexture, spawnPosition);

	Hero& newHero = heroes.back();

	newHero.SetId(nextHeroId++);
	newHero.SetCurrentRoom(dungeon.GetStartRoom());
	newHero.StartEnteringDungeon(dungeon.GetRoomCenter(dungeon.GetStartRoom()));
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

	DarkLordData data = darkLordDataLoader.GetDarkLordData(darkLordId);
	
	const int level = rewardManager.GetLevel();
	const int bonusLevel = std::max(0, level - 1); // Bonus level starts from level 2

	data.unitData.hp += static_cast<int>(data.unitData.hp * (1.f + bonusLevel * 0.1f)); // Increase HP by 10% per bonus level
	data.unitData.atk += static_cast<int>(data.unitData.atk * (1.f + bonusLevel * 0.05f)); // Increase ATK by 5% per bonus level
	data.unitData.def += bonusLevel; // Increase DEF by 1 per bonus level

	const sf::Texture& idleTexture = textureManager.GetTexture(data.unitData.idleTexturePath);
	const sf::Texture& moveTexture = textureManager.GetTexture(data.unitData.moveTexturePath);
	const sf::Texture& attackTexture = textureManager.GetTexture(data.unitData.attackTexturePath);
	const sf::Texture& effectTexture = textureManager.GetTexture(data.unitData.effectTexturePath);
	const sf::Vector2i bossRoom = dungeon.GetRoomPosition(dungeon.GetBossRoom());
	sf::Vector2f bossPosition = dungeon.GetBossPosition();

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

	if (!upgradeManager.IsMonsterUnlocked(monsterId))
	{
		return false;
	}

	if (std::find(selectedMonsterIds.begin(), selectedMonsterIds.end(), monsterId) == selectedMonsterIds.end())
	{
		return false;
	}

	MonsterData data = monsterDataLoader.GetMonsterData(monsterId);
	const int upgradeLevel = upgradeManager.GetMonsterUpgradeLevel();
	
	data.unitData.hp += data.unitData.hp * upgradeLevel * 10 / 100;
	data.unitData.atk += data.unitData.atk * upgradeLevel * 5 / 100;
	data.unitData.def += upgradeLevel;

	const int soulCost = data.soulCost;

	if (!currencyManager.SpendSoul(soulCost))
	{
		return false;
	}

	const sf::Texture& idleTexture = textureManager.GetTexture(data.unitData.idleTexturePath);
	const sf::Texture& moveTexture = textureManager.GetTexture(data.unitData.moveTexturePath);
	const sf::Texture& attackTexture = textureManager.GetTexture(data.unitData.attackTexturePath);
	const sf::Texture& effectTexture = textureManager.GetTexture(data.unitData.effectTexturePath);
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
		currencyManager.AddSoul(soulCost);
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

	if (!upgradeManager.IsTrapUnlocked(trapId))
	{
		return false;
	}

	if (std::find(selectedTrapIds.begin(), selectedTrapIds.end(), trapId) == selectedTrapIds.end())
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

	const auto followingRoom =
		explorationManager.FindReservedExit(
			roomPosition,
			dungeon
		);

	if (followingRoom.has_value())
	{
		hero.SetNavigationPath({
			roomPosition,
			followingRoom.value()
			});

		hero.PrepareNextRoom(
			dungeon
		);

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
		return;
	}

	hero.UpdateStatusEffects(deltaTime);

	// Check if the hero is still alive after updating status effects
	if (!hero.IsAlive())
	{
		return;
	}

	if (hero.IsEnteringDungeon())
	{
		hero.Update(deltaTime);
		hero.UpdateEnteringDungeon();

		return;
	}

	const sf::Vector2i currentRoomPosition = hero.GetCurrentRoom();
	Room& currentRoom = dungeon.GetRoom(currentRoomPosition);

	std::vector<Unit*> possibleTargets;

	if (Monster* monster = currentRoom.GetFirstAliveMonster())
	{
		possibleTargets.push_back(monster);
	}

	if (hero.HasNextRoom())
	{
		const sf::Vector2i nextRoomPosition = hero.GetNextRoom();
		Room& nextRoom = dungeon.GetRoom(nextRoomPosition);

		if (Monster* monster = nextRoom.GetFirstAliveMonster())
		{
			possibleTargets.push_back(monster);
		}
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
	// check and trigger trap
	if (Trap* trap = arrivedRoomData.GetTrap())
	{
		trap->Trigger(hero);

		std::cout
			<< "Hero "
			<< hero.GetId()
			<< " triggered trap at ("
			<< arrivedRoom.x << ", "
			<< arrivedRoom.y << ")\n";

		arrivedRoomData.ClearTrap();
		std::erase_if(traps, [&trap](const std::unique_ptr<Trap>& currentTrap) 
			{ 
				return currentTrap.get() == trap; 
			});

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

		combatManager.UpdateUnit(*monster, possibleTargets);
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
		std::uint32_t id = hero.GetId();

		if (hero.IsAlive() || rewardedHeroIds.contains(id))
		{
			continue;
		}

		rewardedHeroIds.insert(id);
		explorationManager.CancelReservation(id);

		const int expReward = hero.GetExpReward();
		const int goldReward = hero.GetGoldReward();
		const int soulReward = hero.GetSoulReward();

		RewardPopup popup;

		popup.position = hero.GetPosition();
		popup.soul = soulReward;
		popup.exp = expReward;
		popup.gold = goldReward;

		rewardPopups.push_back(popup);

		currencyManager.AddSoul(soulReward);
		rewardManager.AddHeroReward(expReward, goldReward);

		// debug
		std::cout << "Hero " << id << " defeated! +" << soulReward << " Soul\n";
		std::cout << expReward << " Exp, " << goldReward << " Gold added to stage rewards\n";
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

	// Game Over
	if (darkLord.has_value() && !darkLord->IsAlive())
	{
		stageManager.GameOver();
		uiManager.SetScreen(UIScreen::GameOver);
		std::cout << "Game Over! Dark Lord defeated.\n"; // Debug message

		return;
	}

	if (waveManager.IsFinished() && AreAllHeroesDead())
	{
		RemoveDeadMonsters();

		if (stageManager.IsStageCleared())
		{
			// uiManager.SetScreen(UIScreen::Reward);
			ClearStage();
			std::cout << "Stage " << stageManager.GetCurrentStage() << " cleared!\n";

			return;
		}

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

	waveManager.StartWave(stageManager.GetWaveLevel(), heroDataLoader);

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

void Game::InitializeDungeonBackground()
{
	const float dungeonSize = static_cast<float>(dungeon.GetSize()) * Config::TileSize;
	const float backgroundWidth = dungeonSize * 5.f;
	const float backgroundHeight = dungeonSize * 5.f;

	const sf::Vector2f backgroundPosition =
	{
		Config::GridStartX - (backgroundWidth - dungeonSize) * 0.5f,
		Config::GridStartY - (backgroundHeight - dungeonSize) * 0.5f
	};

	backgroundManager.SetBackground(
		BackgroundType::Dungeon,
		backgroundPosition,
		{
			backgroundWidth,
			backgroundHeight
		}
	);

	const float cameraMargin = 300.f;

	cameraController.SetBounds(
		sf::FloatRect(
			backgroundPosition + sf::Vector2f(cameraMargin * 5.f, cameraMargin * 5.f),
			{
				backgroundWidth - cameraMargin * 10.f,
				backgroundHeight - cameraMargin * 10.f
			}
		)
	);
}

void Game::InitializeMainMenuBackground()
{
	backgroundManager.SetBackground(
		BackgroundType::MainMenu,
		{ 0.f, 0.f },
		{
			static_cast<float>(Config::WindowWidth),
			static_cast<float>(Config::WindowHeight)
		}
	);
}

void Game::InitializeLobbyBackground()
{
	//InitializeMainMenuBackground();
	backgroundManager.SetBackground(
		BackgroundType::Lobby,
		{ 0.f, 0.f },
		{
			static_cast<float>(Config::WindowWidth),
			static_cast<float>(Config::WindowHeight)
		}
	);
}

void Game::InitializeShopBackground()
{
	backgroundManager.SetBackground(
		BackgroundType::Shop,
		{ 0.f, 0.f },
		{
			static_cast<float>(Config::WindowWidth),
			static_cast<float>(Config::WindowHeight)
		}
	);
}

void Game::InitializeNewGame()
{
	ClearObjects();
	darkLord.reset();

	nextHeroId = 1;
	gameSpeed = 1.0f;

	currencyManager.Initialize(60, 100);
	stageManager.Reset();
	rewardManager.Reset();
	upgradeManager.Reset();

	selectedMonsterIds = { "slime", "goblin", "imp" };
	selectedTrapIds = { "spike_trap" };
}

void Game::StartStage()
{
	uiManager.SetInGameLoadout(selectedMonsterIds, selectedTrapIds);

	ClearObjects();

	if (darkLord.has_value())
	{
		darkLord->Reset();
	}

	dungeon.GenerateDungeon();

	stageManager.RestartStage();
	explorationManager.Reset(
		dungeon.GetStartRoom(),
		dungeon
	);
	rewardManager.ResetStageRewards();

	const int level = rewardManager.GetLevel();
	const int initialSoul = 60 + (level - 1) * 10;
	const int initialMana = 100 + (level - 1) * 10;

	currencyManager.Initialize(initialSoul, initialMana);

	SpawnDarkLord();

	if (darkLord.has_value())
	{
		cameraController.SetCenter(darkLord->GetPosition());
	}

	InitializeDungeonBackground();

	uiManager.SetScreen(UIScreen::InGame);
}

void Game::ClearStage()
{
	const int stage = stageManager.GetCurrentStage();
	const int expReward = 100 * stage;
	const int goldReward = 200 * stage;

	rewardManager.AddStageReward(expReward, goldReward);

	uiManager.SetScreen(UIScreen::Reward);
}

std::vector<std::string> Game::GetUnlockedMonsterIds() const
{
	std::vector<std::string> result;

	const auto allIds = monsterDataLoader.GetAllMonsterIds();

	for (const std::string& id : allIds)
	{
		if (!upgradeManager.IsMonsterUnlocked(id))
		{
			continue;
		}

		result.push_back(id);
	}

	std::sort(result.begin(), result.end());

	return result;
}

std::vector<std::string> Game::GetUnlockedTrapIds() const
{
	std::vector<std::string> result;

	const auto allIds = trapDataLoader.GetAllTrapIds();

	for (const std::string& id : allIds)
	{
		if (!upgradeManager.IsTrapUnlocked(id))
		{
			continue;
		}

		result.push_back(id);
	}

	std::sort(result.begin(), result.end());

	return result;
}

bool Game::BuyMonsterUnlock(const std::string& monsterId)
{
	if (!monsterDataLoader.Contains(monsterId))
	{
		return false;
	}

	if (upgradeManager.IsMonsterUnlocked(monsterId))
	{
		return false;
	}

	const MonsterData& data = monsterDataLoader.GetMonsterData(monsterId);

	if (!rewardManager.SpendGold(data.unlockCost))
	{
		return false;
	}

	upgradeManager.UnlockMonster(monsterId);

	return true;
}

bool Game::BuyTrapUnlock(const std::string& trapId)
{
	if (!trapDataLoader.Contains(trapId))
	{
		return false;
	}

	if (upgradeManager.IsTrapUnlocked(trapId))
	{
		return false;
	}

	const TrapData& data = trapDataLoader.GetTrapData(trapId);

	if (!rewardManager.SpendGold(data.unlockCost))
	{
		return false;
	}

	upgradeManager.UnlockTrap(trapId);

	return true;
}

bool Game::BuyMonsterUpgrade()
{
	const int cost = upgradeManager.GetMonsterUpgradeCost();

	if (!rewardManager.SpendGold(cost))
	{
		return false;
	}

	upgradeManager.UpgradeMonsters();

	return true;
}

void Game::ClearObjects()
{
	dungeon.ClearDungeon();

	heroes.clear();
	monsters.clear();
	traps.clear();

	rewardedHeroIds.clear();
	rewardPopups.clear();

	selectedPlacement = {};
}

void Game::UpdateRewardPopups(float deltaTime)
{
	for (RewardPopup& popup : rewardPopups)
	{
		popup.elapsedTime += deltaTime;

		popup.position.y -= 30.f * deltaTime;
	}

	std::erase_if(
		rewardPopups,
		[](const RewardPopup& popup)
		{
			return
				popup.elapsedTime >=
				popup.duration;
		}
	);
}

void Game::RenderRewardPopups()
{
	const sf::Texture& soulTexture =
		textureManager.GetTexture(
			"assets/ui/soul_icon.png"
		);

	const sf::Texture& goldTexture =
		textureManager.GetTexture(
			"assets/ui/gold_icon.png"
		);

	constexpr float IconSize = 38.f;
	constexpr float LineGap = 42.f;
	constexpr float TextSize = 28.f;

	for (const RewardPopup& popup : rewardPopups)
	{
		const float progress = popup.elapsedTime / popup.duration;

		const std::uint8_t alpha =
			static_cast<std::uint8_t>(
				255.f *
				(1.f - progress)
				);

		sf::Sprite soulIcon(soulTexture);
		sf::Sprite goldIcon(goldTexture);

		const auto soulSize = soulTexture.getSize();
		const auto goldSize = goldTexture.getSize();

		soulIcon.setScale({
			IconSize /
			static_cast<float>(
				soulSize.x
			),

			IconSize /
			static_cast<float>(
				soulSize.y
			)
			});

		goldIcon.setScale({
			IconSize /
			static_cast<float>(
				goldSize.x
			),

			IconSize /
			static_cast<float>(
				goldSize.y
			)
			});

		soulIcon.setColor(
			sf::Color(
				255,
				255,
				255,
				alpha
			)
		);

		goldIcon.setColor(
			sf::Color(
				255,
				255,
				255,
				alpha
			)
		);

		sf::Text soulText(
			font,
			"+" +
			std::to_string(
				popup.soul
			),
			TextSize
		);

		sf::Text expText(
			font,
			"Exp +" +
			std::to_string(
				popup.exp
			),
			TextSize
		);

		sf::Text goldText(
			font,
			"+" +
			std::to_string(
				popup.gold
			),
			TextSize
		);

		soulText.setFillColor(
			sf::Color(
				220,
				180,
				255,
				alpha
			)
		);

		expText.setFillColor(
			sf::Color(
				160,
				220,
				255,
				alpha
			)
		);

		goldText.setFillColor(
			sf::Color(
				255,
				220,
				100,
				alpha
			)
		);

		soulText.setOutlineColor(
			sf::Color(
				0,
				0,
				0,
				alpha
			)
		);

		expText.setOutlineColor(
			sf::Color(
				0,
				0,
				0,
				alpha
			)
		);

		goldText.setOutlineColor(
			sf::Color(
				0,
				0,
				0,
				alpha
			)
		);

		soulText.setOutlineThickness(1.f);
		expText.setOutlineThickness(1.f);
		goldText.setOutlineThickness(1.f);

		const float startX = popup.position.x - 65.f;
		const float startY = popup.position.y - 110.f;

		soulIcon.setPosition({
			startX,
			startY
			});

		soulText.setPosition({
			startX +
			IconSize +
			8.f,
			startY +
			2.f
			});

		expText.setPosition({
			startX +
			IconSize +
			10.f,
			startY +
			LineGap +
			2.f
			});

		goldIcon.setPosition({
			startX,
			startY +
			LineGap * 2.f
			});

		goldText.setPosition({
			startX +
			IconSize +
			8.f,
			startY +
			LineGap * 2.f +
			2.f
			});

		window.draw(soulIcon);
		window.draw(soulText);

		window.draw(expText);

		window.draw(goldIcon);
		window.draw(goldText);
	}
}

SaveData Game::CreateSaveData() const
{
	SaveData data;

	data.level = rewardManager.GetLevel();
	data.exp = rewardManager.GetExp();
	data.gold = rewardManager.GetGold();
	
	data.currentStage = stageManager.GetCurrentStage();

	data.monsterUpgradeLevel = upgradeManager.GetMonsterUpgradeLevel();

	const auto& unlockedMonsters = upgradeManager.GetUnlockedMonsters();
	data.unlockedMonsters.assign(unlockedMonsters.begin(), unlockedMonsters.end());

	const auto& unlockedTraps = upgradeManager.GetUnlockedTraps();
	data.unlockedTraps.assign(unlockedTraps.begin(), unlockedTraps.end());

	data.selectedMonsterIds = selectedMonsterIds;
	data.selectedTrapIds = selectedTrapIds;

	return data;
}

bool Game::SaveGame(int slot)
{
	const SaveData data = CreateSaveData();

	return saveManager.Save(slot, data);
}

bool Game::LoadGame(int slot)
{
	SaveData data;

	if (!saveManager.Load(slot, data))
	{
		return false;
	}

	ClearObjects();

	darkLord.reset();

	nextHeroId = 1;
	gameSpeed = 1.f;

	rewardManager.SetProgress(data.level, data.exp, data.gold);
	upgradeManager.SetProgress(data.monsterUpgradeLevel, data.unlockedMonsters, data.unlockedTraps);
	stageManager.SetProgress(data.currentStage);

	selectedMonsterIds = data.selectedMonsterIds;

	selectedTrapIds = data.selectedTrapIds;

	// exception handling for empty loadout
	if (selectedMonsterIds.empty())
	{
		selectedMonsterIds = {
			"slime",
			"goblin",
			"imp"
		};
	}

	if (selectedTrapIds.empty())
	{
		selectedTrapIds = {
			"spike_trap"
		};
	}

	uiManager.SetInGameLoadout(selectedMonsterIds, selectedTrapIds);
	uiManager.SetScreen(UIScreen::Lobby);

	InitializeLobbyBackground();

	return true;
}
#pragma once

#include <SFML/Graphics.hpp>
#include <unordered_set>
#include <vector>
#include <memory>
#include <optional>
#include <cstdint>
#include "Dungeon/Dungeon.h"
#include "Entities/Hero/Hero.h"
#include "Entities/Hero/HeroDataLoader.h"
#include "Entities/Monster/Monster.h"
#include "Entities/Monster/MonsterDataLoader.h"
#include "Entities/DarkLord/DarkLord.h"
#include "Entities/DarkLord/DarkLordDataLoader.h"
#include "Entities/Trap/Trap.h"
#include "Entities/Trap/TrapDataLoader.h"
#include "Resource/Texture/TextureManager.h"
#include "Game/Exploration/ExplorationManager.h"
#include "Game/Combat/CombatManager.h"
#include "Game/View/CameraController.h"
#include "Game/Wave/WaveManager.h"
#include "Game/Currency/CurrencyManager.h"
#include "Game/Stage/StageManager.h"
#include "Game/Reward/RewardManager.h"
#include "Game/UI/UIManager.h"
#include "Game/UI/BackgroundManager.h"
#include "Game/Upgrade/UpgradeManager.h"
#include "Game/Save/SaveManager.h"

struct RewardPopup
{
	sf::Vector2f position;

	int soul = 0;
	int exp = 0;
	int gold = 0;

	float elapsedTime = 0.f;
	float duration = 1.4f; // seconds
};

class Game
{
private:
	// window
	sf::RenderWindow window;

	// font
	sf::Font font;

	// data loaders and managers
	HeroDataLoader heroDataLoader;
	DarkLordDataLoader darkLordDataLoader;
	MonsterDataLoader monsterDataLoader;
	TrapDataLoader trapDataLoader;
	TextureManager textureManager;
	ExplorationManager explorationManager;
	CombatManager combatManager;
	CameraController cameraController;
	WaveManager waveManager;
	CurrencyManager currencyManager;
	StageManager stageManager;
	UIManager uiManager;
	BackgroundManager backgroundManager;
	RewardManager rewardManager;
	UpgradeManager upgradeManager;
	SaveManager saveManager;

	// game objects
	Dungeon dungeon;
	std::optional<DarkLord> darkLord;
	std::vector<Hero> heroes;
	std::vector<std::unique_ptr<Monster>> monsters;
	std::vector<std::unique_ptr<Trap>> traps;

	// hero spawn control
	void SpawnHero(const std::string& heroTypeId);
	std::uint32_t nextHeroId = 1; // for unique hero ID assignment

	// exploration
	void PrepareHeroNavigation(Hero& hero);

	// game loop methods
	void Render();
	void ProcessEvents();
	void Update(float deltaTime);
	void UpdateVillains(float deltaTime);
	void UpdateHero(Hero& hero, float deltaTime); // for hero pathfinding algorithm
	void UpdateDay(float deltaTime);
	void UpdateNight(float deltaTime);

	// dark lord spawn
	void SpawnDarkLord();

	// place and remove monster
	bool PlaceMonster(const std::string& monsterId, sf::Vector2i roomPosition);
	void RemoveDeadMonsters();

	// place trap
	bool PlaceTrap(const std::string& trapId, sf::Vector2i roomPosition);

	// wave methods
	std::unordered_set<std::uint32_t> rewardedHeroIds; // dead heroes
	void ProcessDeadHeroes();
	bool AreAllHeroesDead() const;
	void StartNextDay();

	// game speed
	float gameSpeed = 1.0f; // Default game speed

	// background texture
	void InitializeDungeonBackground();
	void InitializeMainMenuBackground();
	void InitializeLobbyBackground();
	void InitializeShopBackground();

	// main menu, lobby and others
	// void StartNewGame();
	void InitializeNewGame();
	void StartStage();

	// stage clear
	void ClearStage();

	// loadout
	std::vector<std::string> GetUnlockedMonsterIds() const;
	std::vector<std::string> GetUnlockedTrapIds() const;
	std::vector<std::string> selectedMonsterIds;
	std::vector<std::string> selectedTrapIds;

	// shop
	bool BuyMonsterUnlock(const std::string& monsterId);
	bool BuyTrapUnlock(const std::string& trapId);
	bool BuyMonsterUpgrade();

	// reward popup
	std::vector<RewardPopup> rewardPopups;
	void UpdateRewardPopups(float deltaTime);
	void RenderRewardPopups();

	// save and load
	SaveData CreateSaveData() const;
	bool SaveGame(int slot);
	bool LoadGame(int slot);

	// other methods
	void SeperateHeroes();
	PlacementSelection selectedPlacement;
	void ClearObjects();
public:
	Game();
	~Game();

	// void Init();
	void Run();
};


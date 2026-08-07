#pragma once

#include <SFML/Graphics.hpp>
#include <unordered_set>
#include <vector>
#include <optional>
#include <cstdint>
#include "Dungeon/Dungeon.h"
#include "Entities/Hero/Hero.h"
#include "Entities/Hero/HeroDataLoader.h"
#include "Entities/Monster/Monster.h"
#include "Entities/Monster/MonsterDataLoader.h"
#include "Entities/DarkLord/DarkLord.h"
#include "Entities/DarkLord/DarkLordDataLoader.h"
#include "Resource/Texture/TextureManager.h"
#include "Resource/Sound/SoundManager.h"
#include "Resource/Font/FontManager.h"
#include "Game/Exploration/ExplorationManager.h"
#include "Game/Combat/CombatManager.h"
#include "Game/View/CameraController.h"
#include "Game/Wave/WaveManager.h"
#include "Game/Currency/CurrencyManager.h"

class Game
{
private:
	// window
	sf::RenderWindow window;

	// managers
	HeroDataLoader heroDataLoader;
	DarkLordDataLoader darkLordDataLoader;
	TextureManager textureManager;
	ExplorationManager explorationManager;
	CombatManager combatManager;
	CameraController cameraController;
	WaveManager waveManager;
	CurrencyManager currencyManager;

	// game objects
	Dungeon dungeon;
	std::optional<DarkLord> darkLord;
	std::vector<Hero> heroes;

	// hero spawn control
	void SpawnHero(const std::string& heroTypeId);
	void SpawnHero(const std::string& heroId, sf::Vector2f position);
	std::uint32_t nextHeroId = 1; // for unique hero ID assignment

	// exploration
	void PrepareHeroNavigation(Hero& hero);

	// game loop methods
	void Render();
	void ProcessEvents();
	void Update(float deltaTime);
	void UpdateVillains(float deltaTime);
	void UpdateHero(Hero& hero, float deltaTime); // for hero pathfinding algorithm

	// dark lord spawn
	void SpawnDarkLord();
	void PrintDungeonConnections() const; // for debug
	void PrintTestPath() const; // for debug

	// wave methods
	std::unordered_set<std::uint32_t> rewardedHeroIds; // dead heroes
	void ProcessDeadHeroes();


public:
	Game();
	~Game();

	// void Init();
	void Run();
};


#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <optional>
#include "Dungeon/Dungeon.h"
#include "Entities/Hero/Hero.h"
#include "Entities/Hero/HeroDataLoader.h"
#include "Entities/Monster/Monster.h"
#include "Entities/DarkLord/DarkLord.h"
#include "Entities/DarkLord/DarkLordDataLoader.h"
#include "Resource/Texture/TextureManager.h"

class Game
{
private:
	sf::RenderWindow window;
	// managers
	HeroDataLoader heroDataLoader;
	DarkLordDataLoader darkLordDataLoader;
	TextureManager textureManager;
	// game objects
	Dungeon dungeon;
	std::optional<DarkLord> darkLord;
	std::vector<Hero> heroes;
	// hero spawn control
	void SpawnHero(const std::string& heroId, sf::Vector2f position);
	int heroSpawnCount;
	int maxHeroSpawnCount;
	float spawnTimer;
	float spawnInterval;
	// game loop methods
	void Render();
	void ProcessEvents();
	void Update(float deltaTime);
	void UpdateCombat(float deltaTime);
	// dark lord spawn
	void SpawnDarkLord();
public:
	Game();
	~Game();

	// void Init();
	void Run();
};


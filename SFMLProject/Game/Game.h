#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "Dungeon/Dungeon.h"
#include "Entities/Hero/Hero.h"
#include "Entities/Hero/HeroDataLoader.h"
#include "Resource/Texture/TextureManager.h"

class Game
{
private:
	sf::RenderWindow window;
	// managers
	HeroDataLoader heroDataLoader;
	TextureManager textureManager;
	// game objects
	Dungeon dungeon;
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
public:
	Game();
	~Game();

	// void Init();
	void Run();
};


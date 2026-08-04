#include <SFML/Graphics.hpp>

#include "Game/Game.h"
#include "Game/GameConfig.h"

Game::Game() : 
	window(sf::VideoMode({ Config::WindowWidth, Config::WindowHeight }), "Dungeon Maker"), dungeon(), 
	heroSpawnCount(0), maxHeroSpawnCount(10), spawnTimer(0.f), spawnInterval(1.f)
{
	heroDataLoader.LoadFromFile("Data/Entities/heroes.json");
}
Game::~Game() {}

void Game::Run()
{
	sf::Clock clock;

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

	// render dungeon, hero and etc...
	dungeon.Render(window, -1, -1); // For now, no hover effect
	for (auto& hero : heroes)
	{
		hero.Render(window);
	}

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
	}
}

void Game::Update(float deltaTime)
{
	// update dungeon, hero and etc...
	
	// spawn heroes(wave)
	if (heroSpawnCount < maxHeroSpawnCount)
	{
		spawnTimer += deltaTime;

		if (spawnTimer >= spawnInterval)
		{
			spawnTimer -= spawnInterval;

			SpawnHero(
				"adventurer",
				sf::Vector2f{ 1200.f, 360.f }
			);

			++heroSpawnCount;
		}
	}

	for (auto& hero : heroes)
	{
		hero.Update(deltaTime, dungeon);
	}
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

	heroes.emplace_back(data, idleTexture, moveTexture, attackTexture, position);
}
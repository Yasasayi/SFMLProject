#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game/Game.h"
#include "Game/GameConfig.h"

Game::Game() : 
	window(sf::VideoMode({ Config::WindowWidth, Config::WindowHeight }), "Dungeon Maker"), dungeon(), 
	heroSpawnCount(0), maxHeroSpawnCount(3), spawnTimer(0.f), spawnInterval(1.f)
{
	heroDataLoader.LoadFromFile("Data/Entities/heroes.json");
	darkLordDataLoader.LoadFromFile("Data/Entities/dark_lords.json");

	SpawnDarkLord(); // Spawn the Dark Lord at the beginning of the game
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
	if (darkLord.has_value())
	{
		darkLord->Render(window);
	}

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
	
	// spawn heroes(wave) -> UpdateHeroSpawn(deltaTime)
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

	DarkLord& lord = *darkLord;

	// hero attack lord
	if (lord.IsAlive())
	{
		for (Hero& hero : heroes)
		{
			if (!hero.IsAlive())
			{
				continue;
			}

			const float distance = hero.GetDistanceTo(lord);

			if (distance <= Config::Combat::HeroAttackRange)
			{
				hero.StopMoving();
				if (hero.StartAttack(lord))
				{
					hero.StartEffect();
				}
			}
			else if (!hero.IsAttacking())
			{
				hero.SetMoveTarget(lord.GetPosition() - sf::Vector2f{ Config::Combat::HeroAttackRange, 0.f });
			}
		}
	}
	//lord attack hero
	if (lord.IsAlive())
	{
		for (Hero& hero : heroes)
		{
			if (!hero.IsAlive())
			{
				continue;
			}

			const float distance = lord.GetDistanceTo(hero);

			if (distance <= Config::Combat::DarkLordAttackRange)
			{
				//lord.StopMoving();
				if (lord.StartAttack(hero))
				{
					lord.StartEffect();
				}
				break;
			}
		}
	}

	for (auto& hero : heroes)
	{
		hero.Update(deltaTime, dungeon);
	}

	lord.Update(deltaTime, dungeon);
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

	darkLord.emplace(data, idleTexture, moveTexture, attackTexture, effectTexture, sf::Vector2f{ 100.f, 360.f });
}
#include <SFML/Graphics.hpp>

#include "Game/Game.h"
#include "Game/GameConfig.h"

Game::Game() : window(sf::VideoMode({ Config::WindowWidth, Config::WindowHeight }), "Dungeon Maker") {}
Game::~Game() {}

void Game::Init()
{
	// init something
}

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
}
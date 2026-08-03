#pragma once

#include <SFML/Graphics.hpp>
#include "Dungeon/Dungeon.h" // Dungeon 클래스의 전체 정의를 포함하도록 추가
#include "Entities/Hero.h"   // Hero 클래스의 전체 정의를 포함하도록 추가

class Game
{
private:
	sf::RenderWindow window;
	Dungeon dungeon;
	Hero hero;

	void Render();
	void ProcessEvents();
	void Update(float deltaTime);
public:
	Game();
	~Game();

	void Init();
	void Run();
};


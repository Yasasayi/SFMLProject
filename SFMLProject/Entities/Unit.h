#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "Entities/UnitData.h"

class Dungeon;

enum class State
{
	Idle,
	Move,
	Attack
};

class Unit
{
protected:
	// stats
	int hp;
	int atk;
	int def;
	float attackSpeed;
	float moveSpeed;
	// position
	sf::Vector2f position;
	sf::Vector2f targetPosition;
	sf::Vector2i currentRoom;
	sf::Vector2i targetRoom;
	// textures and sprite
	const sf::Texture* idleTexture;
	const sf::Texture* moveTexture;
	const sf::Texture* attackTexture;
	sf::Sprite sprite;
	// animation
	int currentFrame;
	float animationTimer;
	// update methods
	void UpdateMovement(float deltaTime);
	void UpdateAnimation(float deltaTime);
	// state
	State state;
	void SetState(State newState);
public:
	// constructor and destructor
	Unit(const UnitData& data, 
		const sf::Texture& idleTexture, 
		const sf::Texture& moveTexture, 
		const sf::Texture& attackTexture, 
		sf::Vector2f startPosition);
	virtual ~Unit() = default;
	// update and render methods
	virtual void Update(float deltaTime, const Dungeon& dungeon);
	virtual void Render(sf::RenderTarget& target) const;
	// getters
	// other methods
	void TakeDamage(int damage);
	bool IsAlive() const;
	bool IsMoving() const;
};


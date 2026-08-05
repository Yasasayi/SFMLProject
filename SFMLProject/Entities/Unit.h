#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "Entities/UnitData.h"

class Dungeon;

enum class State
{
	Idle,
	Move,
	Attack,
	Dead
};

class Unit
{
protected:
	// stats
	int maxHP;
	int hp;
	int atk;
	int def;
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
	const sf::Texture* effectTexture;
	sf::Sprite sprite;
	sf::Sprite effectSprite;
	// animation and effect
	int currentFrame;
	float animationTimer;
	bool showEffect;
	float effectTimer;
	// update methods
	virtual void UpdateMovement(float deltaTime) = 0;
	virtual void UpdateAnimation(float deltaTime) = 0;
	virtual void UpdateAttack(float deltaTime) = 0;
	virtual void UpdateAttackAnimation(float deltaTime) = 0;
	void UpdateCooldown(float deltaTime);
	// state
	State state;
	virtual void SetState(State newState);
	// attack methods
	Unit* attackTarget;
	float attackElapsedTime;
	bool attackDamageApplied;
	float attackSpeed;
	float attackCooldown;
	void FinishAttack();
	float GetAttackDuration() const;
	float GetAttackFrameDuration() const;
	// hp bar
	sf::RectangleShape hpBarBackground;
	sf::RectangleShape hpBarFill;
	void UpdateHPBar();
public:
	// constructor and destructor
	Unit(const UnitData& data, 
		const sf::Texture& idleTexture, 
		const sf::Texture& moveTexture, 
		const sf::Texture& attackTexture, 
		const sf::Texture& effectTexture, 
		sf::Vector2f startPosition);
	virtual ~Unit() = default;
	// update and render methods
	virtual void Update(float deltaTime, const Dungeon& dungeon);
	virtual void Render(sf::RenderTarget& target) const;
	// effect methods
	void StartEffect();
	// move methods
	void SetMoveTarget(sf::Vector2f target);
	void StopMoving();
	// getters
	int GetHP() const;
	int GetMaxHP() const;
	int GetAtk() const;
	int GetDef() const;
	const sf::Vector2f& GetPosition() const;
	float GetDistanceTo(const Unit& other) const;
	// other methods
	bool StartAttack(Unit& target);
	void TakeDamage(int damage);
	bool IsAlive() const;
	bool IsMoving() const;
	bool IsAttacking() const;
};


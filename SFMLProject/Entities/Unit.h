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

enum class UnitType
{
	Hero,
	Villain,
	None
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
	float attackSpeed;
	float attackRange;

	// position
	sf::Vector2f position;
	sf::Vector2f targetPosition;
	sf::Vector2i currentRoom;
	sf::Vector2i targetRoom;

	// graphics
	const sf::Texture* idleTexture;
	const sf::Texture* moveTexture;
	const sf::Texture* attackTexture;
	const sf::Texture* effectTexture;
	sf::Sprite sprite;
	sf::Sprite effectSprite;

	// animation and effect
	int currentFrame;
	float animationTimer;

	// effect
	bool showEffect;
	void StartEffect();

	// update methods
	virtual void UpdateMovement(float deltaTime) = 0;
	virtual void UpdateAnimation(float deltaTime) = 0;
	void UpdateAttack(float deltaTime);
	void UpdateCooldown(float deltaTime);

	// state
	UnitType unitType;
	State state;
	virtual void SetState(State newState);

	// attack methods
	Unit* attackTarget;
	float attackElapsedTime;
	bool attackDamageApplied;
	void FinishAttack();
	float GetAttackDuration() const;
	float GetAttackFrameDuration() const;

	// hp bar -> must move to class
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
	void Update(float deltaTime);
	virtual void Render(sf::RenderTarget& target) const;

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
	UnitType GetUnitType() const;
	float GetAttackRange() const;
	const sf::Vector2i& GetCurrentRoom() const;
	Unit* GetAttackTarget() const;

	// setters
	void SetCurrentRoom(const sf::Vector2i& room);
	void SetPosition(const sf::Vector2f& position);

	// other methods
	bool StartAttack(Unit& target);
	void TakeDamage(int damage);
	bool IsAlive() const;
	bool IsMoving() const;
	bool IsAttacking() const;
};


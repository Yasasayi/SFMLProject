#include <iostream>
#include "Entities/Unit.h"
#include "Game/GameConfig.h"
#include "Dungeon/Dungeon.h"

Unit::Unit(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture, 
	sf::Vector2f startPosition) :
	maxHP(data.hp), hp(data.hp), atk(data.atk), def(data.def), attackSpeed(data.attackSpeed), attackCooldown(0.f), moveSpeed(data.moveSpeed), 
	idleTexture(&idleTexture), moveTexture(&moveTexture), attackTexture(&attackTexture), sprite(idleTexture), state(State::Idle),
	position(startPosition), targetPosition(startPosition), currentRoom({ 0, 0 }), targetRoom({ 0, 0 }), 
	currentFrame(0), animationTimer(0.f)
{
	sprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::HeroAnimation::FrameWidth, Config::HeroAnimation::FrameHeight }));
	sprite.setOrigin({ Config::HeroAnimation::FrameWidth / 2.f, Config::HeroAnimation::FrameHeight / 2.f });
	sprite.setPosition(position);
}

void Unit::Render(sf::RenderTarget& target) const
{
	// Render the unit here
	target.draw(sprite);
}

void Unit::Update(float deltaTime, const Dungeon& dungeon)
{
	// Update the unit's state here
	if (IsMoving())
	{
		SetState(State::Move);
		UpdateMovement(deltaTime);
	}
	else if (IsAttacking())
	{
		SetState(State::Attack);
		UpdateAttack(deltaTime); // Placeholder for attack logic
	}
	else
	{
		SetState(State::Idle);
	}

	UpdateMovement(deltaTime); // test
	UpdateAnimation(deltaTime);
}

void Unit::UpdateAttack(float deltaTime)
{
	if (attackCooldown > 0.f)
	{
		attackCooldown -= deltaTime;
		if (attackCooldown < 0.f)
		{
			attackCooldown = 0.f;
		}
	}
}

void Unit::TakeDamage(int damage)
{
	if (!IsAlive())
	{
		return;
	}

	int calculatedDamage = damage - def;
	if (calculatedDamage <= 0)
	{
		calculatedDamage = 1;
	}

	hp -= calculatedDamage;

	if (hp < 0)
	{
		hp = 0;
		state = State::Dead;
	}
}

bool Unit::IsAlive() const
{
	return hp > 0;
}

bool Unit::IsMoving() const
{
	return position != targetPosition;
}

bool Unit::IsAttacking() const
{
	return false; // Placeholder for attack logic
}

void Unit::SetState(State newState)
{
	if (state == newState)
	{
		return;
	}

	state = newState;
	currentFrame = 0;
	animationTimer = 0.f;

	switch (state)
	{
	case State::Idle:
		sprite.setTexture(*idleTexture, true);
		break;
	case State::Move:
		sprite.setTexture(*moveTexture, true);
		break;
	case State::Attack:
		sprite.setTexture(*attackTexture, true);
		break;
	case State::Dead:
		// sprite.setTexture(*deadTexture, true); // Assuming you have a dead texture
		break;
	default:
		break;
	}

	sprite.setTextureRect(
		sf::IntRect(
			{ 0, 0 }, 
			{ Config::HeroAnimation::FrameWidth, Config::HeroAnimation::FrameHeight }));
}
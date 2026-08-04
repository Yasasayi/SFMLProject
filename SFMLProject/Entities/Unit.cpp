#include <iostream>
#include "Entities/Unit.h"
#include "Game/GameConfig.h"
#include "Dungeon/Dungeon.h"

Unit::Unit(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture, 
	sf::Vector2f startPosition) :
	hp(data.hp), atk(data.atk), def(data.def), attackSpeed(data.attackSpeed), moveSpeed(data.moveSpeed), 
	idleTexture(&idleTexture), moveTexture(&moveTexture), attackTexture(&attackTexture), sprite(moveTexture), state(State::Move),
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
	/*if (IsMoving())
	{
		SetState(State::Move);
		UpdateMovement(deltaTime);
	}
	else
	{
		SetState(State::Idle);
	}*/
	UpdateMovement(deltaTime);
	UpdateAnimation(deltaTime);
}

void Unit::TakeDamage(int damage)
{
	int calculatedDamage = damage - def;
	if (calculatedDamage <= 0)
	{
		calculatedDamage = 1;
	}

	hp -= calculatedDamage;

	if (hp < 0)
	{
		hp = 0;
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

void Unit::UpdateMovement(float deltaTime)
{
	/*if (!IsMoving())
	{
		return;
	}

	sf::Vector2f direction = targetPosition - position;
	float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

	if (distance < 1e-5f)
	{
		position = targetPosition;
		return;
	}

	direction /= distance;
	float moveDistance = moveSpeed * deltaTime;

	if (moveDistance >= distance)
	{
		position = targetPosition;
	}
	else
	{
		position += direction * moveDistance;
	}*/
	position.x += moveSpeed * deltaTime; // For testing, move right
	sprite.setPosition(position);
}

void Unit::UpdateAnimation(float deltaTime)
{
	// Update animation logic here
	int frameCount = 1;
	float frameDuration = 0.1f;

	switch (state)
	{
	case State::Idle:
		frameCount = Config::HeroAnimation::IdleFrameCount;
		frameDuration = Config::HeroAnimation::IdleFrameDuration;
		break;
	case State::Move:
		frameCount = Config::HeroAnimation::MoveFrameCount;
		frameDuration = Config::HeroAnimation::MoveFrameDuration;
		break;
	case State::Attack:
		frameCount = Config::HeroAnimation::AttackFrameCount;
		frameDuration = Config::HeroAnimation::AttackFrameDuration;
		break;
	default:
		break;
	}

	if (frameCount <= 1)
	{
		return;
	}

	animationTimer += deltaTime;

	while (animationTimer >= frameDuration)
	{
		animationTimer -= frameDuration;
		++currentFrame;

		if (currentFrame >= frameCount)
		{
			currentFrame = 0;
		}
	}

	const int frameLeft = currentFrame * Config::HeroAnimation::FrameWidth;
	sprite.setTextureRect(
		sf::IntRect(
			{ frameLeft, 0 }, 
			{ Config::HeroAnimation::FrameWidth, Config::HeroAnimation::FrameHeight }));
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
	default:
		break;
	}

	sprite.setTextureRect(
		sf::IntRect(
			{ 0, 0 }, 
			{ Config::HeroAnimation::FrameWidth, Config::HeroAnimation::FrameHeight }));
}
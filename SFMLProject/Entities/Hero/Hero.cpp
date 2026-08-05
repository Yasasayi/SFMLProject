#include "Hero.h"
#include "Dungeon/Dungeon.h"

Hero::Hero(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture,
	const sf::Texture& effectTexture,
	sf::Vector2f startPosition) 
	: Unit(data, idleTexture, moveTexture, attackTexture, effectTexture, startPosition) 
{
	sprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::Unit::Hero::FrameWidth, Config::Unit::Hero::FrameHeight }));
	sprite.setOrigin({ Config::Unit::Hero::FrameWidth / 2.f, Config::Unit::Hero::FrameHeight / 2.f });

	effectSprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::Unit::Hero::FrameWidth, Config::Unit::Hero::FrameHeight }));
	effectSprite.setOrigin({ Config::Unit::Hero::FrameWidth / 2.f, Config::Unit::Hero::FrameHeight / 2.f });
}

void Hero::Update(float deltaTime, const Dungeon& dungeon)
{
	Unit::Update(deltaTime, dungeon);
	// Additional hero-specific update logic can be added here
}

void Hero::UpdateMovement(float deltaTime)
{
	const sf::Vector2f direction = targetPosition - position;
	const float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

	if (distance <= 0.f)
	{
		return;
	}

	const float moveDistance = moveSpeed * deltaTime;

	if (moveDistance >= distance)
	{
		position = targetPosition;
	}
	else
	{
		const sf::Vector2f normalizedDirection = direction / distance;
		position += normalizedDirection * moveDistance;
	}

	sprite.setPosition(position);
}

void Hero::UpdateAnimation(float deltaTime)
{
	// Update animation logic here
	int frameCount = 1;
	float frameDuration = 0.1f;

	switch (state)
	{
	case State::Idle:
		frameCount = Config::Unit::Hero::IdleFrameCount;
		frameDuration = Config::Unit::Hero::IdleFrameDuration;
		break;
	case State::Move:
		frameCount = Config::Unit::Hero::MoveFrameCount;
		frameDuration = Config::Unit::Hero::MoveFrameDuration;
		break;
	case State::Attack:
		frameCount = Config::Unit::AttackFrameCount;
		frameDuration = Config::Unit::Hero::AttackFrameDuration;
		break;
	case State::Dead:
		// Handle dead state if needed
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

	const int frameLeft = currentFrame * Config::Unit::Hero::FrameWidth;
	sprite.setTextureRect(
		sf::IntRect(
			{ frameLeft, 0 },
			{ Config::Unit::Hero::FrameWidth, Config::Unit::Hero::FrameHeight }));
}

void Hero::UpdateAttack(float deltaTime)
{
	if (attackTarget == nullptr)
	{
		return;
	}

	if (!attackTarget->IsAlive())
	{
		attackTarget = nullptr;
		attackElapsedTime = 0.f;
		attackDamageApplied = false;
		// SetState(State::Idle);
		return;
	}

	attackElapsedTime += deltaTime;

	const float damageTiming = Config::Unit::Hero::AttackFrameDuration * 2.f; // apply damage at the 3rd frame (index 2)
	const float attackDuration = Config::Unit::Hero::AttackFrameDuration * Config::Unit::AttackFrameCount;

	if (!attackDamageApplied && attackElapsedTime >= damageTiming)
	{
		attackTarget->TakeDamage(atk);
		attackDamageApplied = true;
	}

	if (attackElapsedTime >= attackDuration)
	{
		if (attackSpeed > 0.f)
		{
			attackCooldown = 1.f / attackSpeed;
		}

		attackTarget = nullptr;
		attackElapsedTime = 0.f;
		attackDamageApplied = false;
	}
}

void Hero::SetState(State newState)
{
	Unit::SetState(newState);

	sprite.setTextureRect(
		sf::IntRect(
			{ 0, 0 },
			{ Config::Unit::Hero::FrameWidth, Config::Unit::Hero::FrameHeight }));
}
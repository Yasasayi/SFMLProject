#include "DarkLord.h"
#include "Game/GameConfig.h"

DarkLord::DarkLord(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture,
	const sf::Texture& effectTexture,
	sf::Vector2f startPosition) :
	Unit(data, idleTexture, moveTexture, attackTexture, effectTexture, startPosition) 
{
	sprite.setScale({ -1.f, 1.f }); // Flip the sprite horizontally
	sprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::Unit::DarkLord::FrameWidth, Config::Unit::DarkLord::FrameHeight }));
	sprite.setOrigin({ Config::Unit::DarkLord::FrameWidth / 2.f, Config::Unit::DarkLord::FrameHeight / 2.f });

	effectSprite.setScale({ -1.f, 1.f }); // Flip the effect sprite horizontally
	effectSprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::Unit::DarkLord::FrameWidth, Config::Unit::DarkLord::FrameHeight }));
	effectSprite.setOrigin({ Config::Unit::DarkLord::FrameWidth / 2.f, Config::Unit::DarkLord::FrameHeight / 2.f });
}

void DarkLord::UpdateMovement(float deltaTime) 
{
	// i think dark lord will not move...
}

void DarkLord::UpdateAnimation(float deltaTime) 
{
	// Update animation logic here
	int frameCount = 1;
	float frameDuration = 0.1f;

	switch (state)
	{
	case State::Idle:
		frameCount = Config::Unit::DarkLord::IdleFrameCount;
		frameDuration = Config::Unit::DarkLord::IdleFrameDuration;
		break;
	case State::Move:
		frameCount = Config::Unit::DarkLord::MoveFrameCount;
		frameDuration = Config::Unit::DarkLord::MoveFrameDuration;
		break;
	case State::Attack:
		frameCount = Config::Unit::AttackFrameCount;
		frameDuration = Config::Unit::DarkLord::AttackFrameDuration;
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

	const int frameLeft = currentFrame * Config::Unit::DarkLord::FrameWidth;
	sprite.setTextureRect(
		sf::IntRect(
			{ frameLeft, 0 },
			{ Config::Unit::DarkLord::FrameWidth, Config::Unit::DarkLord::FrameHeight }));
}

void DarkLord::UpdateAttack(float deltaTime) 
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

	const float damageTiming = Config::Unit::DarkLord::AttackFrameDuration * 2.f; // apply damage at the 3rd frame (index 2)
	const float attackDuration = Config::Unit::DarkLord::AttackFrameDuration * Config::Unit::AttackFrameCount;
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

void DarkLord::SetState(State newState)
{
	Unit::SetState(newState);

	sprite.setTextureRect(
		sf::IntRect(
			{ 0, 0 },
			{ Config::Unit::DarkLord::FrameWidth, Config::Unit::DarkLord::FrameHeight }));
}
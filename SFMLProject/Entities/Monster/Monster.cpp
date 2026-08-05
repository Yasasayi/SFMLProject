#include "Monster.h"
#include "Game/GameConfig.h"

Monster::Monster(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture, 
	const sf::Texture& effectTexture,
	sf::Vector2f startPosition) :
	Unit(data, idleTexture, moveTexture, attackTexture, effectTexture, startPosition) 
{	
	sprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::Unit::Monster::FrameWidth, Config::Unit::Monster::FrameHeight }));
	sprite.setOrigin({ Config::Unit::Monster::FrameWidth / 2.f, Config::Unit::Monster::FrameHeight / 2.f });

	effectSprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::Unit::Monster::FrameWidth, Config::Unit::Monster::FrameHeight }));
	effectSprite.setOrigin({ Config::Unit::Monster::FrameWidth / 2.f, Config::Unit::Monster::FrameHeight / 2.f });
}

void Monster::UpdateMovement(float deltaTime) 
{
	// i think monster will not move...
}

void Monster::UpdateAnimation(float deltaTime) 
{
	// Update animation logic here
	int frameCount = 1;
	float frameDuration = 0.1f;

	switch (state)
	{
	case State::Idle:
		frameCount = Config::Unit::Monster::IdleFrameCount;
		frameDuration = Config::Unit::Monster::IdleFrameDuration;
		break;
	case State::Move:
		frameCount = Config::Unit::Monster::MoveFrameCount;
		frameDuration = Config::Unit::Monster::MoveFrameDuration;
		break;
	case State::Attack:
		frameCount = Config::Unit::AttackFrameCount;
		frameDuration = Config::Unit::Monster::AttackFrameDuration;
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

	const int frameLeft = currentFrame * Config::Unit::Monster::FrameWidth;
	sprite.setTextureRect(
		sf::IntRect(
			{ frameLeft, 0 },
			{ Config::Unit::Monster::FrameWidth, Config::Unit::Monster::FrameHeight }));
}

void Monster::UpdateAttack(float deltaTime) 
{
	if (attackTarget == nullptr)
	{
		return;
	}
	// Implement attack logic here
}

void Monster::UpdateAttackAnimation(float deltaTime) 
{
	const float frameDuration = GetAttackFrameDuration();

	if (frameDuration <= 0.f)
	{
		return;
	}

	int newFrame = static_cast<int>(attackElapsedTime / frameDuration);

	newFrame = std::clamp(newFrame, 0, Config::Unit::AttackFrameCount - 1);

	currentFrame = newFrame;

	const int frameLeft = currentFrame * Config::Unit::Monster::FrameWidth;

	sprite.setTextureRect(
		sf::IntRect(
			{ frameLeft, 0 },
			{ Config::Unit::Monster::FrameWidth, Config::Unit::Monster::FrameHeight }));
}

void Monster::SetState(State newState)
{
	Unit::SetState(newState);

	sprite.setTextureRect(
		sf::IntRect(
			{ 0, 0 },
			{ Config::Unit::Monster::FrameWidth, Config::Unit::Monster::FrameHeight }));
}
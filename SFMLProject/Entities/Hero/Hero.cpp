#include "Hero.h"
#include "Dungeon/Dungeon.h"

Hero::Hero(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture, 
	sf::Vector2f startPosition) 
	: Unit(data, idleTexture, moveTexture, attackTexture, startPosition) {}

void Hero::Update(float deltaTime, const Dungeon& dungeon)
{
	Unit::Update(deltaTime, dungeon);
	// Additional hero-specific update logic can be added here
}

void Hero::UpdateMovement(float deltaTime)
{
	position.x -= moveSpeed * deltaTime; // For testing, move left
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

	const int frameLeft = currentFrame * Config::HeroAnimation::FrameWidth;
	sprite.setTextureRect(
		sf::IntRect(
			{ frameLeft, 0 },
			{ Config::HeroAnimation::FrameWidth, Config::HeroAnimation::FrameHeight }));
}
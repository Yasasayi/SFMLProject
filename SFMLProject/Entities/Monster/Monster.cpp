#include "Monster.h"
#include "Game/GameConfig.h"

Monster::Monster(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture, 
	sf::Vector2f startPosition) :
	Unit(data, idleTexture, moveTexture, attackTexture, startPosition) {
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
		frameCount = Config::MonsterAnimation::IdleFrameCount;
		frameDuration = Config::MonsterAnimation::IdleFrameDuration;
		break;
	case State::Move:
		frameCount = Config::MonsterAnimation::MoveFrameCount;
		frameDuration = Config::MonsterAnimation::MoveFrameDuration;
		break;
	case State::Attack:
		frameCount = Config::MonsterAnimation::AttackFrameCount;
		frameDuration = Config::MonsterAnimation::AttackFrameDuration;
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

	const int frameLeft = currentFrame * Config::MonsterAnimation::FrameWidth;
	sprite.setTextureRect(
		sf::IntRect(
			{ frameLeft, 0 },
			{ Config::MonsterAnimation::FrameWidth, Config::MonsterAnimation::FrameHeight }));
}
#include "DarkLord.h"
#include "Game/GameConfig.h"

DarkLord::DarkLord(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture, 
	sf::Vector2f startPosition) :
	Unit(data, idleTexture, moveTexture, attackTexture, startPosition) {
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
		frameCount = Config::DarkLordAnimation::IdleFrameCount;
		frameDuration = Config::HeroAnimation::IdleFrameDuration;
		break;
	case State::Move:
		frameCount = Config::DarkLordAnimation::MoveFrameCount;
		frameDuration = Config::DarkLordAnimation::MoveFrameDuration;
		break;
	case State::Attack:
		frameCount = Config::DarkLordAnimation::AttackFrameCount;
		frameDuration = Config::DarkLordAnimation::AttackFrameDuration;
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

	const int frameLeft = currentFrame * Config::DarkLordAnimation::FrameWidth;
	sprite.setTextureRect(
		sf::IntRect(
			{ frameLeft, 0 },
			{ Config::DarkLordAnimation::FrameWidth, Config::DarkLordAnimation::FrameHeight }));
}
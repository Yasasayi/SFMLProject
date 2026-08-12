#include "Monster.h"
#include "Game/GameConfig.h"

Monster::Monster(const MonsterData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture, 
	const sf::Texture& effectTexture,
	sf::Vector2f startPosition) :
	Unit(data.unitData, idleTexture, moveTexture, attackTexture, effectTexture, startPosition) 
{	
	unitType = UnitType::Villain; // init unitType

	sprite.setScale({ -2.f, 2.f }); // Flip the sprite horizontally
	sprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::Unit::Monster::FrameWidth, Config::Unit::Monster::FrameHeight }));
	sprite.setOrigin({ Config::Unit::Monster::FrameWidth / 2.f, Config::Unit::Monster::FrameHeight / 2.f });

	effectSprite.setScale({ -2.f, 2.f }); // Flip the effect sprite horizontally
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
	bool loopAnimation = true;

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

		if (attackSpeed <= 0.f)
		{
			return;
		}

		frameDuration = Config::Unit::Hero::AttackFrameDuration;

		loopAnimation = false;
		break;
	case State::Dead:
		// frameCount = Config::Unit::Monster::DeadFrameCount; // Assuming you have a dead frame count
		// frameDuration = Config::Unit::Monster::DeadFrameDuration; // Assuming you have a dead frame duration
		loopAnimation = false;
		break;
	default:
		break;
	}

	animationTimer += deltaTime;

	while (animationTimer >= frameDuration)
	{
		animationTimer -= frameDuration;

		if (currentFrame + 1 < frameCount)
		{
			++currentFrame;
		}
		else if (loopAnimation)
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

void Monster::SetState(State newState)
{
	if (state == newState)
	{
		return;
	}

	Unit::SetState(newState);

	sprite.setTextureRect(
		sf::IntRect(
			{ 0, 0 },
			{ Config::Unit::Monster::FrameWidth, Config::Unit::Monster::FrameHeight }));
}
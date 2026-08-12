#include "DarkLord.h"
#include "Game/GameConfig.h"

DarkLord::DarkLord(const DarkLordData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture,
	const sf::Texture& effectTexture,
	sf::Vector2f startPosition) :
	Unit(data.unitData, idleTexture, moveTexture, attackTexture, effectTexture, startPosition)
{
	unitType = UnitType::Villain; // init unitType

	sprite.setScale({ -3.f, 3.f }); // Flip the sprite horizontally
	sprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::Unit::DarkLord::FrameWidth, Config::Unit::DarkLord::FrameHeight }));
	sprite.setOrigin({ Config::Unit::DarkLord::FrameWidth / 2.f, Config::Unit::DarkLord::FrameHeight / 2.f });

	effectSprite.setScale({ -3.f, 3.f }); // Flip the effect sprite horizontally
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
	bool loopAnimation = true;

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

		if (attackSpeed <= 0.f)
		{
			return;
		}

		frameDuration = (1.f / attackSpeed) / static_cast<float>(frameCount);

		loopAnimation = false;
		break;
	case State::Dead:
		// frameCount = Config::Unit::DarkLord::DeadFrameCount; // Assuming you have a dead frame count
		// frameDuration = Config::Unit::DarkLord::DeadFrameDuration; // Assuming you have a dead frame duration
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

	const int frameLeft = currentFrame * Config::Unit::DarkLord::FrameWidth;
	sprite.setTextureRect(
		sf::IntRect(
			{ frameLeft, 0 },
			{ Config::Unit::DarkLord::FrameWidth, Config::Unit::DarkLord::FrameHeight }));
}

void DarkLord::SetState(State newState)
{
	if (state == newState)
	{
		return;
	}

	Unit::SetState(newState);

	sprite.setTextureRect(
		sf::IntRect(
			{ 0, 0 },
			{ Config::Unit::DarkLord::FrameWidth, Config::Unit::DarkLord::FrameHeight }));
}

void DarkLord::Reset()
{
	hp = maxHP;
	attackTarget = nullptr;
	attackElapsedTime = 0.f;
	attackDamageApplied = false;
	SetState(State::Idle);
}
#include "Hero.h"
#include "Dungeon/Dungeon.h"

Hero::Hero(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture,
	const sf::Texture& effectTexture,
	sf::Vector2f startPosition) 
	: Unit(data, idleTexture, moveTexture, attackTexture, effectTexture, startPosition), navigationIndex(0), nextRoom({ 0, 0 }), hasNextRoom(false)
{
	unitType = UnitType::Hero; // init unitType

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
	bool loopAnimation = true;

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

		if (attackSpeed <= 0.f)
		{
			return;
		}

		frameDuration = Config::Unit::Hero::AttackFrameDuration;

		loopAnimation = false;
		break;
	case State::Dead:
		// frameCount = Config::Unit::Hero::DeadFrameCount; // Assuming you have a dead frame count
		// frameDuration = Config::Unit::Hero::DeadFrameDuration; // Assuming you have a dead frame duration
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

	const int frameLeft = currentFrame * Config::Unit::Hero::FrameWidth;
	sprite.setTextureRect(
		sf::IntRect(
			{ frameLeft, 0 },
			{ Config::Unit::Hero::FrameWidth, Config::Unit::Hero::FrameHeight }));
}

void Hero::SetState(State newState)
{
	Unit::SetState(newState);

	sprite.setTextureRect(
		sf::IntRect(
			{ 0, 0 },
			{ Config::Unit::Hero::FrameWidth, Config::Unit::Hero::FrameHeight }));
}

void Hero::SetNavigationPath(std::vector<sf::Vector2i> path)
{
	navigationPath = std::move(path);
	navigationIndex = navigationPath.size() >= 1 ? 1 : 0;
	hasNextRoom = false;
}
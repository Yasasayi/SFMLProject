#include "Hero.h"
#include "Dungeon/Dungeon.h"

Hero::Hero(const HeroData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture,
	const sf::Texture& effectTexture,
	sf::Vector2f startPosition) 
	: Unit(data.unitData, idleTexture, moveTexture, attackTexture, effectTexture, startPosition), id(0), 
	navigationIndex(0), nextRoom({ 0, 0 }), hasNextRoom(false),
	expReward(data.expReward), goldReward(data.goldReward), soulReward(data.soulReward)
{
	unitType = UnitType::Hero; // init unitType

	sprite.setScale({ 2.f, 2.f });
	sprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::Unit::Hero::FrameWidth, Config::Unit::Hero::FrameHeight }));
	sprite.setOrigin({ Config::Unit::Hero::FrameWidth / 2.f, Config::Unit::Hero::FrameHeight / 2.f });
	
	effectSprite.setScale({ 2.f, 2.f });
	effectSprite.setTextureRect(sf::IntRect({ 0, 0 }, { Config::Unit::Hero::FrameWidth, Config::Unit::Hero::FrameHeight }));
	effectSprite.setOrigin({ Config::Unit::Hero::FrameWidth / 2.f, Config::Unit::Hero::FrameHeight / 2.f });
}

void Hero::UpdateMovement(float deltaTime)
{
	const sf::Vector2f direction = targetPosition - position;
	const float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);

	if (distance <= 0.001f)
	{
		return;
	}

	const float moveDistance = moveSpeed * slowMultiplier * deltaTime;

	if (moveDistance >= distance)
	{
		position = targetPosition;
	}
	else
	{
		const sf::Vector2f normalizedDirection = direction / distance;
		position += normalizedDirection * moveDistance;
	}

	// sprite.setPosition(position);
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
	if (state == newState)
	{
		return;
	}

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

void Hero::PrepareNextRoom(const Dungeon& dungeon)
{
	if (!IsAlive() || IsAttacking() || HasNextRoom() || navigationPath.size() <= 1)
	{
		return;
	}

	if (navigationIndex >= navigationPath.size())
	{
		ClearNavigationPath();
		return;
	}

	nextRoom = navigationPath[navigationIndex];

	targetRoom = nextRoom;
	hasNextRoom = true;

	SetMoveTarget(dungeon.GetRoomCenter(nextRoom));
}

bool Hero::CheckRoomArrival()
{
	if (!hasNextRoom)
	{
		return false;
	}

	const sf::Vector2f difference = targetPosition - position;
	constexpr float arrivalThreshold = 1.0f;
	const float distanceSquared = difference.x * difference.x + difference.y * difference.y;

	if (distanceSquared > arrivalThreshold * arrivalThreshold)
	{
		return false;
	}

	position = targetPosition;
	sprite.setPosition(position);

	currentRoom = nextRoom;
	targetRoom = nextRoom;

	hasNextRoom = false;

	StopMoving();

	++navigationIndex;

	if (navigationIndex >= navigationPath.size())
	{
		navigationPath.clear();
		navigationIndex = 0;
	}

	return true;
}

bool Hero::HasNextRoom() const
{
	return hasNextRoom;
}

bool Hero::HasNavigationPath() const
{
	return navigationPath.size() > 1;
}

void Hero::ClearNavigationPath()
{
	navigationPath.clear();
	navigationIndex = 0;
	hasNextRoom = false;
	
	targetRoom = currentRoom;

	StopMoving();
}

bool Hero::NeedNavigationPath() const
{
	return IsAlive() && !IsAttacking() && !HasNextRoom() && navigationPath.empty();
}

std::uint32_t Hero::GetId() const
{
	return id;
}

void Hero::SetId(std::uint32_t id)
{
	this->id = id;
}

int Hero::GetExpReward() const
{
	return expReward;
}

int Hero::GetGoldReward() const
{
	return goldReward;
}

int Hero::GetSoulReward() const
{
	return soulReward;
}

void Hero::StartEnteringDungeon(sf::Vector2f entrancePosition)
{
	enteringDungeon = true;

	SetMoveTarget(entrancePosition);
}

bool Hero::IsEnteringDungeon() const
{
	return enteringDungeon;
}

void Hero::UpdateEnteringDungeon()
{
	if (!enteringDungeon)
	{
		return;
	}

	const sf::Vector2f difference = targetPosition - position;

	constexpr float threshold = 1.f;

	const float distanceSquared = difference.x * difference.x + difference.y * difference.y;

	if (distanceSquared > threshold * threshold)
	{
		return;
	}

	position = targetPosition;
	sprite.setPosition(position);

	enteringDungeon = false;

	StopMoving();
}

void Hero::ApplyPoison(int damagePerTick, float duration)
{
	poisonDamage = damagePerTick;
	poisonDuration = duration;
	poisonTickTimer = 1.f;
}

void Hero::ApplySlow(float slowAmount, float duration)
{
	slowMultiplier = std::clamp(1.f - slowAmount, 0.01f, 1.f);
	slowDuration = duration;
}

void Hero::UpdateStatusEffects(float deltaTime)
{
	if (!IsAlive())
	{
		return;
	}
	// poison
	if (poisonDuration > 0.f)
	{
		poisonDuration -= deltaTime;
		poisonTickTimer -= deltaTime;

		if (poisonTickTimer <= 0.f)
		{
			TakeDamage(poisonDamage);
			poisonTickTimer += 1.f;
		}

		if (poisonDuration <= 0.f)
		{
			poisonDuration = 0.f;
			poisonDamage = 0;
			poisonTickTimer = 0.f;
		}
	}
	// slow
	if (slowDuration > 0.f)
	{
		slowDuration -= deltaTime;

		if (slowDuration <= 0.f)
		{
			slowDuration = 0.f;
			slowMultiplier = 1.f;
		}
	}
}

const sf::Vector2i& Hero::GetNextRoom() const
{
	return nextRoom;
}
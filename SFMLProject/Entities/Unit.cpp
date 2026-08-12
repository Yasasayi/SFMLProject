#include <iostream>
#include <algorithm>
#include <cmath>
#include "Entities/Unit.h"
#include "Game/GameConfig.h"
#include "Dungeon/Dungeon.h"

Unit::Unit(const UnitData& data, 
	const sf::Texture& idleTexture, 
	const sf::Texture& moveTexture, 
	const sf::Texture& attackTexture, 
	const sf::Texture& effectTexture, 
	sf::Vector2f startPosition) :
	maxHP(data.hp), hp(data.hp), atk(data.atk), def(data.def), 
	attackSpeed(data.attackSpeed), moveSpeed(data.moveSpeed), attackRange(data.attackRange),
	idleTexture(&idleTexture), moveTexture(&moveTexture), attackTexture(&attackTexture), effectTexture(&effectTexture), 
	sprite(idleTexture), effectSprite(effectTexture), unitType(UnitType::None), state(State::Idle),
	position(startPosition), targetPosition(startPosition), currentRoom({ 0, 0 }), targetRoom({ 0, 0 }), 
	currentFrame(0), animationTimer(0.f), showEffect(false), attackTarget(nullptr), attackElapsedTime(0.f), attackDamageApplied(false)
{
	sprite.setPosition(position);

	hpBarBackground.setSize({ Config::UI::HpBarWidth, Config::UI::HpBarHeight });
	hpBarBackground.setFillColor(sf::Color::White);
	hpBarBackground.setOutlineColor(sf::Color::Black);
	hpBarBackground.setOutlineThickness(1.f);
	hpBarBackground.setOrigin({ Config::UI::HpBarWidth / 2.f, Config::UI::HpBarHeight / 2.f });

	hpBarFill.setSize({ Config::UI::HpBarWidth, Config::UI::HpBarHeight });
	hpBarFill.setFillColor(sf::Color::Green);
	hpBarFill.setOrigin({ Config::UI::HpBarWidth / 2.f, Config::UI::HpBarHeight / 2.f });
}

void Unit::Render(sf::RenderTarget& target) const
{
	// Render the unit here

	if (IsAlive())
	{
		target.draw(sprite);
		target.draw(hpBarBackground);
		target.draw(hpBarFill);

		if (showEffect)
		{
			target.draw(effectSprite);
		}
	}

}

void Unit::Update(float deltaTime)
{
	UpdateHitEffect(deltaTime);

	if (!IsAlive())
	{
		SetState(State::Dead);
		FinishAttack();
		return;
	}

	if (IsAttacking())
	{
		SetState(State::Attack);
		UpdateAttack(deltaTime);
	}
	else if (IsMoving())
	{
		SetState(State::Move);
		UpdateMovement(deltaTime);
	}
	else
	{
		SetState(State::Idle);
	}

	UpdateAnimation(deltaTime);
	UpdateHPBar();

	sprite.setPosition(position + hitShakeOffset);
}

void Unit::UpdateCooldown(float deltaTime)
{
	// attackCooldown = std::max(0.f, attackCooldown - deltaTime);
	// add skill cooldown later
}

void Unit::TakeDamage(int damage)
{
	if (!IsAlive())
	{
		return;
	}

	int calculatedDamage = std::max(1, damage - def);

	hp -= calculatedDamage;

	StartHitEffect();

	if (hp <= 0)
	{
		hp = 0;
		StopMoving();
		attackTarget = nullptr;
		state = State::Dead;
	}
}

bool Unit::IsAlive() const
{
	return hp > 0;
}

bool Unit::IsMoving() const
{
	return position != targetPosition;
}

bool Unit::IsAttacking() const
{
	return attackTarget != nullptr;
}

void Unit::SetState(State newState)
{
	if (state == newState)
	{
		return;
	}

	state = newState;
	currentFrame = 0;
	animationTimer = 0.f;

	switch (state)
	{
	case State::Idle:
		sprite.setTexture(*idleTexture, true);
		break;
	case State::Move:
		sprite.setTexture(*moveTexture, true);
		break;
	case State::Attack:
		sprite.setTexture(*attackTexture, true);
		break;
	case State::Dead:
		// sprite.setTexture(*deadTexture, true); // Assuming you have a dead texture
		break;
	default:
		break;
	}
}

bool Unit::StartAttack(Unit& target)
{
	if (!IsAlive() || !target.IsAlive())
	{
		return false;
	}

	if (IsAttacking())
	{
		return false;
	}

	if (attackSpeed <= 0.f)
	{
		return false;
	}

	attackTarget = &target;

	attackElapsedTime = 0.f;
	attackDamageApplied = false;
	
	currentFrame = 0;
	showEffect = false;

	SetState(State::Attack);

	return true;
}

int Unit::GetHP() const
{
	return hp;
}

int Unit::GetMaxHP() const
{
	return maxHP;
}

int Unit::GetAtk() const
{
	return atk;
}

int Unit::GetDef() const
{
	return def;
}

const sf::Vector2f& Unit::GetPosition() const
{
	return position;
}

float Unit::GetDistanceTo(const Unit& other) const
{
	const sf::Vector2f diff = other.GetPosition() - position;

	return std::sqrt(std::pow(diff.x, 2) + std::pow(diff.y, 2));
}

void Unit::SetMoveTarget(sf::Vector2f target)
{
	targetPosition = target;
}

void Unit::StopMoving()
{
	targetPosition = position;
}

void Unit::UpdateHPBar()
{
	float hpRatio = 0.f;

	if (maxHP > 0)
	{
		hpRatio = static_cast<float>(hp) / static_cast<float>(maxHP);
	}

	hpRatio = std::clamp(hpRatio, 0.f, 1.f);

	const float currentWidth = Config::UI::HpBarWidth * hpRatio;

	hpBarFill.setSize({ currentWidth, Config::UI::HpBarHeight });

	const auto visualSize = GetVisualSize();
	const float offsetY = visualSize.y * 0.5f + Config::UI::HpBarGap;

	const sf::Vector2f hpBarPosition = position - sf::Vector2f{ 0.f, offsetY };

	hpBarBackground.setPosition(hpBarPosition);
	hpBarFill.setPosition(hpBarPosition);
}

void Unit::UpdateAttack(float deltaTime)
{
	if (attackTarget == nullptr || !IsAlive())
	{
		FinishAttack();
		return;
	}

	attackElapsedTime += deltaTime;

	const float attackDuration = GetAttackDuration();
	const float progress = attackElapsedTime / attackDuration;
	constexpr float DamageProgress = 2.f / 3.f;

	if (!attackDamageApplied && progress >= DamageProgress)
	{
		if (attackTarget->IsAlive())
		{
			attackTarget->TakeDamage(atk);
			StartEffect();
		}

		attackDamageApplied = true;
	}

	if (attackElapsedTime >= attackDuration)
	{
		FinishAttack();
	}
}

float Unit::GetAttackDuration() const
{
	if (attackSpeed <= 0.f)
	{
		return 0.f;
	}

	return 1.f / attackSpeed;
}

float Unit::GetAttackFrameDuration() const
{
	const float attackDuration = GetAttackDuration();

	if (attackDuration <= 0.f)
	{
		return 0.f;
	}

	return attackDuration / static_cast<float>(Config::Unit::AttackFrameCount);
}

void Unit::FinishAttack()
{
	attackTarget = nullptr;

	attackElapsedTime = 0.f;
	attackDamageApplied = false;

	currentFrame = 0;
	showEffect = false;

	SetState(State::Idle);
}

void Unit::StartEffect()
{
	if (!IsAttacking())
	{
		return;
	}

	showEffect = true;
	effectSprite.setPosition(attackTarget->GetPosition());
}

UnitType Unit::GetUnitType() const
{
	return unitType;
}

float Unit::GetAttackRange() const
{
	return attackRange;
}

const sf::Vector2i& Unit::GetCurrentRoom() const
{
	return currentRoom;
}

void Unit::SetCurrentRoom(const sf::Vector2i& room)
{
	currentRoom = room;
}

void Unit::SetPosition(const sf::Vector2f& position) // to seperate units
{
	const sf::Vector2f offset = position - this->position;

	this->position = position;

	targetPosition += offset;

	sprite.setPosition(this->position);
}

Unit* Unit::GetAttackTarget() const
{
	return attackTarget;
}

void Unit::StartHitEffect()
{
	hitEffectTimer = HitWhiteDuration + HitRedDuration;
	hitShakeTimer = HitShakeDuration;
}

void Unit::UpdateHitEffect(float deltaTime)
{
	// hit flash effect
	if (hitEffectTimer > 0.f)
	{
		hitEffectTimer -= deltaTime;

		const float redStartTime = HitRedDuration;

		if (hitEffectTimer > redStartTime)
		{
			sprite.setColor(sf::Color(255, 255, 180));
		}
		else
		{
			sprite.setColor(sf::Color(255, 70, 70));
		}

		if (hitEffectTimer <= 0.f)
		{
			hitEffectTimer = 0.f;

			sprite.setColor(sf::Color::White);
		}
	}
	// hit shake effect
	if (hitShakeTimer > 0.f)
	{
		hitShakeTimer -= deltaTime;

		const float progress = hitShakeTimer / HitShakeDuration;
		const float strength = hitShakeStrength * progress;

		const float direction = static_cast<int>(hitShakeTimer * 100.f) % 2 == 0 ? 1.f : -1.f;
		
		hitShakeOffset = { strength * direction, 0.f };

		if (hitShakeTimer <= 0.f)
		{
			hitShakeTimer = 0.f;
			hitShakeOffset = { 0.f, 0.f };
		}
	}
	else
	{
		hitShakeOffset = { 0.f, 0.f };
	}
}

sf::Vector2f Unit::GetVisualSize() const
{
	const sf::FloatRect bounds = sprite.getGlobalBounds();
	return { bounds.size.x, bounds.size.y };
}

float Unit::GetVisualRadius() const
{
	const sf::Vector2f visualSize = GetVisualSize();
	constexpr float RadiusRatio = 0.1f;

	return std::min(visualSize.x, visualSize.y) * RadiusRatio;
}

float Unit::GetEffectiveAttackRangeTo(const Unit& other) const
{
	const float effectiveRange = attackRange + GetVisualRadius() + other.GetVisualRadius();

	return effectiveRange;
}
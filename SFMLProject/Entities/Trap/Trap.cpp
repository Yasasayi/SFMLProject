#include "Trap.h"
#include "Entities/Hero/Hero.h"

Trap::Trap(
    const TrapData& data,
    const sf::Texture& texture,
    sf::Vector2f position)
    :
	type(data.type),
    damage(data.damage),
    effectDamage(data.effectDamage),
    effectValue(data.effectValue),
    effectDuration(data.effectDuration),
    manaCost(data.manaCost),
    position(position),
    currentRoom({ 0, 0 }),
    texture(&texture),
    sprite(texture)
{
    sprite.setPosition(position);

    const auto size = texture.getSize();

    sprite.setOrigin({
        static_cast<float>(size.x) / 2.f,
        static_cast<float>(size.y) / 2.f
        });
}

void Trap::Render(sf::RenderTarget& target) const
{
    target.draw(sprite);
}

void Trap::Trigger(Hero& hero)
{
    if (!hero.IsAlive())
    {
        return;
    }

    hero.TakeDamage(damage);

    if (!hero.IsAlive())
    {
		return;
    }

    switch (type)
    {
    case TrapType::Damage:
        // Damage is already applied above
        break;
    case TrapType::Poison:
        hero.ApplyPoison(effectDamage, effectDuration);
        break;
    case TrapType::Slow:
        hero.ApplySlow(effectValue, effectDuration);
        break;
    default:
        break;
    }
}

int Trap::GetManaCost() const
{
    return manaCost;
}

const sf::Vector2i& Trap::GetCurrentRoom() const
{
    return currentRoom;
} 

void Trap::SetCurrentRoom(const sf::Vector2i& room)
{
    currentRoom = room;
}
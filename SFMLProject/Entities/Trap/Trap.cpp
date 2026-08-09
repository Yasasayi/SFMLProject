#include "Trap.h"
#include "Entities/Hero/Hero.h"

Trap::Trap(
    const TrapData& data,
    const sf::Texture& texture,
    sf::Vector2f position)
    :
    damage(data.damage),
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
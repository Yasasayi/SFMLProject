#pragma once

#include <SFML/Graphics.hpp>
#include "TrapData.h"

class Hero;

class Trap
{
private:
    int damage;
    int manaCost;

    sf::Vector2f position;
    sf::Vector2i currentRoom;

    const sf::Texture* texture;
    sf::Sprite sprite;

public:
    Trap(
        const TrapData& data,
        const sf::Texture& texture,
        sf::Vector2f position
    );

    void Render(sf::RenderTarget& target) const;

    void Trigger(Hero& hero);

    int GetManaCost() const;

    const sf::Vector2i& GetCurrentRoom() const;
    void SetCurrentRoom(const sf::Vector2i& room);
};
#pragma once

#include <SFML/Graphics.hpp>
#include <optional>

class TextureManager;

enum class BackgroundType
{
    MainMenu,
    Lobby,
    Dungeon,
    Shop,
    Reward
};

class BackgroundManager
{
private:
    TextureManager& textureManager;
    std::optional<sf::Sprite> backgroundSprite;
    // void ApplyBackground(const std::string& texturePath);
public:
    explicit BackgroundManager(TextureManager& textureManager);
    void SetBackground(BackgroundType type, sf::Vector2f position, sf::Vector2f size);
    void Render(sf::RenderTarget& target) const;
};
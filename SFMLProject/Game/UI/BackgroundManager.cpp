#include "BackgroundManager.h"
#include "Game/GameConfig.h"
#include "Resource/Texture/TextureManager.h"

BackgroundManager::BackgroundManager(TextureManager& textureManager)
    : textureManager(textureManager)
{
}

void BackgroundManager::SetBackground(BackgroundType type, sf::Vector2f position, sf::Vector2f size)
{
    // currentBackground = type;
	std::string texturePath;

    switch (type)
    {
    case BackgroundType::MainMenu:
        texturePath = "assets/bg/main_menu.png";
        break;
	case BackgroundType::Lobby:
        texturePath = "assets/bg/lobby.png";
		break;
    case BackgroundType::Dungeon:
        texturePath = "assets/bg/dungeon.png";
        break;
    case BackgroundType::Shop:
        texturePath = "assets/bg/shop.png";
        break;
    case BackgroundType::Reward:
        texturePath = "assets/bg/reward.png";
        break;
    }

    const sf::Texture& texture = textureManager.GetTexture(texturePath);
	backgroundSprite.emplace(texture);

    const sf::Vector2u textureSize = texture.getSize();

    backgroundSprite->setScale(
        {
            size.x / static_cast<float>(textureSize.x),
			size.y / static_cast<float>(textureSize.y)
        });
	backgroundSprite->setPosition(position);
}

void BackgroundManager::Render(sf::RenderTarget& target) const
{
    if (backgroundSprite.has_value())
    {
        target.draw(backgroundSprite.value());
    }
}
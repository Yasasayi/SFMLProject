#pragma once

#include <optional>
#include "Game/UI/Button.h"
#include "Game/UI/UITypes.h"
#include "Resource/Texture/TextureManager.h"

class MainMenuUI
{
private:
	TextureManager& textureManager;

    Button newGameButton;
    Button continueButton;
    Button loadGameButton;
    Button exitButton;

	sf::Sprite titleSprite;
public:
    MainMenuUI(const sf::Font& font, TextureManager& textureManager);

    void Update(sf::Vector2f mousePosition, bool hasSaveData);
    void Render(sf::RenderTarget& target) const;

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);
};
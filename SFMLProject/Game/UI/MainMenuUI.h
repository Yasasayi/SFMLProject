#pragma once

#include <optional>
#include "Game/UI/Button.h"
#include "Game/UI/UITypes.h"

class MainMenuUI
{
private:
    Button newGameButton;
    Button continueButton;
    Button loadGameButton;
    Button exitButton;
public:
    explicit MainMenuUI(const sf::Font& font);

    void Update(sf::Vector2f mousePosition, bool hasSaveData);
    void Render(sf::RenderTarget& target) const;

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);
};
#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include "Game/UI/UITypes.h"
#include "Game/UI/Button.h"

class StageManager;
class CurrencyManager;

class InGameHUD
{
private:
    const sf::Font& font;

    sf::RectangleShape topPanel;
    sf::RectangleShape bottomPanel;

    sf::Text stageText;
    sf::Text phaseText;
    sf::Text soulText;
    sf::Text manaText;

    Button monsterButton;
    Button trapButton;

    Button speed1Button;
    Button speed2Button;
    Button speed4Button;

    PlacementCategory selection = PlacementCategory::None;

    float currentGameSpeed = 1.f;

public:
    explicit InGameHUD(const sf::Font& font);

    void Update(
        sf::Vector2f mousePosition,
        const StageManager& stageManager,
        const CurrencyManager& currencyManager,
        float gameSpeed
    );

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);

    void Render(sf::RenderTarget& target) const;

    PlacementCategory GetSelection() const;
};
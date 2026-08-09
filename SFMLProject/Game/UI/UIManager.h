#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <optional>
#include "Game/UI/UITypes.h"

class StageManager;
class CurrencyManager;
class InGameHUD;

class UIManager
{
private:
    sf::Font font;

    UIScreen currentScreen = UIScreen::InGame;

    std::unique_ptr<InGameHUD> inGameHUD;

public:
    UIManager();
    ~UIManager();

    void Initialize(const std::string& fontPath);

    void Update(
        sf::Vector2f mousePosition,
        const StageManager& stageManager,
        const CurrencyManager& currencyManager,
        float gameSpeed
    );

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);

    void Render(sf::RenderTarget& target) const;

    void SetScreen(UIScreen screen);

    UIScreen GetCurrentScreen() const;

    const InGameHUD& GetInGameHUD() const;
};
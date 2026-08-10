#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <optional>
#include "Game/UI/UITypes.h"
#include "Entities/Monster/MonsterDataLoader.h"
#include "Entities/Trap/TrapDataLoader.h"

// main menu
class MainMenuUI;

// in game
class StageManager;
class CurrencyManager;
class InGameHUD;

class UIManager
{
private:
    sf::Font font;
    UIScreen currentScreen = UIScreen::MainMenu;

	std::unique_ptr<MainMenuUI> mainMenu;
    std::unique_ptr<InGameHUD> inGameHUD;
public:
    UIManager();
    ~UIManager();

    void Initialize(
        const std::string& fontPath, 
        const std::vector<std::string>& monsterIds,
        const std::vector<std::string>& trapIds);

    void Update(
        sf::Vector2f mousePosition,
        const StageManager& stageManager,
        const CurrencyManager& currencyManager,
        float gameSpeed,
		bool hasSaveData
    );

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);
    void Render(sf::RenderTarget& target) const;
    void SetScreen(UIScreen screen);

    UIScreen GetCurrentScreen() const;
    const InGameHUD& GetInGameHUD() const;
	std::optional<PlacementSelection> ConsumeSelection();
};
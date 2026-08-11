#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include <string>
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

	std::vector<Button> placementButtons;

    PlacementCategory category = PlacementCategory::None;
	std::optional<PlacementSelection> selection;
	std::string selectedId;

	std::vector<std::string> monsterIds;
	std::vector<std::string> trapIds;

    float currentGameSpeed = 1.f;

    void OpenPlacementList();
	void ClosePlacementList();
public:
    explicit InGameHUD(
        const sf::Font& font, 
        const std::vector<std::string>& monsterIds, 
        const std::vector<std::string>& trapIds);

    void Update(
        sf::Vector2f mousePosition,
        const StageManager& stageManager,
        const CurrencyManager& currencyManager,
        float gameSpeed
    );

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);

    void Render(sf::RenderTarget& target) const;

    PlacementCategory GetCategory() const;
	std::optional<PlacementSelection> ConsumeSelection();
	void SetPlacementIds(const std::vector<std::string>& monsterIds, const std::vector<std::string>& trapIds);
};
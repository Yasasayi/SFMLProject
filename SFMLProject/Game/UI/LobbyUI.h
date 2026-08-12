#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include "Game/UI/Button.h"
#include "Game/UI/UITypes.h"
#include "Game/Stage/StageManager.h"
#include "Game/Reward/RewardManager.h"
#include "Resource/Texture/TextureManager.h"

class LobbyUI
{
private:
	sf::Text stageText;
    sf::Text levelText;
	sf::Text expText;
	sf::Text goldText;

	sf::Sprite goldIcon;

    Button saveButton;
    Button shopButton;
    Button startStageButton;

public:
    LobbyUI(const sf::Font& font, TextureManager& textureManager);

    void Update(sf::Vector2f mousePosition, const StageManager& stageManager, const RewardManager& rewardManager);
    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);

    void Render(sf::RenderTarget& target) const;
};
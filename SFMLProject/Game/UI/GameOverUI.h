#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include "Game/UI/Button.h"
#include "Game/UI/UITypes.h"
#include "Game/Reward/RewardManager.h"

class GameOverUI
{
private:
    sf::Text gameOverText;
    sf::Text expText;
	sf::Text goldText;

    Button lobbyButton;

public:
    explicit GameOverUI(const sf::Font& font);

    void Update(sf::Vector2f mousePosition, const RewardManager& rewardManager);

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);

    void Render(sf::RenderTarget& target) const;
};
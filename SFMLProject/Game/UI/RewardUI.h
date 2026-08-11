#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include "Game/UI/Button.h"
#include "Game/UI/UITypes.h"
#include "Game/Reward/RewardManager.h"

class RewardUI
{
private:
    sf::Text clearText;
    sf::Text expText;
    sf::Text goldText;

    Button confirmButton;

public:
    explicit RewardUI(const sf::Font& font);

    void Update(sf::Vector2f mousePosition, int stage, const RewardManager& rewardManager);
    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);

    void Render(sf::RenderTarget& target) const;
};

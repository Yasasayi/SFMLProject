#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>
#include "Game/UI/Button.h"
#include "Game/UI/UITypes.h"
#include "Resource/Texture/TextureManager.h"

class MonsterDataLoader;
class TrapDataLoader;
class RewardManager;
class UpgradeManager;

class ShopUI
{
private:
    const sf::Font& font;

    sf::Text titleText;
    sf::Text goldText;

    sf::Sprite goldIcon;

    sf::Text monsterTitleText;
    sf::Text trapTitleText;

    sf::Text upgradeTitleText;
    sf::Text upgradeInfoText;

    std::vector<std::string> monsterIds;
    std::vector<std::string> trapIds;

    std::vector<Button> monsterButtons;
    std::vector<Button> trapButtons;

    Button upgradeButton;
    Button backButton;

    std::optional<std::string> selectedMonsterId;
    std::optional<std::string> selectedTrapId;

    void BuildMonsterButtons(const MonsterDataLoader& monsterDataLoader);

    void BuildTrapButtons(const TrapDataLoader& trapDataLoader);

public:
    ShopUI(
        const sf::Font& font,
        const MonsterDataLoader& monsterDataLoader,
        const TrapDataLoader& trapDataLoader,
		TextureManager& textureManager
    );

    void Update(
        sf::Vector2f mousePosition,
        const RewardManager& rewardManager,
        const UpgradeManager& upgradeManager,
        const MonsterDataLoader& monsterDataLoader,
        const TrapDataLoader& trapDataLoader
    );

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);

    void Render(sf::RenderTarget& target) const;

    std::optional<std::string> ConsumeMonsterId();
    std::optional<std::string> ConsumeTrapId();
};
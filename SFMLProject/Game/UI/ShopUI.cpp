#include <algorithm>
#include "ShopUI.h"
#include "Game/GameConfig.h"
#include "Game/Reward/RewardManager.h"
#include "Game/Upgrade/UpgradeManager.h"
#include "Entities/Monster/MonsterDataLoader.h"
#include "Entities/Trap/TrapDataLoader.h"

ShopUI::ShopUI(
    const sf::Font& font,
    const MonsterDataLoader& monsterDataLoader,
    const TrapDataLoader& trapDataLoader,
	TextureManager& textureManager)
    : font(font),
    titleText(font),
    goldText(font),
	goldIcon(textureManager.GetTexture("assets/ui/gold_icon.png")),
    monsterTitleText(font),
    trapTitleText(font),
    upgradeTitleText(font),
    upgradeInfoText(font),
    upgradeButton(font, "UPGRADE", 22),
    backButton(font, "BACK", 24)
{
    titleText.setString("SHOP");
    titleText.setCharacterSize(42);
    titleText.setPosition({
        60.f,
        40.f
        });
    
    goldIcon.setPosition({
        60.f,
        102.f
        });
    const auto goldTextureSize = goldIcon.getTexture().getSize();

    goldIcon.setScale({
        30.f /
        static_cast<float>(
            goldTextureSize.x
        ),

        30.f /
        static_cast<float>(
            goldTextureSize.y
        )
        });

    goldText.setCharacterSize(26);
    goldText.setPosition({
        98.f,
        102.f
        });

    monsterTitleText.setString(
        "MONSTER UNLOCK"
    );

    monsterTitleText.setCharacterSize(26);
    monsterTitleText.setPosition({
        60.f,
        155.f
        });

    trapTitleText.setString(
        "TRAP UNLOCK"
    );

    trapTitleText.setCharacterSize(26);
    trapTitleText.setPosition({
        60.f,
        450.f
        });

    upgradeTitleText.setString(
        "ALL MONSTER UPGRADE"
    );

    upgradeTitleText.setCharacterSize(26);
    upgradeTitleText.setPosition({
        static_cast<float>(
            Config::WindowWidth
        ) - 390.f,
        155.f
        });

    upgradeInfoText.setCharacterSize(20);
    upgradeInfoText.setPosition({
        static_cast<float>(
            Config::WindowWidth
        ) - 390.f,
        210.f
        });

    upgradeButton.SetSize({
        280.f,
        60.f
        });

    upgradeButton.SetPosition({
        static_cast<float>(
            Config::WindowWidth
        ) - 390.f,
        400.f
        });

    backButton.SetSize({
        180.f,
        55.f
        });

    backButton.SetPosition({
        60.f,
        static_cast<float>(
            Config::WindowHeight
        ) - 90.f
        });

    BuildMonsterButtons(monsterDataLoader);
	BuildTrapButtons(trapDataLoader);
}

void ShopUI::BuildMonsterButtons(const MonsterDataLoader& monsterDataLoader)
{
    monsterIds = monsterDataLoader.GetAllMonsterIds();

    std::sort(monsterIds.begin(), monsterIds.end());

    monsterButtons.clear();

    float x = 60.f;
    float y = 205.f;

    constexpr float buttonWidth = 150.f;
    constexpr float buttonHeight = 55.f;
    constexpr float gap = 12.f;

    for (const std::string& id : monsterIds)
    {
        const MonsterData& data = monsterDataLoader.GetMonsterData(id);

        const std::string label =
            data.name +
            "\n" +
            std::to_string(
                data.unlockCost
            ) +
            " G";

        monsterButtons.emplace_back(
            font,
            label,
            16
        );

        Button& button = monsterButtons.back();

        button.SetSize({
            buttonWidth,
            buttonHeight
            });

        button.SetPosition({ x, y });

        x += buttonWidth + gap;

        if (x + buttonWidth > static_cast<float>(Config::WindowWidth) - 430.f)
        {
            x = 60.f;
            y += buttonHeight + gap;
        }
    }
}

void ShopUI::BuildTrapButtons(const TrapDataLoader& trapDataLoader)
{
    trapIds = trapDataLoader.GetAllTrapIds();

    std::sort(trapIds.begin(), trapIds.end());

    trapButtons.clear();

    float x = 60.f;
    float y = 500.f;

    constexpr float buttonWidth = 150.f;
    constexpr float buttonHeight = 55.f;
    constexpr float gap = 12.f;

    for (const std::string& id : trapIds)
    {
        const TrapData& data = trapDataLoader.GetTrapData(id);

        const std::string label =
            data.name +
            "\n" +
            std::to_string(
                data.unlockCost
            ) +
            " G";

        trapButtons.emplace_back(
            font,
            label,
            16
        );

        Button& button = trapButtons.back();

        button.SetSize({
            buttonWidth,
            buttonHeight
            });

        button.SetPosition({ x, y });

        x += buttonWidth + gap;

        if (x + buttonWidth > static_cast<float>(Config::WindowWidth) - 430.f)
        {
            x = 60.f;
            y += buttonHeight + gap;
        }
    }
}

void ShopUI::Update(
    sf::Vector2f mousePosition,
    const RewardManager& rewardManager,
    const UpgradeManager& upgradeManager,
    const MonsterDataLoader& monsterDataLoader,
    const TrapDataLoader& trapDataLoader)
{
    goldText.setString(
        std::to_string(
            rewardManager.GetGold()
        )
    );

    const int upgradeLevel =
        upgradeManager.GetMonsterUpgradeLevel();

    const int upgradeCost =
        upgradeManager.GetMonsterUpgradeCost();

    upgradeInfoText.setString(
        "Level : " +
        std::to_string(
            upgradeLevel
        ) +
        "\n\nHP +10% / Level"
        "\nATK +5% / Level"
        "\nDEF +1 / Level"
        "\n\nCost : " +
        std::to_string(
            upgradeCost
        ) +
        " G"
    );

    upgradeButton.SetEnabled(
        rewardManager.GetGold() >=
        upgradeCost
    );

    upgradeButton.Update(
        mousePosition
    );

    backButton.Update(
        mousePosition
    );

    for (std::size_t i = 0;
        i < monsterButtons.size();
        ++i)
    {
        const std::string& id =
            monsterIds[i];

        const MonsterData& data =
            monsterDataLoader.GetMonsterData(
                id
            );

        const bool unlocked =
            upgradeManager.IsMonsterUnlocked(
                id
            );

        monsterButtons[i].SetSelected(
            unlocked
        );

        monsterButtons[i].SetEnabled(
            !unlocked &&
            rewardManager.GetGold() >=
            data.unlockCost
        );

        monsterButtons[i].Update(
            mousePosition
        );
    }

    for (std::size_t i = 0;
        i < trapButtons.size();
        ++i)
    {
        const std::string& id =
            trapIds[i];

        const TrapData& data =
            trapDataLoader.GetTrapData(
                id
            );

        const bool unlocked =
            upgradeManager.IsTrapUnlocked(
                id
            );

        trapButtons[i].SetSelected(
            unlocked
        );

        trapButtons[i].SetEnabled(
            !unlocked &&
            rewardManager.GetGold() >=
            data.unlockCost
        );

        trapButtons[i].Update(
            mousePosition
        );
    }
}

std::optional<UIAction> ShopUI::HandleMousePressed(sf::Vector2f mousePosition)
{
    for (std::size_t i = 0; i < monsterButtons.size(); ++i)
    {
        if (!monsterButtons[i].Contains(mousePosition))
        {
            continue;
        }

        selectedMonsterId =
            monsterIds[i];

        return UIAction::
            BuyMonsterUnlock;
    }

    for (std::size_t i = 0;
        i < trapButtons.size();
        ++i)
    {
        if (!trapButtons[i].Contains(
            mousePosition))
        {
            continue;
        }

        selectedTrapId =
            trapIds[i];

        return UIAction::
            BuyTrapUnlock;
    }

    if (upgradeButton.Contains(
        mousePosition))
    {
        return UIAction::
            UpgradeMonsters;
    }

    if (backButton.Contains(
        mousePosition))
    {
        return UIAction::
            ReturnToLobby;
    }

    return std::nullopt;
}

void ShopUI::Render(sf::RenderTarget& target) const
{
    target.draw(titleText);
	target.draw(goldIcon);
    target.draw(goldText);

    target.draw(
        monsterTitleText
    );

    target.draw(
        trapTitleText
    );

    target.draw(
        upgradeTitleText
    );

    target.draw(
        upgradeInfoText
    );

    for (const Button& button :
        monsterButtons)
    {
        button.Render(target);
    }

    for (const Button& button :
        trapButtons)
    {
        button.Render(target);
    }

    upgradeButton.Render(
        target
    );

    backButton.Render(
        target
    );
}

std::optional<std::string> ShopUI::ConsumeMonsterId()
{
    const auto result =
        selectedMonsterId;

    selectedMonsterId.reset();

    return result;
}

std::optional<std::string> ShopUI::ConsumeTrapId()
{
    const auto result =
        selectedTrapId;

    selectedTrapId.reset();

    return result;
}
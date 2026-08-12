#include <string>
#include "Game/GameConfig.h"
#include "Game/Stage/StageManager.h"
#include "Game/Currency/CurrencyManager.h"
#include "InGameHUD.h"
#include "Entities/Monster/MonsterDataLoader.h"
#include "Entities/Trap/TrapDataLoader.h"

#include <iostream> // debug

InGameHUD::InGameHUD(
    const sf::Font& font,
    const std::vector<std::string>& monsterIds,
    const std::vector<std::string>& trapIds,
	const MonsterDataLoader& monsterDataLoader,
	const TrapDataLoader& trapDataLoader,
    TextureManager& textureManager)
    : font(font), monsterIds(monsterIds), trapIds(trapIds), monsterDataLoader(monsterDataLoader), trapDataLoader(trapDataLoader),

	soulIcon(textureManager.GetTexture("assets/ui/soul_icon.png")),
    manaIcon(textureManager.GetTexture("assets/ui/mana_icon.png")),

	soulCostTexture(textureManager.GetTexture("assets/ui/soul_icon.png")),
	manaCostTexture(textureManager.GetTexture("assets/ui/mana_icon.png")),

    stageText(font, "", 20),
    phaseText(font, "", 22),
    soulText(font, "", 20),
    manaText(font, "", 20),

    monsterButton(font, "Monster"),
    trapButton(font, "Trap"),

    speed1Button(font, "1x"),
    speed2Button(font, "2x"),
    speed4Button(font, "4x")
{
    topPanel.setSize(
        {
            static_cast<float>(Config::WindowWidth),
            62.f
        }
    );

    topPanel.setPosition({ 0.f, 0.f });

    topPanel.setFillColor(
        sf::Color(25, 23, 22, 235)
    );

    bottomPanel.setSize(
        {
            static_cast<float>(Config::WindowWidth),
            70.f
        }
    );

    bottomPanel.setPosition(
        {
            0.f,
            static_cast<float>(Config::WindowHeight) - 70.f
        }
    );

    bottomPanel.setFillColor(
        sf::Color(25, 23, 22, 235)
    );

    soulIcon.setPosition({
    Config::WindowWidth - 285.f,
    15.f
        });

    manaIcon.setPosition({
        Config::WindowWidth - 155.f,
        15.f
        });

    const auto soulSize =
        soulIcon.getTexture().getSize();

    soulIcon.setScale({
        28.f /
        static_cast<float>(
            soulSize.x
        ),

        28.f /
        static_cast<float>(
            soulSize.y
        )
        });

    const auto manaSize =
        manaIcon.getTexture().getSize();

    manaIcon.setScale({
        28.f /
        static_cast<float>(
            manaSize.x
        ),

        28.f /
        static_cast<float>(
            manaSize.y
        )
        });

    stageText.setPosition({ 20.f, 18.f });

    phaseText.setPosition(
        {
            Config::WindowWidth * 0.5f - 40.f,
            17.f
        }
    );

    soulText.setPosition(
        {
            Config::WindowWidth - 248.f,
            18.f
        }
    );

    manaText.setPosition(
        {
            Config::WindowWidth - 118.f,
            18.f
        }
    );

    const float bottomY =
        static_cast<float>(Config::WindowHeight) -
        56.f;

    monsterButton.SetPosition(
        { 18.f, bottomY }
    );

    trapButton.SetPosition(
        { 160.f, bottomY }
    );

    monsterButton.SetSize({ 130.f, 42.f });
    trapButton.SetSize({ 150.f, 42.f });

    speed1Button.SetSize({ 55.f, 42.f });
    speed2Button.SetSize({ 55.f, 42.f });
    speed4Button.SetSize({ 55.f, 42.f });

    speed1Button.SetPosition(
        {
            Config::WindowWidth - 200.f,
            bottomY
        }
    );

    speed2Button.SetPosition(
        {
            Config::WindowWidth - 138.f,
            bottomY
        }
    );

    speed4Button.SetPosition(
        {
            Config::WindowWidth - 76.f,
            bottomY
        }
    );
}

void InGameHUD::Update(sf::Vector2f mousePosition, const StageManager& stageManager, const CurrencyManager& currencyManager, float gameSpeed)
{
    stageText.setString(
        "Stage " +
        std::to_string(stageManager.GetCurrentStage()) +
        "   Day " +
        std::to_string(stageManager.GetCurrentDay())
    );

    if (stageManager.IsDay())
    {
        phaseText.setString("DAY");
    }
    else if (stageManager.IsNight())
    {
        phaseText.setString("NIGHT");
    }
    else
    {
        phaseText.setString("GAME OVER");
    }

    soulText.setString(std::to_string(currencyManager.GetSoul()));

    manaText.setString(std::to_string(currencyManager.GetMana()));

    currentGameSpeed = gameSpeed;

	const bool canPlace = stageManager.IsNight();

    monsterButton.SetSelected(category == PlacementCategory::Monster);
	monsterButton.SetEnabled(canPlace);

    trapButton.SetSelected(category == PlacementCategory::Trap);
	trapButton.SetEnabled(canPlace);

    if (!canPlace)
    {
        category = PlacementCategory::None;
		selection.reset();
        ClosePlacementList();
	}

    speed1Button.SetSelected(currentGameSpeed == 1.f);
    speed2Button.SetSelected(currentGameSpeed == 2.f);
    speed4Button.SetSelected(currentGameSpeed == 4.f);
    monsterButton.Update(mousePosition);
    trapButton.Update(mousePosition);

    speed1Button.Update(mousePosition);
    speed2Button.Update(mousePosition);
    speed4Button.Update(mousePosition);

    const std::vector<std::string>* ids = nullptr;

    if (category == PlacementCategory::Monster)
    {
        ids = &monsterIds;
    }
    else if (category == PlacementCategory::Trap)
    {
        ids = &trapIds;
    }

    for (std::size_t i = 0; i < placementButtons.size(); ++i)
    {
        if (ids != nullptr)
        {
			// std::cout << "Placement Button " << i << ": " << (*ids)[i] << ", Selected: " << ((*ids)[i] == selectedId) << std::endl; // Debug output
            placementButtons[i].SetSelected((*ids)[i] == selectedId);
		}

		placementButtons[i].Update(mousePosition);
	}
}

std::optional<UIAction> InGameHUD::HandleMousePressed(sf::Vector2f mousePosition)
{
	const std::vector<std::string>* ids = nullptr;

    if (category == PlacementCategory::Monster)
    {
        ids = &monsterIds;
    }
    else if (category == PlacementCategory::Trap)
    {
        ids = &trapIds;
	}

    if (ids != nullptr)
    {
        for (std::size_t i = 0; i < placementButtons.size(); ++i)
        {
            if (placementButtons[i].Contains(mousePosition))
            {
				selectedId = (*ids)[i];
                selection = PlacementSelection{ category, selectedId };
                return UIAction::None;
			}
        }
	}

    if (monsterButton.Contains(mousePosition))
    {
        if (category == PlacementCategory::Monster)
        {
            category = PlacementCategory::None;
            ClosePlacementList();
        }
        else
        {
            category = PlacementCategory::Monster;
            OpenPlacementList();
        }

        return UIAction::SelectMonster;
    }

    if (trapButton.Contains(mousePosition))
    {
        if (category == PlacementCategory::Trap)
        {
            category = PlacementCategory::None;
            ClosePlacementList();
        }
        else
        {
            category = PlacementCategory::Trap;
            OpenPlacementList();
        }

        return UIAction::SelectTrap;
    }

    if (speed1Button.Contains(mousePosition))
    {
        return UIAction::Speed1;
    }

    if (speed2Button.Contains(mousePosition))
    {
        return UIAction::Speed2;
    }

    if (speed4Button.Contains(mousePosition))
    {
        return UIAction::Speed4;
    }

    return std::nullopt;
}

void InGameHUD::Render(sf::RenderTarget& target) const
{
    target.draw(topPanel);
    target.draw(bottomPanel);

    target.draw(stageText);
    target.draw(phaseText);

	target.draw(soulIcon);
	target.draw(manaIcon);

    target.draw(soulText);
    target.draw(manaText);

    monsterButton.Render(target);
    trapButton.Render(target);

    for (std::size_t i = 0; i < placementButtons.size(); ++i)
    {
        const Button& button =
            placementButtons[i];

        button.Render(target);

        const sf::Texture* costTexture =
            nullptr;

        if (category ==
            PlacementCategory::Monster)
        {
            costTexture = &soulCostTexture;
        }
        else if (category ==
            PlacementCategory::Trap)
        {
            costTexture = &manaCostTexture;
        }

        if (costTexture == nullptr)
        {
            continue;
        }

        sf::Sprite costIcon(*costTexture);

        constexpr float IconSize = 18.f;

        const sf::Vector2u textureSize = costTexture->getSize();

        costIcon.setScale({
            IconSize /
            static_cast<float>(
                textureSize.x
            ),

            IconSize /
            static_cast<float>(
                textureSize.y
            )
            });

        const sf::Vector2f buttonPosition =
            button.GetPosition();

        const sf::Vector2f buttonSize =
            button.GetSize();

        costIcon.setPosition({
            buttonPosition.x +
            buttonSize.x * 0.5f -
            25.f,

            buttonPosition.y +
            27.f
            });

        target.draw(
            costIcon
        );
    }

    speed1Button.Render(target);
    speed2Button.Render(target);
    speed4Button.Render(target);
}

PlacementCategory InGameHUD::GetCategory() const
{
    return category;
}

std::optional<PlacementSelection> InGameHUD::ConsumeSelection()
{
    if (!selection.has_value())
    {
        return std::nullopt;
	}

	auto result = selection;

	selection.reset();

    return result;
}

void InGameHUD::OpenPlacementList()
{
    placementButtons.clear();

    const std::vector<std::string>* ids = nullptr;

    if (category == PlacementCategory::Monster)
    {
        ids = &monsterIds;
    }
    else if (category == PlacementCategory::Trap)
    {
        ids = &trapIds;
    }
    else
    {
        return;
    }

    float x = 18.f;

    const float y = static_cast<float>(Config::WindowHeight) - 110.f;

    for (const std::string& id : *ids)
    {
        std::string label;

        if (category == PlacementCategory::Monster)
        {
            const MonsterData& data = monsterDataLoader.GetMonsterData(id);
            label = data.name + "\n  " + std::to_string(data.soulCost);
        }
        else if (category == PlacementCategory::Trap)
        {
            const TrapData& data = trapDataLoader.GetTrapData(id);
            label = data.name + "\n    " + std::to_string(data.manaCost);
		}

        placementButtons.emplace_back(
            font,
            label,
            15
        );

        Button& button = placementButtons.back();

        button.SetSize({ 150.f, 48.f });
        button.SetPosition({ x, y });

        x += 158.f;
    }
}

void InGameHUD::ClosePlacementList()
{
    placementButtons.clear();
}

void InGameHUD::SetPlacementIds(const std::vector<std::string>& monsterIds, const std::vector<std::string>& trapIds)
{
    this->monsterIds = monsterIds;
    this->trapIds = trapIds;

	category = PlacementCategory::None;

	selection.reset();
	selectedId.clear();

	ClosePlacementList();
}
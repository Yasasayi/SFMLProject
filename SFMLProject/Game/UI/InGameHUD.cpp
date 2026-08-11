#include <string>
#include "Game/GameConfig.h"
#include "Game/Stage/StageManager.h"
#include "Game/Currency/CurrencyManager.h"
#include "InGameHUD.h"

#include <iostream> // debug

InGameHUD::InGameHUD(
    const sf::Font& font,
    const std::vector<std::string>& monsterIds,
    const std::vector<std::string>& trapIds)
    : font(font), monsterIds(monsterIds), trapIds(trapIds),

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

    stageText.setPosition({ 20.f, 18.f });

    phaseText.setPosition(
        {
            Config::WindowWidth * 0.5f - 40.f,
            17.f
        }
    );

    soulText.setPosition(
        {
            Config::WindowWidth - 260.f,
            18.f
        }
    );

    manaText.setPosition(
        {
            Config::WindowWidth - 140.f,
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

    soulText.setString(
        "Soul " +
        std::to_string(currencyManager.GetSoul())
    );

    manaText.setString(
        "Mana " +
        std::to_string(currencyManager.GetMana())
    );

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
    target.draw(soulText);
    target.draw(manaText);

    monsterButton.Render(target);
    trapButton.Render(target);

    for (const Button& button : placementButtons)
    {
        button.Render(target);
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
        placementButtons.emplace_back(
            font,
            id,
            16
        );

        Button& button = placementButtons.back();

        button.SetSize({ 130.f, 36.f });
        button.SetPosition({ x, y });

        x += 138.f;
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
#include <algorithm>
#include "LoadoutUI.h"
#include "Game/GameConfig.h"
#include "Entities/Monster/MonsterDataLoader.h"
#include "Entities/Trap/TrapDataLoader.h"

LoadoutUI::LoadoutUI(const sf::Font& font, const MonsterDataLoader& monsterDataLoader, const TrapDataLoader& trapDataLoader)
    :
    font(font),
    monsterDataLoader(monsterDataLoader),
    trapDataLoader(trapDataLoader),

    titleText(font),
    monsterTitleText(font),
    monsterCountText(font),

    trapTitleText(font),
    trapCountText(font),

    startButton(font, "START", 28),
    backButton(font, "BACK", 24)
{
    const float windowWidth = static_cast<float>(Config::WindowWidth);

    titleText.setString("STAGE LOADOUT");
    titleText.setCharacterSize(42);
    titleText.setPosition({
        windowWidth * 0.5f - titleText.getLocalBounds().size.x * 0.5f,
        50.f
        });

    monsterTitleText.setString("MONSTERS");
    monsterTitleText.setCharacterSize(28);
    monsterTitleText.setPosition({
        100.f,
        140.f
        });

    monsterCountText.setCharacterSize(22);
    monsterCountText.setPosition({
        100.f,
        180.f
        });

    trapTitleText.setString("TRAPS");
    trapTitleText.setCharacterSize(28);
    trapTitleText.setPosition({
        100.f,
        380.f
        });

    trapCountText.setCharacterSize(22);
    trapCountText.setPosition({
        100.f,
        420.f
        });

    startButton.SetSize({
        260.f,
        65.f
        });

    backButton.SetSize({
        180.f,
        55.f
        });

    startButton.SetPosition({
        windowWidth - 300.f,
        static_cast<float>(
            Config::WindowHeight
        ) - 100.f
        });

    backButton.SetPosition({
        40.f,
        static_cast<float>(
            Config::WindowHeight
        ) - 90.f
        });
}

bool LoadoutUI::ContainsId(const std::vector<std::string>& ids, const std::string& id) const
{
    return std::find(ids.begin(), ids.end(), id) != ids.end();
}

void LoadoutUI::SetOptions(
    const std::vector<std::string>& newMonsterIds,
    const std::vector<std::string>& newTrapIds,
    const std::vector<std::string>& currentMonsterIds,
    const std::vector<std::string>& currentTrapIds)
{
    monsterIds = newMonsterIds;
    trapIds = newTrapIds;

    selectedMonsterIds.clear();
    selectedTrapIds.clear();

    for (const std::string& id : currentMonsterIds)
    {
        if (!ContainsId(monsterIds, id))
        {
            continue;
        }

        if (selectedMonsterIds.size() >= MaxSelectionCount)
        {
            break;
        }

        selectedMonsterIds.push_back(id);
    }

    for (const std::string& id : currentTrapIds)
    {
        if (!ContainsId(trapIds, id))
        {
            continue;
        }

        if (selectedTrapIds.size() >= MaxSelectionCount)
        {
            break;
        }

        selectedTrapIds.push_back(id);
    }

    RebuildButtons();
}

void LoadoutUI::RebuildButtons()
{
    monsterButtons.clear();
    trapButtons.clear();

    float x = 100.f;
    float y = 230.f;

    constexpr float buttonWidth = 150.f;
    constexpr float buttonHeight = 50.f;
    constexpr float gap = 15.f;

    for (const std::string& id : monsterIds)
    {
		const MonsterData& data = monsterDataLoader.GetMonsterData(id);

        monsterButtons.emplace_back(font, data.name, 18);

        Button& button = monsterButtons.back();

        button.SetSize({
            buttonWidth,
            buttonHeight
            });

        button.SetPosition({ x, y });

        x += buttonWidth + gap;

        if (x + buttonWidth > static_cast<float>(Config::WindowWidth) - 100.f)
        {
            x = 100.f;
            y += buttonHeight + gap;
        }
    }

    x = 100.f;
    y = 470.f;

    for (const std::string& id : trapIds)
    {
		const TrapData& data = trapDataLoader.GetTrapData(id);

        trapButtons.emplace_back(font, data.name, 18);

        Button& button = trapButtons.back();

        button.SetSize({
            buttonWidth,
            buttonHeight
            });

        button.SetPosition({ x, y });

        x += buttonWidth + gap;

        if (x + buttonWidth > static_cast<float>(Config::WindowWidth) - 100.f)
        {
            x = 100.f;
            y += buttonHeight + gap;
        }
    }
}

void LoadoutUI::ToggleMonster(const std::string& id)
{
    const auto it =
        std::find(
            selectedMonsterIds.begin(),
            selectedMonsterIds.end(),
            id
        );

    if (it != selectedMonsterIds.end())
    {
        selectedMonsterIds.erase(it);

        return;
    }

    if (selectedMonsterIds.size() >= MaxSelectionCount)
    {
        return;
    }

    selectedMonsterIds.push_back(id);
}

void LoadoutUI::ToggleTrap(const std::string& id)
{
    const auto it =
        std::find(
            selectedTrapIds.begin(),
            selectedTrapIds.end(),
            id
        );

    if (it != selectedTrapIds.end())
    {
        selectedTrapIds.erase(it);

        return;
    }

    if (selectedTrapIds.size() >= MaxSelectionCount)
    {
        return;
    }

    selectedTrapIds.push_back(id);
}

bool LoadoutUI::CanStart() const
{
    const std::size_t requiredMonsters =
        std::min(
            MaxSelectionCount,
            monsterIds.size()
        );

    const std::size_t requiredTraps =
        std::min(
            MaxSelectionCount,
            trapIds.size()
        );

    return selectedMonsterIds.size() == requiredMonsters && selectedTrapIds.size() == requiredTraps;
}

void LoadoutUI::Update(sf::Vector2f mousePosition)
{
    monsterCountText.setString(
        "Selected : " +
        std::to_string(
            selectedMonsterIds.size()
        ) +
        " / " +
        std::to_string(
            std::min(
                MaxSelectionCount,
                monsterIds.size()
            )
        )
    );

    trapCountText.setString(
        "Selected : " +
        std::to_string(
            selectedTrapIds.size()
        ) +
        " / " +
        std::to_string(
            std::min(
                MaxSelectionCount,
                trapIds.size()
            )
        )
    );

    for (std::size_t i = 0; i < monsterButtons.size(); ++i)
    {
        monsterButtons[i].SetSelected(
            ContainsId(
                selectedMonsterIds,
                monsterIds[i]
            )
        );

        monsterButtons[i].Update(mousePosition);
    }

    for (std::size_t i = 0; i < trapButtons.size(); ++i)
    {
        trapButtons[i].SetSelected(
            ContainsId(
                selectedTrapIds,
                trapIds[i]
            )
        );

        trapButtons[i].Update(mousePosition);
    }

    startButton.SetEnabled(CanStart());

    startButton.Update(mousePosition);

    backButton.Update(mousePosition);
}

std::optional<UIAction> LoadoutUI::HandleMousePressed(sf::Vector2f mousePosition)
{
    for (std::size_t i = 0; i < monsterButtons.size(); ++i)
    {
        if (!monsterButtons[i].Contains(mousePosition))
        {
            continue;
        }

        ToggleMonster(monsterIds[i]);

        return UIAction::ToggleLoadoutMonster;
    }

    for (std::size_t i = 0; i < trapButtons.size(); ++i)
    {
        if (!trapButtons[i].Contains(mousePosition))
        {
            continue;
        }

        ToggleTrap(trapIds[i]);

        return UIAction::ToggleLoadoutTrap;
    }

    if (startButton.Contains(mousePosition))
    {
        return UIAction::ConfirmLoadout;
    }

    if (backButton.Contains(mousePosition))
    {
        return UIAction::CancelLoadout;
    }

    return std::nullopt;
}

void LoadoutUI::Render(sf::RenderTarget& target) const
{
    target.draw(titleText);

    target.draw(monsterTitleText);
    target.draw(monsterCountText);

    target.draw(trapTitleText);
    target.draw(trapCountText);

    for (const Button& button : monsterButtons)
    {
        button.Render(target);
    }

    for (const Button& button : trapButtons)
    {
        button.Render(target);
    }

    startButton.Render(target);
    backButton.Render(target);
}

const std::vector<std::string>& LoadoutUI::GetSelectedMonsterIds() const
{
    return selectedMonsterIds;
}

const std::vector<std::string>& LoadoutUI::GetSelectedTrapIds() const
{
    return selectedTrapIds;
}
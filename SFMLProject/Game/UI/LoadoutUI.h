#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>
#include "Game/UI/Button.h"
#include "Game/UI/UITypes.h"

class MonsterDataLoader;
class TrapDataLoader;

class LoadoutUI
{
private:
    const sf::Font& font;

    sf::Text titleText;

    sf::Text monsterTitleText;
    sf::Text monsterCountText;

    sf::Text trapTitleText;
    sf::Text trapCountText;

    std::vector<std::string> monsterIds;
    std::vector<std::string> trapIds;

    std::vector<std::string> selectedMonsterIds;
    std::vector<std::string> selectedTrapIds;

    std::vector<Button> monsterButtons;
    std::vector<Button> trapButtons;

    Button startButton;
    Button backButton;

	const MonsterDataLoader& monsterDataLoader;
	const TrapDataLoader& trapDataLoader;

    static constexpr std::size_t MaxSelectionCount = 3;

    bool ContainsId(const std::vector<std::string>& ids, const std::string& id) const;

    void ToggleMonster(const std::string& id);
    void ToggleTrap(const std::string& id);

    void RebuildButtons();
public:
    LoadoutUI(const sf::Font& font, const MonsterDataLoader& monsterDataLoader, const TrapDataLoader& trapDataLoader);

    void SetOptions(
        const std::vector<std::string>& monsterIds,
        const std::vector<std::string>& trapIds,
        const std::vector<std::string>& currentMonsterIds,
        const std::vector<std::string>& currentTrapIds
    );

    void Update(
        sf::Vector2f mousePosition
    );

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);

    void Render(sf::RenderTarget& target) const;

    const std::vector<std::string>& GetSelectedMonsterIds() const;
    const std::vector<std::string>& GetSelectedTrapIds() const;

    bool CanStart() const;
};
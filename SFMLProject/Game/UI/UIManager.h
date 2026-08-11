#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <optional>
#include "Game/UI/UITypes.h"
#include "Resource/Texture/TextureManager.h"
#include "Entities/Monster/MonsterDataLoader.h"
#include "Entities/Trap/TrapDataLoader.h"

// ui screens
class MainMenuUI;
class IntroUI;
class LobbyUI;
class RewardUI;
class GameOverUI;
class LoadoutUI;

// in game
class StageManager;
class CurrencyManager;
class RewardManager;
class InGameHUD;

class UIManager
{
private:
    sf::Font font;
    UIScreen currentScreen = UIScreen::MainMenu;

	std::unique_ptr<MainMenuUI> mainMenu;
	std::unique_ptr<IntroUI> introUI;
	std::unique_ptr<LobbyUI> lobbyUI;
	std::unique_ptr<RewardUI> rewardUI;
	std::unique_ptr<GameOverUI> gameOverUI;
    std::unique_ptr<InGameHUD> inGameHUD;
	std::unique_ptr<LoadoutUI> loadoutUI;
public:
    UIManager();
    ~UIManager();

    void Initialize(
        const std::string& fontPath, 
        const std::vector<std::string>& monsterIds,
        const std::vector<std::string>& trapIds,
        TextureManager& textureManager);

    void Update(
		float deltaTime,
        sf::Vector2f mousePosition,
        const StageManager& stageManager,
        const CurrencyManager& currencyManager,
		const RewardManager& rewardManager,
        float gameSpeed,
		bool hasSaveData,
		bool introFastForward
    );

	bool IsIntroFinished() const;
	void ResetIntro();

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);
    void Render(sf::RenderTarget& target) const;
    void SetScreen(UIScreen screen);

    UIScreen GetCurrentScreen() const;
    const InGameHUD& GetInGameHUD() const;
	std::optional<PlacementSelection> ConsumeSelection();


    void OpenLoadout(
        const std::vector<std::string>& monsterIds,
        const std::vector<std::string>& trapIds,
        const std::vector<std::string>& selectedMonsterIds,
        const std::vector<std::string>& selectedTrapIds
    );

    const std::vector<std::string>& GetSelectedLoadoutMonsters() const;
    const std::vector<std::string>& GetSelectedLoadoutTraps() const;
	void SetInGameLoadout(const std::vector<std::string>& monsterIds, const std::vector<std::string>& trapIds);
};
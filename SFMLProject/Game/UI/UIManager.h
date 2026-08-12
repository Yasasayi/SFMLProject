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
class ShopUI;
class InGameHUD;
class SaveLoadUI;

// managers
class StageManager;
class CurrencyManager;
class RewardManager;
class UpgradeManager;
class SaveManager;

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
	std::unique_ptr<ShopUI> shopUI;
	std::unique_ptr<SaveLoadUI> saveLoadUI;
public:
    UIManager();
    ~UIManager();

    void Initialize(
        const std::string& fontPath, 
        const std::vector<std::string>& monsterIds,
        const std::vector<std::string>& trapIds,
		const MonsterDataLoader& monsterDataLoader,
		const TrapDataLoader& trapDataLoader,
        TextureManager& textureManager,
        const SaveManager& saveManager);

    void Update(
		float deltaTime,
        sf::Vector2f mousePosition,
        const StageManager& stageManager,
        const CurrencyManager& currencyManager,
		const RewardManager& rewardManager,
		const UpgradeManager& upgradeManager,
		const MonsterDataLoader& monsterDataLoader,
		const TrapDataLoader& trapDataLoader,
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

    std::optional<std::string> ConsumeShopMonsterId();
    std::optional<std::string> ConsumeShopTrapId();

    void OpenSaveSlots();
    void OpenLoadSlots();

    std::optional<int> ConsumeSaveSlot();
    std::optional<int> ConsumeDeleteSaveSlot();

    SaveSlotMode GetSaveSlotMode() const;

    void RefreshSaveSlots();
};
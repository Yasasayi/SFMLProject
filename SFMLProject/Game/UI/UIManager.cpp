#include <stdexcept>
#include "UIManager.h"
#include "Game/UI/IntroUI.h"
#include "Game/UI/MainMenuUI.h"
#include "Game/UI/LobbyUI.h"
#include "Game/UI/RewardUI.h"
#include "Game/UI/GameOverUI.h"
#include "Game/UI/InGameHUD.h"
#include "Game/UI/LoadoutUI.h"
#include "Game/UI/ShopUI.h"
#include "Game/UI/SaveLoadUI.h"
#include "Game/Save/SaveManager.h"

UIManager::UIManager() {}
UIManager::~UIManager() = default;

void UIManager::Initialize(
    const std::string& fontPath,
    const std::vector<std::string>& monsterIds,
    const std::vector<std::string>& trapIds,
	const MonsterDataLoader& monsterDataLoader,
	const TrapDataLoader& trapDataLoader,
	TextureManager& textureManager,
    const SaveManager& saveManager)
{
    if (!font.openFromFile(fontPath))
    {
        throw std::runtime_error(
            "Failed to load font: " +
            fontPath
        );
    }
    
	introUI = std::make_unique<IntroUI>(font);
	mainMenu = std::make_unique<MainMenuUI>(font, textureManager);
	lobbyUI = std::make_unique<LobbyUI>(font, textureManager);
	rewardUI = std::make_unique<RewardUI>(font);
	gameOverUI = std::make_unique<GameOverUI>(font);
    inGameHUD = std::make_unique<InGameHUD>(font, monsterIds, trapIds, monsterDataLoader, trapDataLoader, textureManager);
	loadoutUI = std::make_unique<LoadoutUI>(font, monsterDataLoader, trapDataLoader);
	shopUI = std::make_unique<ShopUI>(font, monsterDataLoader, trapDataLoader, textureManager);
	saveLoadUI = std::make_unique<SaveLoadUI>(font, saveManager);
}

void UIManager::Update(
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
    bool introFastForward)
{
    switch (currentScreen)
    {
        case UIScreen::MainMenu:
			mainMenu->Update(mousePosition, hasSaveData);
            break;
	    case UIScreen::Intro:
			introUI->Update(deltaTime, introFastForward);
            break;
		case UIScreen::SaveLoad:
			saveLoadUI->Update(mousePosition);
            break;
        case UIScreen::Lobby:
            lobbyUI->Update(mousePosition, stageManager, rewardManager);
			break;
        case UIScreen::InGame:
            inGameHUD->Update(
                mousePosition,
                stageManager,
                currencyManager,
                gameSpeed
            );
            break;
        case UIScreen::Shop:
            shopUI->Update(
                mousePosition,
                rewardManager,
                upgradeManager,
                monsterDataLoader,
                trapDataLoader
			);
            break;
        case UIScreen::Loadout:
            loadoutUI->Update(mousePosition);
			break;
        case UIScreen::Reward:
            rewardUI->Update(mousePosition, stageManager.GetCurrentStage(), rewardManager);
            break;
        case UIScreen::GameOver:
            gameOverUI->Update(mousePosition, rewardManager);
            break;
        default:
            throw std::runtime_error("Unknown UI screen");
    }
}

std::optional<UIAction> UIManager::HandleMousePressed(sf::Vector2f mousePosition)
{
    switch (currentScreen)
    {
        case UIScreen::MainMenu:
            return mainMenu->HandleMousePressed(mousePosition);
        case UIScreen::Intro:
			// return introUI->HandleMousePressed(mousePosition);
            break;
        case UIScreen::SaveLoad:
			return saveLoadUI->HandleMousePressed(mousePosition);
		case UIScreen::Lobby:
			return lobbyUI->HandleMousePressed(mousePosition);
        case UIScreen::InGame:
            return inGameHUD->HandleMousePressed(mousePosition);
        case UIScreen::Shop:
            return shopUI->HandleMousePressed(mousePosition);
		case UIScreen::Loadout:
            return loadoutUI->HandleMousePressed(mousePosition);
        case UIScreen::Reward:
            return rewardUI->HandleMousePressed(mousePosition);
            break;
        case UIScreen::GameOver:
            return gameOverUI->HandleMousePressed(mousePosition);
            break;
        default:
            throw std::runtime_error("Unknown UI screen");
            break;
	}

    return std::nullopt;
}

void UIManager::Render(sf::RenderTarget& target) const
{
    switch (currentScreen)
    {
        case UIScreen::MainMenu:
            mainMenu->Render(target);
            break;
        case UIScreen::Intro:
            introUI->Render(target);
			break;
		case UIScreen::SaveLoad:
			saveLoadUI->Render(target);
			break;
        case UIScreen::Lobby:
            lobbyUI->Render(target);
            break;
        case UIScreen::InGame:
            inGameHUD->Render(target);
            break;
        case UIScreen::Shop:
            shopUI->Render(target);
            break;
		case UIScreen::Loadout:
            loadoutUI->Render(target);
			break;
        case UIScreen::Reward:
            rewardUI->Render(target);
            break;
        case UIScreen::GameOver:
            gameOverUI->Render(target);
            break;
        default:
            throw std::runtime_error("Unknown UI screen");
	}
}

void UIManager::SetScreen(UIScreen screen)
{
    currentScreen = screen;
}

UIScreen UIManager::GetCurrentScreen() const
{
    return currentScreen;
}

const InGameHUD& UIManager::GetInGameHUD() const
{
    return *inGameHUD;
}

std::optional<PlacementSelection> UIManager::ConsumeSelection()
{
    if (currentScreen == UIScreen::InGame)
    {
        return inGameHUD->ConsumeSelection();
    }

    return std::nullopt;
}

bool UIManager::IsIntroFinished() const
{
	return introUI != nullptr && introUI->IsFinished();
}

void UIManager::ResetIntro()
{
    if (introUI != nullptr)
    {
        introUI->Reset();
    }
}

void UIManager::OpenLoadout(
    const std::vector<std::string>& monsterIds,
    const std::vector<std::string>& trapIds,
    const std::vector<std::string>& selectedMonsterIds,
    const std::vector<std::string>& selectedTrapIds)
{
    loadoutUI->SetOptions(
        monsterIds,
        trapIds,
        selectedMonsterIds,
        selectedTrapIds
    );

    SetScreen(UIScreen::Loadout);
}

const std::vector<std::string>& UIManager::GetSelectedLoadoutMonsters() const
{
    return loadoutUI->GetSelectedMonsterIds();
}

const std::vector<std::string>& UIManager::GetSelectedLoadoutTraps() const
{
    return loadoutUI->GetSelectedTrapIds();
}

void UIManager::SetInGameLoadout(const std::vector<std::string>& monsterIds, const std::vector<std::string>& trapIds)
{
	inGameHUD->SetPlacementIds(monsterIds, trapIds);
}

std::optional<std::string> UIManager::ConsumeShopMonsterId()
{
    if (!shopUI)
    {
        return std::nullopt;
	}

    return shopUI->ConsumeMonsterId();
}

std::optional<std::string> UIManager::ConsumeShopTrapId()
{
    if (!shopUI)
    {
        return std::nullopt;
    }
    return shopUI->ConsumeTrapId();
}

void UIManager::OpenSaveSlots()
{
    saveLoadUI->Open(SaveSlotMode::Save);

    SetScreen(UIScreen::SaveLoad);
}

void UIManager::OpenLoadSlots()
{
    saveLoadUI->Open(SaveSlotMode::Load);

    SetScreen(UIScreen::SaveLoad);
}

std::optional<int> UIManager::ConsumeSaveSlot()
{
    return saveLoadUI->ConsumeSelectedSlot();
}

std::optional<int> UIManager::ConsumeDeleteSaveSlot()
{
    return saveLoadUI->ConsumeDeleteSlot();
}

SaveSlotMode UIManager::GetSaveSlotMode() const
{
    return saveLoadUI->GetMode();
}

void UIManager::RefreshSaveSlots()
{
	saveLoadUI->RefreshSlots();
}
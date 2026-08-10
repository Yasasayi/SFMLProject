#include <stdexcept>
#include "UIManager.h"
#include "Game/UI/IntroUI.h"
#include "Game/UI/MainMenuUI.h"
#include "Game/UI/InGameHUD.h"

UIManager::UIManager() {}
UIManager::~UIManager() = default;

void UIManager::Initialize(
    const std::string& fontPath,
    const std::vector<std::string>& monsterIds,
    const std::vector<std::string>& trapIds,
	TextureManager& textureManager)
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
    inGameHUD = std::make_unique<InGameHUD>(font, monsterIds, trapIds);
}

void UIManager::Update(
	float deltaTime,
    sf::Vector2f mousePosition,
    const StageManager& stageManager,
    const CurrencyManager& currencyManager,
    float gameSpeed,
    bool hasSaveData,
    bool introFastForward)
{
    switch (currentScreen)
    {
	    case UIScreen::Intro:
			introUI->Update(deltaTime, introFastForward);
            break;
        case UIScreen::MainMenu:
			mainMenu->Update(mousePosition, hasSaveData);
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
            // shopUI->Update(mousePosition);
            break;
        case UIScreen::Reward:
            // rewardUI->Update(mousePosition);
            break;
        case UIScreen::GameOver:
            // gameOverUI->Update(mousePosition);
            break;
        default:
            throw std::runtime_error("Unknown UI screen");
    }
}

std::optional<UIAction> UIManager::HandleMousePressed(sf::Vector2f mousePosition)
{
    switch (currentScreen)
    {
        case UIScreen::Intro:
			// return introUI->HandleMousePressed(mousePosition);
            break;
        case UIScreen::MainMenu:
            return mainMenu->HandleMousePressed(mousePosition);
        case UIScreen::InGame:
            return inGameHUD->HandleMousePressed(mousePosition);
        case UIScreen::Shop:
            // return shopUI->HandleMousePressed(mousePosition);
            break;
        case UIScreen::Reward:
            // return rewardUI->HandleMousePressed(mousePosition);
            break;
        case UIScreen::GameOver:
            // return gameOverUI->HandleMousePressed(mousePosition);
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
        case UIScreen::Intro:
            introUI->Render(target);
			break;
        case UIScreen::MainMenu:
            mainMenu->Render(target);
            break;
        case UIScreen::InGame:
            inGameHUD->Render(target);
            break;
        case UIScreen::Shop:
            // shopUI->Render(target);
            break;
        case UIScreen::Reward:
            // rewardUI->Render(target);
            break;
        case UIScreen::GameOver:
            // gameOverUI->Render(target);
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
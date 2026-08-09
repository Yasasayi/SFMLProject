#include <stdexcept>
#include "Game/UI/InGameHUD.h"
#include "UIManager.h"

UIManager::UIManager() {}
UIManager::~UIManager() = default;

void UIManager::Initialize(const std::string& fontPath)
{
    if (!font.openFromFile(fontPath))
    {
        throw std::runtime_error(
            "Failed to load font: " +
            fontPath
        );
    }

    inGameHUD = std::make_unique<InGameHUD>(font);
}

void UIManager::Update(
    sf::Vector2f mousePosition,
    const StageManager& stageManager,
    const CurrencyManager& currencyManager,
    float gameSpeed)
{
    if (currentScreen == UIScreen::InGame)
    {
        inGameHUD->Update(
            mousePosition,
            stageManager,
            currencyManager,
            gameSpeed
        );
    }
}

std::optional<UIAction> UIManager::HandleMousePressed(sf::Vector2f mousePosition)
{
    if (currentScreen == UIScreen::InGame)
    {
        return
            inGameHUD->HandleMousePressed(
                mousePosition
            );
    }

    return std::nullopt;
}

void UIManager::Render(
    sf::RenderTarget& target) const
{
    if (currentScreen == UIScreen::InGame)
    {
        inGameHUD->Render(target);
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
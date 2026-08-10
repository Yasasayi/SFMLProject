#include "MainMenuUI.h"
#include "Game/GameConfig.h"

MainMenuUI::MainMenuUI(const sf::Font& font, TextureManager& textureManager)
	: textureManager(textureManager), titleSprite(textureManager.GetTexture("assets/title.png")),
	  newGameButton(font, "New Game", 28),
	  continueButton(font, "Continue", 28),
	  loadGameButton(font, "Load Game", 28),
	  exitButton(font, "Exit", 28)
{
    // title
    const sf::Texture& titleTexture = titleSprite.getTexture();
    const sf::Vector2u textureSize = titleTexture.getSize();
    const float targetWidth = 600.f;
    const float scale = targetWidth / static_cast<float>(textureSize.x);

    titleSprite.setScale({scale, scale});

    const sf::FloatRect titleBounds = titleSprite.getGlobalBounds();

    titleSprite.setPosition(
        {(static_cast<float>(Config::WindowWidth) - titleBounds.size.x) * 0.5f, 0.f}
    );
    // buttons
	const sf::Vector2f buttonSize(280.f, 60.f);
    const float centerX = static_cast<float>(Config::WindowWidth) * 0.5f;
    const float startY = 300.f;
    const float gap = 75.f;

    newGameButton.SetSize(buttonSize);
    continueButton.SetSize(buttonSize);
    loadGameButton.SetSize(buttonSize);
    exitButton.SetSize(buttonSize);

    newGameButton.SetPosition(
        {
            centerX - buttonSize.x * 0.5f,
            startY
        });

    continueButton.SetPosition(
        {
            centerX - buttonSize.x * 0.5f,
            startY + gap
        });

    loadGameButton.SetPosition(
        {
            centerX - buttonSize.x * 0.5f,
            startY + gap * 2.f
        });

    exitButton.SetPosition(
        {
            centerX - buttonSize.x * 0.5f,
            startY + gap * 3.f
        });
}

void MainMenuUI::Update(sf::Vector2f mousePosition, bool hasSaveData)
{
	// placeholder for future implementation of save data check
	continueButton.SetEnabled(hasSaveData); // Disable the continue button for now
	loadGameButton.SetEnabled(hasSaveData); // Disable the load game button for now

    newGameButton.Update(mousePosition);
    continueButton.Update(mousePosition);
    loadGameButton.Update(mousePosition);
    exitButton.Update(mousePosition);
}

std::optional<UIAction> MainMenuUI::HandleMousePressed(sf::Vector2f mousePosition)
{
    if (newGameButton.Contains(mousePosition))
    {
        return UIAction::NewGame;
    }
    else if (continueButton.Contains(mousePosition))
    {
        return UIAction::ContinueGame;
    }
    else if (loadGameButton.Contains(mousePosition))
    {
        return UIAction::LoadGame;
    }
    else if (exitButton.Contains(mousePosition))
    {
        return UIAction::ExitGame;
    }

    return std::nullopt;
}

void MainMenuUI::Render(sf::RenderTarget& target) const
{
	target.draw(titleSprite);

    newGameButton.Render(target);
    continueButton.Render(target);
    loadGameButton.Render(target);
    exitButton.Render(target);
}
#include "GameOverUI.h"
#include "Game/GameConfig.h"

GameOverUI::GameOverUI(const sf::Font& font)
    :
    gameOverText(font),
    expText(font),
    goldText(font),
    lobbyButton(font, "Lobby", 28)
{
    const float centerX = static_cast<float>(Config::WindowWidth) * 0.5f;

    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(56);
    gameOverText.setPosition({
        centerX - gameOverText.getLocalBounds().size.x * 0.5f,
        250.f
        });

	expText.setCharacterSize(28);

	goldText.setCharacterSize(28);

    const sf::Vector2f buttonSize =
    {
        240.f,
        65.f
    };

    lobbyButton.SetSize(buttonSize);
    lobbyButton.SetPosition({
        centerX - buttonSize.x * 0.5f,
        460.f
        });
}

void GameOverUI::Update(sf::Vector2f mousePosition, const RewardManager& rewardManager)
{
	const float centerX = static_cast<float>(Config::WindowWidth) * 0.5f;

    expText.setString(
        "EXP : " +
        std::to_string(rewardManager.GetStageExp())
    );
    expText.setPosition({
        centerX - expText.getLocalBounds().size.x * 0.5f,
        350.f
        });

    goldText.setString(
        "GOLD : " +
        std::to_string(rewardManager.GetStageGold())
    );
    goldText.setPosition({
        centerX - goldText.getLocalBounds().size.x * 0.5f,
        400.f
        });

    lobbyButton.Update(mousePosition);
}

std::optional<UIAction>
GameOverUI::HandleMousePressed(
    sf::Vector2f mousePosition)
{
    if (lobbyButton.Contains(mousePosition))
    {
        return UIAction::ReturnToLobby;
    }

    return std::nullopt;
}

void GameOverUI::Render(
    sf::RenderTarget& target) const
{
    target.draw(gameOverText);
    target.draw(expText);
    target.draw(goldText);

    lobbyButton.Render(target);
}
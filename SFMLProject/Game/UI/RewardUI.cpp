#include "RewardUI.h"
#include "Game/GameConfig.h"

RewardUI::RewardUI(const sf::Font& font) :
    clearText(font),
    expText(font),
    goldText(font),
    confirmButton(font, "Confirm", 28)
{
    const float centerX =
        static_cast<float>(Config::WindowWidth) * 0.5f;

    clearText.setCharacterSize(48);
    expText.setCharacterSize(28);
    goldText.setCharacterSize(28);

    const sf::Vector2f buttonSize =
    {
        240.f,
        65.f
    };

    confirmButton.SetSize(buttonSize);

    confirmButton.SetPosition({
        centerX - buttonSize.x * 0.5f,
        480.f
        });
}

void RewardUI::Update(
    sf::Vector2f mousePosition,
    int stage,
    const RewardManager& rewardManager)
{

    const float centerX = static_cast<float>(Config::WindowWidth) * 0.5f;
    clearText.setString(
        "STAGE " +
        std::to_string(stage) +
        " CLEAR"
    );
    clearText.setPosition({
        centerX - clearText.getLocalBounds().size.x * 0.5f,
        220.f
        });

    expText.setString(
        "EXP : " +
        std::to_string(rewardManager.GetStageExp()) +
		"(Bonus : " + std::to_string(rewardManager.GetBonusExp()) + ")"
    );
    expText.setPosition({
        centerX - expText.getLocalBounds().size.x * 0.5f,
        300.f
		});

    goldText.setString(
        "GOLD : " +
        std::to_string(rewardManager.GetStageGold()) +
		"(Bonus : " + std::to_string(rewardManager.GetBonusGold()) + ")"
    );
    goldText.setPosition({
        centerX - goldText.getLocalBounds().size.x * 0.5f,
		340.f
        });

    confirmButton.Update(mousePosition);
}

std::optional<UIAction> RewardUI::HandleMousePressed(sf::Vector2f mousePosition)
{
    if (confirmButton.Contains(mousePosition))
    {
        return UIAction::ClaimReward;
    }

    return std::nullopt;
}

void RewardUI::Render(sf::RenderTarget& target) const
{
    target.draw(clearText);
    target.draw(expText);
    target.draw(goldText);

    confirmButton.Render(target);
}
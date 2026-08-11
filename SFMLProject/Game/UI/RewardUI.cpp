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
    clearText.setPosition({
        centerX - 180.f,
        220.f
        });

    expText.setCharacterSize(28);
    expText.setPosition({
        centerX - 100.f,
        330.f
        });

    goldText.setCharacterSize(28);
    goldText.setPosition({
        centerX - 100.f,
        375.f
        });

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
    clearText.setString(
        "STAGE " +
        std::to_string(stage) +
        " CLEAR"
    );

    expText.setString(
        "EXP : " +
        std::to_string(rewardManager.GetStageExp()) +
		"(Bonus : " + std::to_string(rewardManager.GetBonusExp()) + ")"
    );

    goldText.setString(
        "GOLD : " +
        std::to_string(rewardManager.GetStageGold()) +
		"(Bonus : " + std::to_string(rewardManager.GetBonusGold()) + ")"
    );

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
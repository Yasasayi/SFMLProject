#include "LobbyUI.h"
#include "Game/GameConfig.h"

LobbyUI::LobbyUI(const sf::Font& font, TextureManager& textureManager) :
	stageText(font),
	levelText(font),
	expText(font),
	goldText(font),
	goldIcon(textureManager.GetTexture("assets/ui/gold_icon.png")),
    saveButton(font, "Save", 24),
    shopButton(font, "Shop", 26),
    startStageButton(font, "Stage Start", 32)
{
    // text
	stageText.setCharacterSize(36);
	stageText.setFillColor(sf::Color::White);
	stageText.setOutlineColor(sf::Color::Black);
	stageText.setOutlineThickness(2.f);
	stageText.setPosition({ 40.f, 40.f });

	levelText.setCharacterSize(24);
	levelText.setPosition({ 40.f, 95.f });

	expText.setCharacterSize(24);
	expText.setPosition({ 40.f, 130.f });

	goldIcon.setPosition({ 40.f, 164.f });

	const auto goldTextureSize = goldIcon.getTexture().getSize();
	goldIcon.setScale({ 30.f / static_cast<float>(goldTextureSize.x), 30.f / static_cast<float>(goldTextureSize.y) });

	goldText.setCharacterSize(24);
	goldText.setPosition({ 78.f, 165.f });

    // buttons
    const float windowWidth = static_cast<float>(Config::WindowWidth);
    const float windowHeight = static_cast<float>(Config::WindowHeight);
    const float margin = 40.f;

    const sf::Vector2f saveSize = { 180.f, 55.f };
    const sf::Vector2f shopSize = { 220.f, 60.f };

    const sf::Vector2f startSize = { 320.f, 85.f };

    saveButton.SetSize(saveSize);
    shopButton.SetSize(shopSize);
    startStageButton.SetSize(startSize);

    saveButton.SetPosition(
        {
            margin,
            windowHeight - saveSize.y - margin
        });

    startStageButton.SetPosition(
        {
            windowWidth - startSize.x - margin,
            windowHeight - startSize.y - margin
        });

    shopButton.SetPosition(
        {
            windowWidth - shopSize.x - margin,
            windowHeight - startSize.y - shopSize.y - margin - 20.f
        });
}

void LobbyUI::Update(sf::Vector2f mousePosition, const StageManager& stageManager, const RewardManager& rewardManager)
{
	stageText.setString("Next Stage : " + std::to_string(stageManager.GetCurrentStage()));
	levelText.setString("Level : " + std::to_string(rewardManager.GetLevel()));
	expText.setString("EXP : " + std::to_string(rewardManager.GetExp()) + " / " + std::to_string(rewardManager.GetExpToNextLevel()));
	goldText.setString(std::to_string(rewardManager.GetGold()));

    saveButton.Update(mousePosition);
    shopButton.Update(mousePosition);
    startStageButton.Update(mousePosition);
}

std::optional<UIAction> LobbyUI::HandleMousePressed(sf::Vector2f mousePosition)
{
    if (saveButton.Contains(mousePosition))
    {
        return UIAction::SaveGame;
    }

    if (shopButton.Contains(mousePosition))
    {
        return UIAction::OpenShop;
    }

    if (startStageButton.Contains(mousePosition))
    {
        return UIAction::StartStage;
    }

    return std::nullopt;
}

void LobbyUI::Render(sf::RenderTarget& target) const
{
	target.draw(stageText);
	target.draw(levelText);
	target.draw(expText);

	target.draw(goldIcon);
	target.draw(goldText);

    saveButton.Render(target);
    shopButton.Render(target);
    startStageButton.Render(target);
}
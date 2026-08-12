#include "SaveLoadUI.h"
#include "Game/GameConfig.h"

SaveLoadUI::SaveLoadUI(const sf::Font& font, const SaveManager& saveManager)
	: font(font),
	saveManager(saveManager),
	titleText(font, "Load Game", 36),
	backButton(font, "Back", 24)
{
	const float windowWidth = static_cast<float>(Config::WindowWidth);
	const float centerX = windowWidth * 0.5f;

	titleText.setFillColor(sf::Color::White);
	titleText.setOutlineColor(sf::Color::Black);
	titleText.setOutlineThickness(2.f);
	titleText.setPosition({ centerX - 100.f, 70.f });

	constexpr int SlotCount = 3;

	const sf::Vector2f slotSize = { 520.f, 110.f };
	const sf::Vector2f deleteSize = { 90.f, 45.f };

	const float startY = 160.f;
	const float gap = 135.f;

    for (int i = 0; i < SlotCount; ++i)
    {
        slotButtons.emplace_back(font, "", 21);
        deleteButtons.emplace_back(font, "Delete", 16);

        slotButtons.back().SetSize(slotSize);
        slotButtons.back().SetPosition({
            centerX - slotSize.x * 0.5f,
            startY + gap * i
            });

        deleteButtons.back().SetSize(deleteSize);
        deleteButtons.back().SetPosition({
            centerX + slotSize.x * 0.5f + 15.f,
            startY + gap * i + 32.f
            });
    }

    backButton.SetSize({ 160.f,50.f });

    backButton.SetPosition({
        40.f,
        static_cast<float>(Config::WindowHeight) - 90.f
        });

    RefreshSlots();
}

std::string SaveLoadUI::BuildSlotLabel(
    int slot) const
{
    SaveData data;

    if (!saveManager.Load(slot, data))
    {
        return
            "Slot " +
            std::to_string(
                slot + 1
            ) +
            "\nEMPTY";
    }

    return
        "Slot " +
        std::to_string(
            slot + 1
        ) +
        "\nLevel " +
        std::to_string(
            data.level
        ) +
        "    Stage " +
        std::to_string(
            data.currentStage
        ) +
        "    Gold " +
        std::to_string(
            data.gold
        );
}

void SaveLoadUI::RefreshSlots()
{
    for (int slot = 0; slot < 3; ++slot)
    {
        slotButtons[slot].SetText(BuildSlotLabel(slot));

        const bool exists = saveManager.Exists(slot);

        if (mode == SaveSlotMode::Load)
        {
            slotButtons[slot].SetEnabled(exists);
        }
        else
        {
            slotButtons[slot].SetEnabled(true);
        }

        deleteButtons[slot].SetEnabled(exists);
    }
}

void SaveLoadUI::Open(SaveSlotMode newMode)
{
    mode = newMode;

    selectedSlot.reset();
    deleteSlot.reset();

    if (mode == SaveSlotMode::Load)
    {
        titleText.setString("Load Game");
    }
    else
    {
        titleText.setString("Save Game");
    }

    RefreshSlots();
}

void SaveLoadUI::Update(sf::Vector2f mousePosition)
{
    for (Button& button : slotButtons)
    {
        button.Update(mousePosition);
    }

    for (Button& button : deleteButtons)
    {
        button.Update(mousePosition);
    }

    backButton.Update(mousePosition);
}

std::optional<UIAction> SaveLoadUI::HandleMousePressed(sf::Vector2f mousePosition)
{
    for (int slot = 0; slot < 3; ++slot)
    {
        if (slotButtons[slot].Contains(mousePosition))
        {
            selectedSlot = slot;

            return UIAction::SelectSaveSlot;
        }

        if (deleteButtons[slot].Contains(mousePosition))
        {
            deleteSlot = slot;

            return UIAction::DeleteSaveSlot;
        }
    }

    if (backButton.Contains(mousePosition))
    {
        return UIAction::CancelSaveSlot;
    }

    return std::nullopt;
}

void SaveLoadUI::Render(sf::RenderTarget& target) const
{
    target.draw(titleText);

    for (const Button& button : slotButtons)
    {
        button.Render(target);
    }

    for (const Button& button : deleteButtons)
    {
        button.Render(target);
    }

    backButton.Render(target);
}

std::optional<int> SaveLoadUI::ConsumeSelectedSlot()
{
    const auto result = selectedSlot;

    selectedSlot.reset();

    return result;
}

std::optional<int> SaveLoadUI::ConsumeDeleteSlot()
{
    const auto result = deleteSlot;

    deleteSlot.reset();

    return result;
}

SaveSlotMode SaveLoadUI::GetMode() const
{
    return mode;
}
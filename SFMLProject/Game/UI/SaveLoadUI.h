#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <optional>
#include "Game/UI/Button.h"
#include "Game/UI/UITypes.h"
#include "Game/Save/SaveManager.h"

class SaveLoadUI
{
private:
    const sf::Font& font;
    const SaveManager& saveManager;

    SaveSlotMode mode = SaveSlotMode::Load;

    sf::Text titleText;

    std::vector<Button> slotButtons;
    std::vector<Button> deleteButtons;

    Button backButton;

    std::optional<int> selectedSlot;
    std::optional<int> deleteSlot;

    std::string BuildSlotLabel(int slot) const;
public:
    SaveLoadUI(const sf::Font& font, const SaveManager& saveManager);

    void Open(SaveSlotMode newMode);

    void Update(sf::Vector2f mousePosition);

    std::optional<UIAction> HandleMousePressed(sf::Vector2f mousePosition);

    void Render(sf::RenderTarget& target) const;

    std::optional<int> ConsumeSelectedSlot();
    std::optional<int> ConsumeDeleteSlot();

    SaveSlotMode GetMode() const;

    void RefreshSlots();
};
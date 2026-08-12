#include "Button.h"

Button::Button(const sf::Font& font, const std::string& label, unsigned int characterSize)
    : text(font, label, characterSize)
{
    background.setSize({ 130.f, 42.f });

    background.setFillColor(sf::Color(45, 40, 38, 230));

    background.setOutlineThickness(2.f);
    background.setOutlineColor(sf::Color(110, 95, 80));

    text.setFillColor(sf::Color::White);
}

void Button::SetPosition(sf::Vector2f position)
{
    background.setPosition(position);

    const sf::FloatRect bounds = text.getLocalBounds();

    const sf::Vector2f size = background.getSize();

    text.setPosition(
        {
            position.x + (size.x - bounds.size.x) * 0.5f - bounds.position.x,
            position.y + (size.y - bounds.size.y) * 0.5f - bounds.position.y
        }
    );
}

void Button::SetSize(sf::Vector2f size)
{
    background.setSize(size);

    SetPosition(background.getPosition());
}

void Button::SetSelected(bool value)
{
    selected = value;
}

void Button::SetEnabled(bool value)
{
    enabled = value;
}

void Button::SetText(const std::string& label)
{
    text.setString(label);
    SetPosition(background.getPosition());
}

sf::Vector2f Button::GetPosition() const
{
    return background.getPosition();
}

sf::Vector2f Button::GetSize() const
{
    return background.getSize();
}

void Button::Update(sf::Vector2f mousePosition)
{
    hovered = Contains(mousePosition);

    if (!enabled)
    {
        hovered = false;

        background.setFillColor(
            sf::Color(35, 35, 35, 180)
        );

        background.setOutlineColor(
            sf::Color(70, 70, 70)
        );

        text.setFillColor(
            sf::Color(120, 120, 120)
        );

        return;
    }

    text.setFillColor(sf::Color::White);
    background.setFillColor(sf::Color(45, 40, 38, 230));

    if (selected)
    {
        background.setOutlineColor(
            sf::Color(220, 180, 80)
        );

        background.setOutlineThickness(3.f);

        return;
    }

    background.setOutlineThickness(2.f);

    if (hovered)
    {
        background.setOutlineColor(
            sf::Color(190, 150, 90)
        );
    }
    else
    {
        background.setOutlineColor(
            sf::Color(110, 95, 80)
        );
    }
}

bool Button::Contains(sf::Vector2f point) const
{
    if (!enabled)
    {
        return false;
	}

    return background
        .getGlobalBounds()
        .contains(point);
}

void Button::Render(sf::RenderTarget& target) const
{
    target.draw(background);
    target.draw(text);
}
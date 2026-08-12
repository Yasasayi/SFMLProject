#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Button
{
private:
    sf::RectangleShape background;
    sf::Text text;

    bool hovered = false;
    bool selected = false;
	bool enabled = true;
public:
    Button(
        const sf::Font& font,
        const std::string& label,
        unsigned int characterSize = 18
    );

    void SetPosition(sf::Vector2f position);
    void SetSize(sf::Vector2f size);

    void SetSelected(bool value);
	void SetEnabled(bool value);

	void SetText(const std::string& label);

	sf::Vector2f GetPosition() const;
	sf::Vector2f GetSize() const;

    void Update(sf::Vector2f mousePosition);

    bool Contains(sf::Vector2f point) const;

    void Render(sf::RenderTarget& target) const;
};
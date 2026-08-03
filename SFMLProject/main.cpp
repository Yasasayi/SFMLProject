#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>
#include <array>

enum class RoomType
{
    Empty,
    Trap,
    Battle,
    Boss
};

struct Room
{
    RoomType type = RoomType::Empty;
    int level = 1;
};

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ 1280, 720 }),
        "Dungeon Grid"
    );

    window.setFramerateLimit(60);

    constexpr int Rows = 3;
    constexpr int Columns = 5;

    constexpr float TileSize = 120.f;
    constexpr float StartX = 100.f;
    constexpr float StartY = 150.f;

    std::array<std::array<bool, Columns>, Rows> selected{};

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* resized =
                event->getIf<sf::Event::Resized>())
            {
                const sf::FloatRect visibleArea(
                    { 0.f, 0.f },
                    sf::Vector2f(resized->size)
                );

                window.setView(sf::View(visibleArea));
            }

            if (const auto* mousePressed =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mousePressed->button == sf::Mouse::Button::Left)
                {
                    const sf::Vector2f mousePosition =
                        window.mapPixelToCoords(mousePressed->position);

                    const int gridX = static_cast<int>(
                        (mousePosition.x - StartX) / TileSize
                        );

                    const int gridY = static_cast<int>(
                        (mousePosition.y - StartY) / TileSize
                        );

                    if (mousePosition.x >= StartX &&
                        mousePosition.y >= StartY &&
                        gridX >= 0 && gridX < Columns &&
                        gridY >= 0 && gridY < Rows)
                    {
                        selected[gridY][gridX] =
                            !selected[gridY][gridX];
                    }
                }
            }
        }

        const sf::Vector2f mousePosition =
            window.mapPixelToCoords(
                sf::Mouse::getPosition(window)
            );

        int hoverX = -1;
        int hoverY = -1;

        if (mousePosition.x >= StartX &&
            mousePosition.y >= StartY)
        {
            hoverX = static_cast<int>(
                (mousePosition.x - StartX) / TileSize
                );

            hoverY = static_cast<int>(
                (mousePosition.y - StartY) / TileSize
                );

            if (hoverX >= Columns || hoverY >= Rows)
            {
                hoverX = -1;
                hoverY = -1;
            }
        }

        window.clear(sf::Color(30, 30, 30));

        for (int y = 0; y < Rows; ++y)
        {
            for (int x = 0; x < Columns; ++x)
            {
                sf::RectangleShape tile({
                    TileSize - 4.f,
                    TileSize - 4.f
                    });

                tile.setPosition({
                    StartX + x * TileSize,
                    StartY + y * TileSize
                    });

                if (x == hoverX && y == hoverY)
                {
                    tile.setFillColor(sf::Color::Yellow);
                }
                else if (selected[y][x])
                {
                    tile.setFillColor(sf::Color::Red);
                }
                else
                {
                    tile.setFillColor(sf::Color(100, 100, 100));
                }

                window.draw(tile);
            }
        }

        window.display();
    }
}
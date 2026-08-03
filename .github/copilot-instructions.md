This project uses SFML 3.1 and C++17.

Always generate SFML 3-compatible code.

Use the SFML 3 event API:
- window.pollEvent() returns std::optional<sf::Event>
- Use event->is<T>() and event->getIf<T>()
- Do not use event.type
- Do not pass sf::Event to pollEvent()

Use vector-based SFML 3 constructors where applicable:
- sf::VideoMode({width, height})
- sf::RectangleShape({width, height})

Do not generate SFML 2.x code.
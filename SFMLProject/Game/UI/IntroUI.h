#include <SFML/Graphics.hpp>

class IntroUI
{
private:
    sf::Text introText;

    float scrollSpeed = 45.f;
	float fastMultiplier = 4.f;

    bool finished = false;

public:
    explicit IntroUI(const sf::Font& font);

    void Reset();
    void Update(float deltaTime, bool fastForward);
    void Render(sf::RenderTarget& target) const;

    bool IsFinished() const;
};
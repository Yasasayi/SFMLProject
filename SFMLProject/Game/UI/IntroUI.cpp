#include "IntroUI.h"
#include "Game/GameConfig.h"

IntroUI::IntroUI(const sf::Font& font)
    : introText(font)
{
    const std::string intro =
        "인트로 테스트중...\n\n"
        "동해물과 백두산이 마르고 닳도록\n\n"
        "하느님이 보우하사 우리나라 만세\n"
        "무궁화 삼천리 화려강산\n\n"
        "대한사람 대한으로 우리나라 만세\n"
        "Intro Test 1 2 3...\n\n"
        "SFML Project\n\n"
        "디벨로켓 언리얼 11기\n\n"
        "Unreal Engine";
	introText.setString(sf::String::fromUtf8(intro.begin(), intro.end()));

    introText.setCharacterSize(28);
    introText.setFillColor(sf::Color(220, 220, 220));
    introText.setLineSpacing(1.5f);

    Reset();
}

void IntroUI::Reset()
{
    finished = false;

    const sf::FloatRect bounds = introText.getLocalBounds();

    introText.setPosition(
        {(
            static_cast<float>(Config::WindowWidth) - bounds.size.x) * 0.5f,
            static_cast<float>(Config::WindowHeight) + 80.f
        });
}

void IntroUI::Update(float deltaTime, bool fastForward)
{
	float currentSpeed = scrollSpeed;

    if (fastForward)
    {
        currentSpeed *= fastMultiplier;
	}

    introText.move({0.f, -currentSpeed * deltaTime});

    const sf::FloatRect bounds = introText.getGlobalBounds();

    if (bounds.position.y + bounds.size.y < -50.f)
    {
        finished = true;
    }
}

void IntroUI::Render(sf::RenderTarget& target) const
{
    target.draw(introText);
}

bool IntroUI::IsFinished() const
{
    return finished;
}
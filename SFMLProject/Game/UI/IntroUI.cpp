#include "IntroUI.h"
#include "Game/GameConfig.h"

IntroUI::IntroUI(const sf::Font& font)
    : introText(font)
{
    const std::string intro =
        "ESC to Skip, Spacebar to Fast Forward\n\n"
        "당신은 던전의 마왕입니다\n\n"
        "던전을 정복하려 하는 영웅들을 막고\n"
        "던전을 지켜주세요\n\n"
        "튜토리얼\n\n"
        "1스테이지 = 5일\n"
        "각 밤마다 몬스터와 함정을 설치할 수 있고\n"
        "엔터키를 누르면 낮으로 진입하여\n"
		"영웅들이 던전을 탐험합니다\n\n"
        "조작법\n\n"
        "WASD: 카메라 이동, 마우스 휠: 줌인/아웃";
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
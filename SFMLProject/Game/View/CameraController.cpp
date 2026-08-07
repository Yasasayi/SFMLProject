#include <cmath>
#include <SFML/Window/Keyboard.hpp>
#include "CameraController.h"

void CameraController::Initialize(const sf::View& defaultView)
{
	view = defaultView;
	zoomLevel = 1.f;
}

void CameraController::SetCenter(const sf::Vector2f& center)
{
	view.setCenter(center);
}

void CameraController::Update(float deltaTime)
{
	sf::Vector2f movement(0.f, 0.f);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
	{
		movement.y -= 1.f;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
	{
		movement.x -= 1.f;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
	{
		movement.y += 1.f;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
	{
		movement.x += 1.f;
	}

	const float length = std::sqrt(movement.x * movement.x + movement.y * movement.y);

	if (length <= 0.001f)
	{
		return;
	}

	movement /= length; // Normalize the movement vector

	view.move(movement * moveSpeed * zoomLevel * deltaTime);
}

void CameraController::HandleZoom(float wheelDelta)
{
	if (wheelDelta > 0.f)
	{
		if (zoomLevel <= minZoom)
		{
			return;	
		}

		const float newZoom = std::max(minZoom, zoomLevel / zoomFactor);
		view.zoom(newZoom / zoomLevel);

		zoomLevel = newZoom;
	}
	else if (wheelDelta < 0.f)
	{
		if (wheelDelta > 0.f)
		{
			return;
		}

		const float newZoom = std::min(maxZoom, zoomLevel * zoomFactor);
		view.zoom(newZoom / zoomLevel);

		zoomLevel = newZoom;
	}
}

const sf::View& CameraController::GetView() const
{
	return view;
}
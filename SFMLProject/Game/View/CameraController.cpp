#include <cmath>
#include <algorithm>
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
	sf::Vector2f movement = { 0.f, 0.f };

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
	ClampToBounds();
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

	ClampToBounds();
}

const sf::View& CameraController::GetView() const
{
	return view;
}

void CameraController::SetBounds(const sf::FloatRect& newBounds)
{
	bounds = newBounds;
	ClampToBounds();
}

void CameraController::ClampToBounds()
{
	sf::Vector2f center = view.getCenter();
	const sf::Vector2f viewSize = view.getSize();

	const float halfWidth = viewSize.x * 0.5f;

	const float halfHeight = viewSize.y * 0.5f;

	const float minX = bounds.position.x + halfWidth;

	const float maxX = bounds.position.x + bounds.size.x - halfWidth;

	const float minY = bounds.position.y + halfHeight;
	const float maxY = bounds.position.y + bounds.size.y - halfHeight;

	center.x = std::clamp(center.x, minX, maxX);
	center.y = std::clamp(center.y, minY, maxY);

	view.setCenter(center);
}
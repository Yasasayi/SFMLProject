#pragma once

#include <SFML/Graphics/View.hpp>

class CameraController
{
private:
	sf::View view;

	float moveSpeed = 300.f;
	float zoomLevel = 1.f; // Current zoom level

	static constexpr float minZoom = 0.5f; // Minimum zoom level
	static constexpr float maxZoom = 3.0f; // Maximum zoom level
	static constexpr float zoomFactor = 1.1f; // Zoom factor for each zoom action

	sf::FloatRect bounds;
	void ClampToBounds();
public:
	void Initialize(const sf::View& defaultView);
	void SetCenter(const sf::Vector2f& center);
	void Update(float deltaTime);
	void HandleZoom(float wheelDelta);

	const sf::View& GetView() const;
	void SetBounds(const sf::FloatRect& newBounds);
};


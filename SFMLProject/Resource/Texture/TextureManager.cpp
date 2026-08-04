#include <stdexcept>
#include "TextureManager.h"

const sf::Texture& TextureManager::GetTexture(const std::string& texturePath)
{
	const auto it = textureMap.find(texturePath);

	if (it != textureMap.end())
	{
		return *(it->second);
	}

	auto texture = std::make_unique<sf::Texture>();
	if (!texture->loadFromFile(texturePath))
	{
		throw std::runtime_error("Failed to load texture: " + texturePath);
	}

	const sf::Texture& textureRef = *texture;

	textureMap.emplace(texturePath, std::move(texture));

	return textureRef;
}
#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <unordered_map>

class TextureManager
{
private:
	std::unordered_map<std::string, std::shared_ptr<sf::Texture>> textureMap;
public:
	const sf::Texture& GetTexture(const std::string& texturePath);
};
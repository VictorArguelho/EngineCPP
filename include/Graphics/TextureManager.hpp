#pragma once

#include <string>
#include <unordered_map>

#include  <SFML/Graphics.hpp>

class TextureManager {
    public:
        static bool load(const std::string& id, const std::string& filePath);
        static const sf::Texture* get(const std::string& id);

    private:
        inline static std::unordered_map<std::string, sf::Texture> m_textures;
};
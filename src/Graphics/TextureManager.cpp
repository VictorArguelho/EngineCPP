#include "Graphics/TextureManager.hpp"

std::unordered_map<std::string, sf::Texture> TextureManager::m_textures;

bool TextureManager::load(
    const std::string &id,
    const std::string &filePath
) {
    sf::Texture texture;
    if (texture.loadFromFile(filePath)) {
        m_textures.insert(std::make_pair(id, texture));
    }

    return false;
}

const sf::Texture* TextureManager::get(const std::string &id) {
    auto it = m_textures.find(id);

    if (it == m_textures.end()) {
        return nullptr;
    }

    return &it->second;
}
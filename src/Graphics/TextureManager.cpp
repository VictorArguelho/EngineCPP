#include "Graphics/TextureManager.hpp"

bool TextureManager::load(
    const std::string &id,
    const std::string &filePath
) {
    sf::Texture texture;
    if (texture.loadFromFile(filePath)) {
        m_textures.insert(std::make_pair(id, texture));
        return true;
    }

    return false;
}

const sf::Texture* TextureManager::get(const std::string &id) {
    const auto it = m_textures.find(id);

    if (it == m_textures.end()) {
        return nullptr;
    }

    return &it->second;
}
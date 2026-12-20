#include "Graphics/SpritesManager.hpp"
#include  "Graphics/Sprite.hpp"

Sprite *SpritesManager::createSprite(const std::string &textureId) {
    auto sprite = std::make_unique<Sprite>(textureId);
    Sprite* ptr = sprite.get();

    m_sprites.push_back(std::move(sprite));
    return ptr;
}

void SpritesManager::destroySprite(Sprite *sprite) {
    std::erase_if(m_sprites, [sprite](const auto& item) {
        return item.get() == sprite;
    });
}

void SpritesManager::drawSprites(sf::RenderWindow &window) {
    for (const auto& element : m_sprites) {
        window.draw(element->getSprite());
    }
}
#include "Graphics/SpritesManager.hpp"

#include "Graphics/Camera.hpp"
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

void SpritesManager::flagSort() {
    m_needSort = true;
}

void SpritesManager::drawSprites(sf::RenderWindow& window) {
    if (m_needSort) {
        std::ranges::sort(m_sprites, [](const auto& a, const auto& b) {
            return a->getLayer() < b->getLayer();
        });

        m_needSort = false;
    }

    const sf::View& view = Camera::getView();

    window.setView(view);

    const sf::Vector2f viewSize = view.getSize();
    const sf::Vector2f viewCenter = view.getCenter();

    const sf::FloatRect cameraBounds(
        viewCenter - viewSize / 2.f,
        viewSize
    );

    for (const auto& element : m_sprites) {
        if (!cameraBounds.findIntersection(element->getBounds())) {
            continue;
        }

        window.draw(element->getSprite());
    }
}
#include "Graphics/SpritesManager.hpp"

#include <iostream>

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

    static sf::Clock boundsClock;
    static sf::Clock renderClock;

    static double boundsTime = 0.0;
    static double renderTime = 0.0;

    static std::uint64_t frameCounter = 0;

    std::uint64_t visibleSprites = 0;
    std::uint64_t culledSprites = 0;

    boundsClock.restart();

    for (const auto& element : m_sprites) {
        if (!cameraBounds.findIntersection(element->getBounds())) {
            ++culledSprites;
            continue;
        }

        ++visibleSprites;

        boundsTime += boundsClock.getElapsedTime().asMicroseconds();

        renderClock.restart();

        window.draw(element->getSprite());

        renderTime += renderClock.getElapsedTime().asMicroseconds();

        boundsClock.restart();
    }

    // Tempo da última verificação de bounds.
    boundsTime += boundsClock.getElapsedTime().asMicroseconds();

    ++frameCounter;

    if (frameCounter >= 120) {
        std::cout
            << "\n========== RENDER DETAILS ==========\n"
            << std::fixed << std::setprecision(3)
            << "Total sprites:   " << m_sprites.size() << '\n'
            << "Visible sprites: " << visibleSprites << '\n'
            << "Culled sprites:  " << culledSprites << '\n'
            << "Bounds:          " << boundsTime / 120.0 / 1000.0 << " ms\n"
            << "Draw calls:      " << renderTime / 120.0 / 1000.0 << " ms\n"
            << "====================================\n";

        frameCounter = 0;
        boundsTime = 0.0;
        renderTime = 0.0;
    }
}
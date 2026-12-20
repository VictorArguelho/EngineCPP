#pragma once

#include <SFML/Graphics.hpp>
#include "Graphics/Sprite.hpp"

class SpritesManager {
    public:
        static Sprite* createSprite(const std::string& textureId);
        static void destroySprite(Sprite* sprite);

        static void drawSprites(sf::RenderWindow& window);

    private:
        inline static bool m_needRedraw = false;
        inline static std::vector<std::unique_ptr<Sprite>> m_sprites;
};
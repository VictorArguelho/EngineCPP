#pragma once

#include <string>

#include  <SFML/Graphics.hpp>

class Sprite {
    public:
        explicit Sprite(const std::string& textureId);

        sf::Vector2f getPosition() const;
        void setPosition(sf::Vector2f position);

        sf::Vector2f getScale() const;
        void setScale(sf::Vector2f scale);

        sf::Angle getRotation() const;
        void setRotation(sf::Angle rotation);

        const sf::Sprite& getSprite() const;
        sf::FloatRect getBounds() const;

    private:
        sf::Sprite m_sprite;
};
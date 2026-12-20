#pragma once

#include <string>

#include  <SFML/Graphics.hpp>

class Sprite {
    public:
        explicit Sprite(const std::string& textureId);

        int getLayer() const;
        void setLayer(int layer);

        sf::Vector2f getPosition() const;
        void setPosition(sf::Vector2f position);

        sf::Vector2f getScale() const;
        void setScale(sf::Vector2f scale);

        sf::Angle getRotation() const;
        void setRotation(sf::Angle rotation);

        sf::Color getColor() const;
        void setColor(sf::Color color);

        void setTexture(const std::string& textureId);
        const sf::Sprite& getSprite() const;
        sf::FloatRect getBounds() const;

    private:
        sf::Sprite m_sprite;
        int m_layer = 0;
};
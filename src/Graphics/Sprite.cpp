#include "Graphics/Sprite.hpp"

#include "Graphics/TextureManager.hpp"

Sprite::Sprite(const std::string &textureId)
    : m_sprite(
        *TextureManager::get(textureId)
    ) {
}

sf::Vector2f Sprite::getPosition() const {
    return m_sprite.getPosition();
}

void Sprite::setPosition(const sf::Vector2f position) {
    m_sprite.setPosition(position);
}

sf::Vector2f Sprite::getScale() const {
    return m_sprite.getScale();
}

void Sprite::setScale(const sf::Vector2f scale) {
    m_sprite.setScale(scale);
}

sf::Angle Sprite::getRotation() const {
    return  m_sprite.getRotation();
}

void Sprite::setRotation(const sf::Angle rotation) {
    m_sprite.setRotation(rotation);
}

sf::FloatRect Sprite::getBounds() const {
    return m_sprite.getGlobalBounds();
}
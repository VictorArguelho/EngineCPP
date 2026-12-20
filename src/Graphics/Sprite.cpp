#include "Graphics/Sprite.hpp"

#include "Graphics/SpritesManager.hpp"
#include "Graphics/TextureManager.hpp"

Sprite::Sprite(const std::string& textureId)
    : m_sprite(
        *TextureManager::get(textureId)
    ) {
    updateBounds();
}

int Sprite::getLayer() const {
    return m_layer;
}

void Sprite::setLayer(const int layer) {
    if (m_layer == layer) {
        return;
    }

    m_layer = layer;

    SpritesManager::flagSort();
}

sf::Vector2f Sprite::getPosition() const {
    return m_sprite.getPosition();
}

void Sprite::setPosition(const sf::Vector2f position) {
    m_sprite.setPosition(position);
    updateBounds();
}

sf::Vector2f Sprite::getScale() const {
    return m_sprite.getScale();
}

void Sprite::setScale(const sf::Vector2f scale) {
    m_sprite.setScale(scale);
    updateBounds();
}

sf::Angle Sprite::getRotation() const {
    return m_sprite.getRotation();
}

void Sprite::setRotation(const sf::Angle rotation) {
    m_sprite.setRotation(rotation);
    updateBounds();
}

sf::Color Sprite::getColor() const {
    return m_sprite.getColor();
}

void Sprite::setColor(const sf::Color color) {
    m_sprite.setColor(color);
}

void Sprite::setTexture(const std::string& textureId) {
    const sf::Texture* texture = TextureManager::get(textureId);

    if (texture == nullptr) {
        return;
    }

    m_sprite.setTexture(*texture, true);
    updateBounds();
}

const sf::Sprite& Sprite::getSprite() const {
    return m_sprite;
}

sf::FloatRect Sprite::getBounds() const {
    return m_bounds;
}

void Sprite::updateBounds() {
    m_bounds = m_sprite.getGlobalBounds();
}
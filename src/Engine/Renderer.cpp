#include "Engine/Renderer.hpp"

#include "Engine/Object.hpp"
#include "Graphics/SpritesManager.hpp"

Renderer::Renderer(Object* object)
    : Component(object) {}

void Renderer::onUpdate() {
    if (m_sprite == nullptr)
        return;

    Object* object = getObject();

    if (!object->isPositionDirty())
        return;

    m_sprite->setPosition(object->getPosition());
}

int Renderer::getLayer() const {
    return m_sprite != nullptr ? m_sprite->getLayer() : 0;
}

void Renderer::setLayer(const int layer) {
    if (m_sprite != nullptr)
        m_sprite->setLayer(layer);
}

sf::Vector2f Renderer::getScale() const {
    return m_sprite != nullptr
        ? m_sprite->getScale()
        : sf::Vector2f(1.f, 1.f);
}

void Renderer::setScale(const sf::Vector2f scale) {
    if (m_sprite != nullptr)
        m_sprite->setScale(scale);
}

sf::Angle Renderer::getRotation() const {
    return m_sprite != nullptr
        ? m_sprite->getRotation()
        : sf::Angle::Zero;
}

void Renderer::setRotation(const sf::Angle rotation) {
    if (m_sprite != nullptr)
        m_sprite->setRotation(rotation);
}

sf::Color Renderer::getColor() const {
    return m_sprite != nullptr
        ? m_sprite->getColor()
        : sf::Color::White;
}

void Renderer::setColor(const sf::Color color) {
    if (m_sprite != nullptr)
        m_sprite->setColor(color);
}

const std::string& Renderer::getTextureId() const {
    return m_textureId;
}

void Renderer::setTexture(const std::string& textureId) {
    if (m_textureId == textureId)
        return;

    if (m_sprite == nullptr) {
        m_sprite = SpritesManager::createSprite(textureId);
    } else {
        m_sprite->setTexture(textureId);
    }

    if (m_sprite != nullptr)
        m_textureId = textureId;
}

sf::FloatRect Renderer::getBounds() const {
    return m_sprite != nullptr
        ? m_sprite->getBounds()
        : sf::FloatRect();
}
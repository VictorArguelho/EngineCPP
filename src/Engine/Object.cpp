#include "Engine/Object.hpp"

void Object::start() {
    if (!m_isActive || m_started)
        return;

    m_started = true;

    if (m_component)
        m_component->start();

    for (const auto& component : m_components)
        component->start();
}

void Object::update() {
    if (!m_isActive)
        return;

    if (!m_started)
        start();

    if (m_component)
        m_component->update();

    for (const auto& component : m_components)
        component->update();

    m_positionDirty = false;
}

bool Object::isActive() const {
    return m_isActive;
}

void Object::setActive(const bool active) {
    m_isActive = active;
}

sf::Vector2f Object::getPosition() const {
    return m_position;
}

void Object::setPosition(const sf::Vector2f position) {
    if (m_position == position)
        return;

    m_position = position;
    m_positionDirty = true;
}

bool Object::isPositionDirty() const {
    return m_positionDirty;
}

void Object::clearPositionDirty() {
    m_positionDirty = false;
}
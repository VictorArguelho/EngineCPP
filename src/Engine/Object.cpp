#include "Engine/Object.hpp"

void Object::start() {
    if (!m_isActive || m_started) {
        return;
    }

    m_started = true;

    for (const auto& component : m_components) {
        component->start();
    }
}

void Object::update() {
    if (!m_isActive) {
        return;
    }

    if (!m_started) {
        start();
    }

    for (const auto& component : m_components) {
        component->update();
    }
}

bool Object::isActive() const {
    return m_isActive;
}

void Object::setActive(bool active) {
    m_isActive = active;
}

sf::Vector2f Object::getPosition() const {
    return m_position;
}

void Object::setPosition(sf::Vector2f position) {
    m_position = position;
}
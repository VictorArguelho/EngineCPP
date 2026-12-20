#include "Engine/Component.hpp"

Component::Component(Object* object)
    : m_object(object) {}

void Component::start() {
    if (!m_isActive || m_started) {
        return;
    }

    m_started = true;
    onStart();
}

void Component::update() {
    if (!m_isActive) {
        return;
    }

    if (!m_started) {
        start();
    }

    onUpdate();
}

bool Component::isActive() const {
    return m_isActive;
}

void Component::setActive(bool active) {
    m_isActive = active;
}

Object* Component::getObject() const {
    return m_object;
}
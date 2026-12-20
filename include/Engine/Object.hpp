#pragma once

#include <concepts>
#include <memory>
#include <vector>
#include <algorithm>
#include <typeinfo>
#include <utility>

#include <SFML/System/Vector2.hpp>

#include "Component.hpp"

class Object {
public:
    void start();
    void update();

    [[nodiscard]] bool isActive() const;
    void setActive(bool active);

    [[nodiscard]] sf::Vector2f getPosition() const;
    void setPosition(sf::Vector2f position);

    [[nodiscard]] bool isPositionDirty() const;
    void clearPositionDirty();

    template<typename T>
        requires std::derived_from<T, Component>
    T* addComponent();

    template<typename T>
        requires std::derived_from<T, Component>
    T* tryGetComponent();

    template<typename T>
        requires std::derived_from<T, Component>
    void removeComponent();

private:
    std::unique_ptr<Component> m_component;
    std::vector<std::unique_ptr<Component>> m_components;

    bool m_started = false;
    bool m_isActive = true;
    bool m_positionDirty = true;

    sf::Vector2f m_position;
};

template<typename T> requires std::derived_from<T, Component>
T* Object::addComponent() {
    if (m_component) {
        const Component& base = *m_component;

        if (typeid(base) == typeid(T))
            return static_cast<T*>(m_component.get());
    }

    for (const auto& component : m_components) {
        const Component& base = *component;

        if (typeid(base) == typeid(T))
            return static_cast<T*>(component.get());
    }

    auto component = std::make_unique<T>(this);
    T* ptr = component.get();

    if (!m_component)
        m_component = std::move(component);
    else
        m_components.push_back(std::move(component));

    return ptr;
}

template<typename T> requires std::derived_from<T, Component>
T* Object::tryGetComponent() {
    if (m_component) {
        const Component& base = *m_component;

        if (typeid(base) == typeid(T))
            return static_cast<T*>(m_component.get());
    }

    for (const auto& component : m_components) {
        const Component& base = *component;

        if (typeid(base) == typeid(T))
            return static_cast<T*>(component.get());
    }

    return nullptr;
}

template<typename T> requires std::derived_from<T, Component>
void Object::removeComponent() {
    if (m_component) {
        const Component& base = *m_component;

        if (typeid(base) == typeid(T)) {
            if (m_components.empty()) {
                m_component.reset();
            } else {
                m_component = std::move(m_components.front());
                m_components.erase(m_components.begin());
            }

            return;
        }
    }

    std::erase_if(m_components, [](const auto& component) {
        const Component& base = *component;
        return typeid(base) == typeid(T);
    });
}
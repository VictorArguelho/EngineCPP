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
    std::vector<std::unique_ptr<Component>> m_components;

    bool m_started = false;
    bool m_isActive = true;

    sf::Vector2f m_position;

    bool m_positionDirty = true;
};

template<typename T>
    requires std::derived_from<T, Component>
T* Object::addComponent() {
    if (T* component = tryGetComponent<T>())
        return component;

    auto component = std::make_unique<T>(this);
    T* ptr = component.get();

    m_components.push_back(std::move(component));

    return ptr;
}

template<typename T>
    requires std::derived_from<T, Component>
T* Object::tryGetComponent() {
    for (const auto& component : m_components) {
        if (typeid(*component) == typeid(T))
            return static_cast<T*>(component.get());
    }

    return nullptr;
}

template<typename T>
    requires std::derived_from<T, Component>
void Object::removeComponent() {
    std::erase_if(m_components, [](const auto& component) {
        return typeid(*component) == typeid(T);
    });
}
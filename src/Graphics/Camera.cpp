#include "Graphics/Camera.hpp"

#include <algorithm>

sf::View Camera::m_view{{0.f, 0.f}, {1920.f, 1080.f}};
sf::Vector2f Camera::m_size{1920.f, 1080.f};
float Camera::m_zoom = 1.f;

const sf::Vector2f& Camera::getPosition() {
    return m_view.getCenter();
}

void Camera::setPosition(const sf::Vector2f& position) {
    m_view.setCenter(position);
}

const sf::Vector2f& Camera::getSize() {
    return m_size;
}

void Camera::setSize(const sf::Vector2f& size) {
    m_size.x = std::max(size.x, 0.001f);
    m_size.y = std::max(size.y, 0.001f);

    m_view.setSize(m_size * m_zoom);
}

float Camera::getZoom() {
    return m_zoom;
}

void Camera::setZoom(const float zoom) {
    m_zoom = std::max(zoom, 0.001f);

    m_view.setSize(m_size * m_zoom);
}

const sf::View& Camera::getView() {
    return m_view;
}
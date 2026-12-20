#pragma once

#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>

class Camera {
public:
    static const sf::Vector2f& getPosition();
    static void setPosition(const sf::Vector2f& position);

    static const sf::Vector2f& getSize();
    static void setSize(const sf::Vector2f& size);

    static float getZoom();
    static void setZoom(float zoom);

    static const sf::View& getView();

private:
    static sf::View m_view;
    static sf::Vector2f m_size;
    static float m_zoom;
};
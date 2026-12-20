#pragma once

#include <cstdint>
#include <string>

#include <SFML/Graphics.hpp>

class Application {
public:
    Application(
        unsigned int  windowSizeX,
        unsigned int windowSizeY,
        const std::string& windowName
    );

    void run();

private:
    sf::RenderWindow m_window;
    float m_mouseWheelDelta = 0.0f;

    void processEvents();
    void processEvent(const sf::Event& event);
};
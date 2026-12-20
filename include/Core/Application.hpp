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

    void processEvents();
    void processEvent(const sf::Event& event);
    void update();
    void render();
};
#pragma once

#include <cstdint>
#include <string>

#include <SFML/Graphics.hpp>

class Application {
public:
    Application(
        std::uint32_t windowSizeX,
        std::uint32_t windowSizeY,
        const std::string& windowName
    );

    void run();

private:
    sf::RenderWindow window;

    void processEvents();
    void processEvent(const sf::Event& event);
    void update();
    void render();
};
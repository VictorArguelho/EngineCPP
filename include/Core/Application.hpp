#pragma once

#include <cstdint>
#include <string>

#include <SFML/Graphics.hpp>

class Application {
public:
    static void initialize(
        unsigned int windowSizeX,
        unsigned int windowSizeY,
        const std::string& windowName
    );

    static void run();

    static void setResizable(bool resizable);
    static void setFullscreen(bool fullscreen);
    static void setResolution(const sf::Vector2u& resolution);
    static void setTitle(const std::string& title);

    static bool isFullscreen();
    static bool isResizable();

    static sf::Vector2u getResolution();
    static sf::RenderWindow& getWindow();

private:
    static sf::RenderWindow m_window;

    static std::string m_windowName;
    static sf::Vector2u m_resolution;

    static bool m_resizable;
    static bool m_fullscreen;

    static float m_mouseWheelDelta;

    static void createWindow();

    static void processEvents();
    static void processEvent(const sf::Event& event);
};
#include "Core/Application.hpp"

Application::Application(
    const std::uint32_t windowSizeX,
    const std::uint32_t windowSizeY,
    const std::string& windowName
)
    : window(
        sf::VideoMode({windowSizeX, windowSizeY}),
        windowName
    ) {
}

void Application::run() {
    while (window.isOpen()) {
        processEvents();
        update();

        window.clear(sf::Color::Black);
        render();
        window.display();
    }
}

void Application::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        processEvent(*event);
    }
}

void Application::processEvent(const sf::Event& event) {
    if (event.is<sf::Event::Closed>()) {
        window.close();
    }
}

void Application::update() {
    //gameUpdate
}

void Application::render() {
    //gameRenderer
}

#include "Core/Application.hpp"

#include <iostream>

#include "Core/Time.hpp"
#include "Core/Input/Input.hpp"
#include "Engine/Engine.hpp"
#include "Graphics/SpritesManager.hpp"

Application::Application(
    const std::uint32_t windowSizeX,
    const std::uint32_t windowSizeY,
    const std::string& windowName
)
    : m_window(
        sf::VideoMode({windowSizeX, windowSizeY}),
        windowName
    ) {
}

void Application::run() {
    Engine::start();

    while (m_window.isOpen()) {
        m_mouseWheelDelta = 0.0f;

        processEvents();

        if (!m_window.isOpen()) {
            break;
        }

        Time::update();
        Input::update(m_mouseWheelDelta);
        Engine::update();

        m_window.clear(sf::Color::Black);
        SpritesManager::drawSprites(m_window);
        m_window.display();
    }
}

void Application::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        processEvent(*event);
    }
}

void Application::processEvent(const sf::Event& event) {
    if (event.is<sf::Event::Closed>()) {
        m_window.close();
    }
    if (const auto* wheel = event.getIf<sf::Event::MouseWheelScrolled>()) {
        m_mouseWheelDelta += wheel->delta;
    }
}
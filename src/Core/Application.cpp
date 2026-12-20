#include "Core/Application.hpp"

#include <iostream>

#include "Core/Time.hpp"
#include "Core/Input/Input.hpp"
#include "Engine/Engine.hpp"
#include "Graphics/SpritesManager.hpp"

sf::RenderWindow Application::m_window;

std::string Application::m_windowName;

sf::Vector2u Application::m_resolution{1280, 720};

bool Application::m_resizable = true;
bool Application::m_fullscreen = false;

float Application::m_mouseWheelDelta = 0.f;

void Application::initialize(
    const unsigned int windowSizeX,
    const unsigned int windowSizeY,
    const std::string& windowName
) {
    m_resolution = {windowSizeX, windowSizeY};
    m_windowName = windowName;

    createWindow();
}

void Application::createWindow() {
    std::uint32_t style = sf::Style::Titlebar | sf::Style::Close;

    if (m_resizable)
        style |= sf::Style::Resize;

    const auto state = m_fullscreen
        ? sf::State::Fullscreen
        : sf::State::Windowed;

    const auto videoMode = m_fullscreen
        ? sf::VideoMode::getDesktopMode()
        : sf::VideoMode(m_resolution);

    m_window.create(
        videoMode,
        m_windowName,
        style,
        state
    );
}

void Application::setResizable(const bool resizable) {
    if (m_resizable == resizable)
        return;

    m_resizable = resizable;

    if (!m_fullscreen)
        createWindow();
}

void Application::setFullscreen(const bool fullscreen) {
    if (m_fullscreen == fullscreen)
        return;

    m_fullscreen = fullscreen;

    createWindow();
}

void Application::setResolution(const sf::Vector2u& resolution) {
    if (resolution.x == 0 || resolution.y == 0)
        return;

    if (m_resolution == resolution)
        return;

    m_resolution = resolution;

    if (!m_fullscreen)
        createWindow();
}

void Application::setTitle(const std::string& title) {
    m_windowName = title;
    m_window.setTitle(m_windowName);
}

bool Application::isFullscreen() {
    return m_fullscreen;
}

bool Application::isResizable() {
    return m_resizable;
}

sf::Vector2u Application::getResolution() {
    return m_window.getSize();
}

sf::RenderWindow& Application::getWindow() {
    return m_window;
}

void Application::run() {
    Engine::start();

    sf::Clock frameClock;
    sf::Clock updateClock;
    sf::Clock drawClock;
    sf::Clock displayClock;

    std::uint64_t frameCounter = 0;

    double updateTime = 0.0;
    double drawTime = 0.0;
    double displayTime = 0.0;
    double totalFrameTime = 0.0;

    while (m_window.isOpen()) {
        frameClock.restart();

        m_mouseWheelDelta = 0.f;

        processEvents();

        if (!m_window.isOpen())
            break;

        Time::update();
        Input::update(m_mouseWheelDelta);

        updateClock.restart();
        Engine::update();
        updateTime += updateClock.getElapsedTime().asMicroseconds();

        m_window.clear(sf::Color::Black);

        drawClock.restart();
        SpritesManager::drawSprites(m_window);
        drawTime += drawClock.getElapsedTime().asMicroseconds();

        displayClock.restart();
        m_window.display();
        displayTime += displayClock.getElapsedTime().asMicroseconds();

        totalFrameTime += frameClock.getElapsedTime().asMicroseconds();

        ++frameCounter;

        if (frameCounter >= 120) {
            constexpr double divisor = 120.0;

            const double avgUpdate = updateTime / divisor;
            const double avgDraw = drawTime / divisor;
            const double avgDisplay = displayTime / divisor;
            const double avgFrame = totalFrameTime / divisor;

            std::cout
                << "\n========== PERFORMANCE ==========\n"
                << std::fixed << std::setprecision(3)
                << "FPS:       " << 1000000.0 / avgFrame << '\n'
                << "Frame:     " << avgFrame / 1000.0 << " ms\n"
                << "Update:    " << avgUpdate / 1000.0 << " ms\n"
                << "Draw:      " << avgDraw / 1000.0 << " ms\n"
                << "Display:   " << avgDisplay / 1000.0 << " ms\n"
                << "=================================\n";

            frameCounter = 0;

            updateTime = 0.0;
            drawTime = 0.0;
            displayTime = 0.0;
            totalFrameTime = 0.0;
        }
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

    if (const auto* resized = event.getIf<sf::Event::Resized>()) {
        if (!m_fullscreen)
            m_resolution = resized->size;
    }
}
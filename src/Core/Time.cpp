#include "Core/Time.hpp"

#include <SFML/System.hpp>

void Time::update() {
    m_frame++;
    const sf::Time elapsed = m_clock.restart();

    m_deltaTime = elapsed.asMicroseconds();
    m_elapsedTime += m_deltaTime;
}

std::uint64_t Time::getFrameCount() {
    return m_frame;
}

std::uint64_t Time::getElapsedMilliseconds() {
    return m_elapsedTime / 1000;
}

std::uint64_t Time::getDeltaMilliseconds() {
    return m_deltaTime / 1000;
}

std::uint64_t Time::getElapsedMicroseconds() {
    return m_elapsedTime;
}

std::uint64_t Time::getDeltaMicroseconds() {
    return m_deltaTime;
}

float Time::getFPS() {
    if (m_deltaTime == 0) {
        return 0.0f;
    }

    return 1000000.0f / static_cast<float>(m_deltaTime);
}

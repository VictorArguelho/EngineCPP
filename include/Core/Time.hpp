#pragma once

#include <cstdint>
#include <SFML/System/Clock.hpp>

class Time {
    public:
        static void update();

        static std::uint64_t getFrameCount();
        static std::uint64_t getElapsedMilliseconds();
        static std::uint64_t getDeltaMilliseconds();
        static std::uint64_t getElapsedMicroseconds();
        static std::uint64_t getDeltaMicroseconds();
        static float getFPS();

    private:
        inline static sf::Clock m_clock;

        inline static std::uint64_t m_frame = 0;
        inline static std::uint64_t m_elapsedTime = 0;
        inline static std::uint64_t m_deltaTime = 0;
};

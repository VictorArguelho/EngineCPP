#pragma once
#include <SFML/System/Vector2.hpp>

class GameStarter {
    public:
        static void start();

    private:
        static void createAndSprite(sf::Vector2f position);
};

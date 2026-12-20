#include <Core/Application.hpp>
#include "Graphics/TextureManager.hpp"
#include "Graphics/SpritesManager.hpp"
#include "Graphics/Sprite.hpp"

int main() {
    TextureManager::load("and", "assets/sprites/And.png");
    Sprite* sprite = SpritesManager::createSprite("and");

    sprite->setPosition(sf::Vector2f{0, 0});
    sprite->setScale(sf::Vector2f{1, 1});

    Application application(
        1280,
        720,
        "Logic Gates Sandbox"
    );

    application.run();

    return 0;
}

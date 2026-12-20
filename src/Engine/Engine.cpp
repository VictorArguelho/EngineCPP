#include "Engine/Engine.hpp"

#include <iostream>

#include "Core/Time.hpp"
#include "Graphics/Sprite.hpp"
#include "Graphics/SpritesManager.hpp"
#include "Graphics/TextureManager.hpp"

static Sprite* sprite;

void Engine::start() {
    TextureManager::load("and", "assets/sprites/And.png");

    sprite = SpritesManager::createSprite("and");

    sprite->setPosition(sf::Vector2f{640, 360});
    sprite->setScale(sf::Vector2f{0.2, 0.2});
}

void Engine::update() {
    std::cout << Time::getFrameCount() << ": " << Time::getFPS() << std::endl;
}

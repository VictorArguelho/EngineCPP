#include "Game/GameStarter.hpp"

#include "Engine/ObjectsManager.hpp"
#include "Engine/Renderer.hpp"
#include "Graphics/TextureManager.hpp"

void GameStarter::start() {
    TextureManager::load("and", "assets/sprites/And.png");
    TextureManager::load("nand", "assets/sprites/Nand.png");
    TextureManager::load("nor", "assets/sprites/Nor.png");
    TextureManager::load("not", "assets/sprites/Not.png");
    TextureManager::load("or", "assets/sprites/Or.png");
    TextureManager::load("xnor", "assets/sprites/Xnor.png");
    TextureManager::load("xor", "assets/sprites/Xor.png");

    auto object = ObjectsManager::createObject();
    auto renderer = object->addComponent<Renderer>();

    object->setPosition(sf::Vector2f{ 300, 200 });
    renderer->setTexture("and");
    renderer->setScale(sf::Vector2f(0.2f, 0.2f));
}

#include "Game/GameStarter.hpp"

#include "Engine/ObjectsManager.hpp"
#include "Engine/Renderer.hpp"
#include "Game/CameraController.hpp"
#include "Graphics/TextureManager.hpp"

void GameStarter::start() {
    TextureManager::load("and", "assets/sprites/And.png");
    TextureManager::load("nand", "assets/sprites/Nand.png");
    TextureManager::load("nor", "assets/sprites/Nor.png");
    TextureManager::load("not", "assets/sprites/Not.png");
    TextureManager::load("or", "assets/sprites/Or.png");
    TextureManager::load("xnor", "assets/sprites/Xnor.png");
    TextureManager::load("xor", "assets/sprites/Xor.png");

    auto cameraController = ObjectsManager::createObject();
    cameraController->addComponent<CameraController>();

    const int X = 1000;
    const int Y = 100;

    for (int y = 0; y < Y; ++y) {
        for (int x = 0; x < X; ++x) {
            createAndSprite({
                x * 350.f,
                y * 230.f
            });
        }
    }
}

void GameStarter::createAndSprite(sf::Vector2f position) {
    auto object = ObjectsManager::createObject();
    auto renderer = object->addComponent<Renderer>();

    object->setPosition(position);

    renderer->setTexture("and");
    renderer->setScale(sf::Vector2f(0.2f, 0.2f));
}
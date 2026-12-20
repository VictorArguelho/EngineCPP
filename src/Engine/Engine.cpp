#include "Engine/Engine.hpp"

#include <iostream>

#include "Core/Time.hpp"
#include "Engine/ObjectsManager.hpp"
#include "Game/GameStarter.hpp"
#include "Graphics/TextureManager.hpp"

void Engine::start() {
    GameStarter::start();
    ObjectsManager::start();
}

void Engine::update() {
    //std::cout << Time::getFrameCount() << ": " << Time::getFPS() << std::endl;

    ObjectsManager::update();
}
#include "Engine/Engine.hpp"

#include <iostream>

#include "Core/Time.hpp"
#include "Core/Input/Input.hpp"
#include "Engine/ObjectsManager.hpp"
#include "Engine/Renderer.hpp"
#include "Graphics/Sprite.hpp"
#include "Graphics/SpritesManager.hpp"
#include "Graphics/TextureManager.hpp"

void Engine::start() {
    ObjectsManager::start();
}

void Engine::update() {
    std::cout << Time::getFrameCount() << ": " << Time::getFPS() << std::endl;

    ObjectsManager::update();
}

#include "Engine/Renderer.hpp"

#include "Engine/Object.hpp"
#include "Graphics/SpritesManager.hpp"

Renderer::Renderer(Object* object)
    : Component(object) {
    m_sprite = nullptr;
}

void Renderer::onUpdate() {
    m_sprite->setPosition(getObject()->getPosition());
}
#pragma once

#include "Engine/Component.hpp"

#include <SFML/Graphics/Sprite.hpp>

#include "Graphics/Sprite.hpp"

class Renderer : public Component {
public:
    explicit Renderer(Object* object);

protected:
    void onUpdate() override;

private:
    Sprite* m_sprite;
};

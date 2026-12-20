#pragma once

#include <SFML/System/Vector2.hpp>

#include "Engine/Component.hpp"

class CameraController : public Component {
public:
    explicit CameraController(Object* object);

protected:
    void onUpdate() override;

private:
    float m_targetZoom;
    float m_zoomSmoothness = 10.f;

    sf::Vector2f m_targetPosition;
    float m_smoothness = 12.f;
};

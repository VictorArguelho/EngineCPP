#include "Game/CameraController.hpp"

#include "Core/Application.hpp"
#include "Core/Time.hpp"
#include "Core/Input/Input.hpp"
#include "Graphics/Camera.hpp"

CameraController::CameraController(Object* object)
    : Component(object),
      m_targetZoom(Camera::getZoom()),
      m_targetPosition(Camera::getPosition()) {
}

void CameraController::onUpdate() {
    const float wheelDelta = Input::getMouseWheelDelta();

    if (wheelDelta != 0.f) {
        m_targetZoom *= std::pow(0.9f, wheelDelta);
    }

    const float deltaTime = static_cast<float>(Time::getDeltaMilliseconds()) / 1000.f;
    const float zoomFactor  = 1.f - std::exp(-m_zoomSmoothness * deltaTime);

    const float currentZoom = Camera::getZoom();

    Camera::setZoom(
        currentZoom + (m_targetZoom - currentZoom) * zoomFactor
    );

    if (Input::isButtonPressed(Button::MouseMiddle)) {
        auto& window = Application::getWindow();

        const auto currentMouse = Input::getMousePosition();
        const auto previousMouse = currentMouse - Input::getMouseTranslation();

        const auto currentWorld = window.mapPixelToCoords(currentMouse, Camera::getView());
        const auto previousWorld = window.mapPixelToCoords(previousMouse, Camera::getView());

        m_targetPosition += previousWorld - currentWorld;
    }

    const auto currentPosition = Camera::getPosition();

    const float positionFactor  = 1.f - std::exp(-m_smoothness * static_cast<float>(Time::getDeltaMilliseconds()) / 1000.f);

    Camera::setPosition(
        currentPosition + (m_targetPosition - currentPosition) * positionFactor
    );
}

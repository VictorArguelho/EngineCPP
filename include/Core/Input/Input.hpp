#pragma once

#include <array>
#include <optional>

#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#include "Core/Input/Button.hpp"

class Input {
    public:
        static void update(float mouseWheelDelta);

        static bool isButtonPressed(Button button);
        static bool isButtonJustPressed(Button button);
        static bool isButtonJustReleased(Button button);

        static sf::Vector2i getMousePosition();
        static sf::Vector2i getMouseTranslation();
        static float getMouseWheelDelta();

    private:
        static constexpr std::size_t BUTTON_COUNT =
            static_cast<std::size_t>(Button::Count);

        inline static std::array<bool, BUTTON_COUNT> m_currentButtons{};
        inline static std::array<bool, BUTTON_COUNT> m_previousButtons{};
        inline static sf::Vector2i m_currentMousePosition = sf::Vector2i{ 0, 0 };
        inline static sf::Vector2i m_lastMousePosition = sf::Vector2i{ 0, 0 };
        inline static float m_mouseWheelDelta = 0.0f;

        static bool isKeyboardButton(Button button);
        static bool isMouseButton(Button button);

        static std::optional<sf::Keyboard::Scancode> keyboardButtonToSFML(Button button);
        static std::optional<Button> keyboardButtonFromSFML(sf::Keyboard::Scancode scancode);

        static std::optional<sf::Mouse::Button> mouseButtonToSFML(Button button);
        static std::optional<Button> mouseButtonFromSFML(sf::Mouse::Button button);
};
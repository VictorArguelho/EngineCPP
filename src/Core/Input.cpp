#include "Core/Input/Input.hpp"
#include "Core/Input/Button.hpp"

#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

void Input::update(float mouseWheelDelta) {
    m_lastMousePosition = m_currentMousePosition;
    m_currentMousePosition = sf::Mouse::getPosition();

    m_mouseWheelDelta = mouseWheelDelta;

    for (std::size_t i = 0; i < static_cast<std::size_t>(Button::Count); i++) {
        const auto button = static_cast<Button>(i);

        m_previousButtons[i] = m_currentButtons[i];

        if (button == Button::WheelUp) {
            m_currentButtons[i] = m_mouseWheelDelta > 0;
        } else if (button == Button::WheelDown) {
            m_currentButtons[i] = m_mouseWheelDelta < 0;
        } else if (isKeyboardButton(button)) {
            m_currentButtons[i] =
                sf::Keyboard::isKeyPressed(
                    keyboardButtonToSFML(button).value()
                );
        } else if (isMouseButton(button)) {
            m_currentButtons[i] =
                sf::Mouse::isButtonPressed(
                    mouseButtonToSFML(button).value()
                );
        } else {
            m_currentButtons[i] = false;
        }
    }
}

bool Input::isButtonPressed(Button button) {
    return m_currentButtons[static_cast<std::size_t>(button)];
}

bool Input::isButtonJustPressed(Button button) {
    const auto index = static_cast<std::size_t>(button);
    return m_currentButtons[index] && !m_previousButtons[index];
}

bool Input::isButtonJustReleased(Button button) {
    const auto index = static_cast<std::size_t>(button);
    return !m_currentButtons[index] && m_previousButtons[index];
}

sf::Vector2i Input::getMousePosition() {
    return m_currentMousePosition;
}

sf::Vector2i Input::getMouseTranslation() {
    return getMousePosition() - m_lastMousePosition;
}

float Input::getMouseWheelDelta() {
    return m_mouseWheelDelta;
}

bool Input::isKeyboardButton(Button button) {
    return keyboardButtonToSFML(button).has_value();
}

bool Input::isMouseButton(Button button) {
    return mouseButtonToSFML(button).has_value();
}

std::optional<sf::Keyboard::Scancode> Input::keyboardButtonToSFML(Button button) {
    using Scan = sf::Keyboard::Scan;

    switch (button) {
        // Letters
        case Button::A: return Scan::A;
        case Button::B: return Scan::B;
        case Button::C: return Scan::C;
        case Button::D: return Scan::D;
        case Button::E: return Scan::E;
        case Button::F: return Scan::F;
        case Button::G: return Scan::G;
        case Button::H: return Scan::H;
        case Button::I: return Scan::I;
        case Button::J: return Scan::J;
        case Button::K: return Scan::K;
        case Button::L: return Scan::L;
        case Button::M: return Scan::M;
        case Button::N: return Scan::N;
        case Button::O: return Scan::O;
        case Button::P: return Scan::P;
        case Button::Q: return Scan::Q;
        case Button::R: return Scan::R;
        case Button::S: return Scan::S;
        case Button::T: return Scan::T;
        case Button::U: return Scan::U;
        case Button::V: return Scan::V;
        case Button::W: return Scan::W;
        case Button::X: return Scan::X;
        case Button::Y: return Scan::Y;
        case Button::Z: return Scan::Z;

        // Alphanumeric Numbers
        case Button::Alpha0: return Scan::Num0;
        case Button::Alpha1: return Scan::Num1;
        case Button::Alpha2: return Scan::Num2;
        case Button::Alpha3: return Scan::Num3;
        case Button::Alpha4: return Scan::Num4;
        case Button::Alpha5: return Scan::Num5;
        case Button::Alpha6: return Scan::Num6;
        case Button::Alpha7: return Scan::Num7;
        case Button::Alpha8: return Scan::Num8;
        case Button::Alpha9: return Scan::Num9;

        // Function Keys
        case Button::F1: return Scan::F1;
        case Button::F2: return Scan::F2;
        case Button::F3: return Scan::F3;
        case Button::F4: return Scan::F4;
        case Button::F5: return Scan::F5;
        case Button::F6: return Scan::F6;
        case Button::F7: return Scan::F7;
        case Button::F8: return Scan::F8;
        case Button::F9: return Scan::F9;
        case Button::F10: return Scan::F10;
        case Button::F11: return Scan::F11;
        case Button::F12: return Scan::F12;

        // Navigation
        case Button::ArrowLeft: return Scan::Left;
        case Button::ArrowUp: return Scan::Up;
        case Button::ArrowRight: return Scan::Right;
        case Button::ArrowDown: return Scan::Down;
        case Button::Home: return Scan::Home;
        case Button::End: return Scan::End;
        case Button::PageUp: return Scan::PageUp;
        case Button::PageDown: return Scan::PageDown;

        // Numpad Numbers
        case Button::Numpad0: return Scan::Numpad0;
        case Button::Numpad1: return Scan::Numpad1;
        case Button::Numpad2: return Scan::Numpad2;
        case Button::Numpad3: return Scan::Numpad3;
        case Button::Numpad4: return Scan::Numpad4;
        case Button::Numpad5: return Scan::Numpad5;
        case Button::Numpad6: return Scan::Numpad6;
        case Button::Numpad7: return Scan::Numpad7;
        case Button::Numpad8: return Scan::Numpad8;
        case Button::Numpad9: return Scan::Numpad9;

        // Numpad Operators
        case Button::NumpadPlus: return Scan::NumpadPlus;
        case Button::NumpadMinus: return Scan::NumpadMinus;
        case Button::NumpadMultiply: return Scan::NumpadMultiply;
        case Button::NumpadDivide: return Scan::NumpadDivide;
        case Button::NumpadDecimal: return Scan::NumpadDecimal;
        case Button::NumpadEnter: return Scan::NumpadEnter;
        case Button::NumpadEqual: return Scan::NumpadEqual;

        // Modifiers
        case Button::LeftShift: return Scan::LShift;
        case Button::RightShift: return Scan::RShift;
        case Button::LeftControl: return Scan::LControl;
        case Button::RightControl: return Scan::RControl;
        case Button::LeftAlt: return Scan::LAlt;
        case Button::RightAlt: return Scan::RAlt;
        case Button::LeftSystem: return Scan::LSystem;
        case Button::RightSystem: return Scan::RSystem;

        // Action Keys
        case Button::Space: return Scan::Space;
        case Button::Enter: return Scan::Enter;
        case Button::Escape: return Scan::Escape;
        case Button::Tab: return Scan::Tab;
        case Button::Backspace: return Scan::Backspace;
        case Button::Delete: return Scan::Delete;
        case Button::Insert: return Scan::Insert;
        case Button::CapsLock: return Scan::CapsLock;
        case Button::NumLock: return Scan::NumLock;
        case Button::ScrollLock: return Scan::ScrollLock;
        case Button::PrintScreen: return Scan::PrintScreen;
        case Button::Pause: return Scan::Pause;

        // Punctuation
        case Button::Grave: return Scan::Grave;
        case Button::Hyphen: return Scan::Hyphen;
        case Button::Equal: return Scan::Equal;
        case Button::LBracket: return Scan::LBracket;
        case Button::RBracket: return Scan::RBracket;
        case Button::Semicolon: return Scan::Semicolon;
        case Button::Apostrophe: return Scan::Apostrophe;
        case Button::Comma: return Scan::Comma;
        case Button::Period: return Scan::Period;
        case Button::Slash: return Scan::Slash;
        case Button::Backslash: return Scan::Backslash;

        default:
            return std::nullopt;
    }
}

std::optional<Button> Input::keyboardButtonFromSFML(sf::Keyboard::Scancode scancode) {
    using Scan = sf::Keyboard::Scan;

    switch (scancode) {
        // Letters
        case Scan::A: return Button::A;
        case Scan::B: return Button::B;
        case Scan::C: return Button::C;
        case Scan::D: return Button::D;
        case Scan::E: return Button::E;
        case Scan::F: return Button::F;
        case Scan::G: return Button::G;
        case Scan::H: return Button::H;
        case Scan::I: return Button::I;
        case Scan::J: return Button::J;
        case Scan::K: return Button::K;
        case Scan::L: return Button::L;
        case Scan::M: return Button::M;
        case Scan::N: return Button::N;
        case Scan::O: return Button::O;
        case Scan::P: return Button::P;
        case Scan::Q: return Button::Q;
        case Scan::R: return Button::R;
        case Scan::S: return Button::S;
        case Scan::T: return Button::T;
        case Scan::U: return Button::U;
        case Scan::V: return Button::V;
        case Scan::W: return Button::W;
        case Scan::X: return Button::X;
        case Scan::Y: return Button::Y;
        case Scan::Z: return Button::Z;

        // Alphanumeric Numbers
        case Scan::Num0: return Button::Alpha0;
        case Scan::Num1: return Button::Alpha1;
        case Scan::Num2: return Button::Alpha2;
        case Scan::Num3: return Button::Alpha3;
        case Scan::Num4: return Button::Alpha4;
        case Scan::Num5: return Button::Alpha5;
        case Scan::Num6: return Button::Alpha6;
        case Scan::Num7: return Button::Alpha7;
        case Scan::Num8: return Button::Alpha8;
        case Scan::Num9: return Button::Alpha9;

        // Function Keys
        case Scan::F1: return Button::F1;
        case Scan::F2: return Button::F2;
        case Scan::F3: return Button::F3;
        case Scan::F4: return Button::F4;
        case Scan::F5: return Button::F5;
        case Scan::F6: return Button::F6;
        case Scan::F7: return Button::F7;
        case Scan::F8: return Button::F8;
        case Scan::F9: return Button::F9;
        case Scan::F10: return Button::F10;
        case Scan::F11: return Button::F11;
        case Scan::F12: return Button::F12;

        // Navigation
        case Scan::Left: return Button::ArrowLeft;
        case Scan::Up: return Button::ArrowUp;
        case Scan::Right: return Button::ArrowRight;
        case Scan::Down: return Button::ArrowDown;
        case Scan::Home: return Button::Home;
        case Scan::End: return Button::End;
        case Scan::PageUp: return Button::PageUp;
        case Scan::PageDown: return Button::PageDown;

        // Numpad Numbers
        case Scan::Numpad0: return Button::Numpad0;
        case Scan::Numpad1: return Button::Numpad1;
        case Scan::Numpad2: return Button::Numpad2;
        case Scan::Numpad3: return Button::Numpad3;
        case Scan::Numpad4: return Button::Numpad4;
        case Scan::Numpad5: return Button::Numpad5;
        case Scan::Numpad6: return Button::Numpad6;
        case Scan::Numpad7: return Button::Numpad7;
        case Scan::Numpad8: return Button::Numpad8;
        case Scan::Numpad9: return Button::Numpad9;

        // Numpad Operators
        case Scan::NumpadPlus: return Button::NumpadPlus;
        case Scan::NumpadMinus: return Button::NumpadMinus;
        case Scan::NumpadMultiply: return Button::NumpadMultiply;
        case Scan::NumpadDivide: return Button::NumpadDivide;
        case Scan::NumpadDecimal: return Button::NumpadDecimal;
        case Scan::NumpadEnter: return Button::NumpadEnter;
        case Scan::NumpadEqual: return Button::NumpadEqual;

        // Modifiers
        case Scan::LShift: return Button::LeftShift;
        case Scan::RShift: return Button::RightShift;
        case Scan::LControl: return Button::LeftControl;
        case Scan::RControl: return Button::RightControl;
        case Scan::LAlt: return Button::LeftAlt;
        case Scan::RAlt: return Button::RightAlt;
        case Scan::LSystem: return Button::LeftSystem;
        case Scan::RSystem: return Button::RightSystem;

        // Action Keys
        case Scan::Space: return Button::Space;
        case Scan::Enter: return Button::Enter;
        case Scan::Escape: return Button::Escape;
        case Scan::Tab: return Button::Tab;
        case Scan::Backspace: return Button::Backspace;
        case Scan::Delete: return Button::Delete;
        case Scan::Insert: return Button::Insert;
        case Scan::CapsLock: return Button::CapsLock;
        case Scan::NumLock: return Button::NumLock;
        case Scan::ScrollLock: return Button::ScrollLock;
        case Scan::PrintScreen: return Button::PrintScreen;
        case Scan::Pause: return Button::Pause;

        // Punctuation
        case Scan::Grave: return Button::Grave;
        case Scan::Hyphen: return Button::Hyphen;
        case Scan::Equal: return Button::Equal;
        case Scan::LBracket: return Button::LBracket;
        case Scan::RBracket: return Button::RBracket;
        case Scan::Semicolon: return Button::Semicolon;
        case Scan::Apostrophe: return Button::Apostrophe;
        case Scan::Comma: return Button::Comma;
        case Scan::Period: return Button::Period;
        case Scan::Slash: return Button::Slash;
        case Scan::Backslash: return Button::Backslash;

        default:
            return std::nullopt;
    }
}

std::optional<sf::Mouse::Button> Input::mouseButtonToSFML(Button button) {
    switch (button) {
        case Button::MouseLeft:
            return sf::Mouse::Button::Left;

        case Button::MouseRight:
            return sf::Mouse::Button::Right;

        case Button::MouseMiddle:
            return sf::Mouse::Button::Middle;

        case Button::MouseExtra1:
            return sf::Mouse::Button::Extra1;

        case Button::MouseExtra2:
            return sf::Mouse::Button::Extra2;

        default:
            return std::nullopt;
    }
}

std::optional<Button> Input::mouseButtonFromSFML(sf::Mouse::Button button) {
    switch (button) {
        case sf::Mouse::Button::Left:
            return Button::MouseLeft;

        case sf::Mouse::Button::Right:
            return Button::MouseRight;

        case sf::Mouse::Button::Middle:
            return Button::MouseMiddle;

        case sf::Mouse::Button::Extra1:
            return Button::MouseExtra1;

        case sf::Mouse::Button::Extra2:
            return Button::MouseExtra2;

        default:
            return std::nullopt;
    }
}
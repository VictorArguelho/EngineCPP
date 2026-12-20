#pragma once

#include <cstdint>

enum class Button : uint8_t {
    // Letters
    A, B, C, D, E, F, G, H, I, J, K, L, M,
    N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

    // Alphanumeric Numbers
    Alpha0, Alpha1, Alpha2, Alpha3, Alpha4,
    Alpha5, Alpha6, Alpha7, Alpha8, Alpha9,

    // Function Keys
    F1, F2, F3, F4, F5, F6,
    F7, F8, F9, F10, F11, F12,

    // Navigation
    ArrowLeft, ArrowUp, ArrowRight, ArrowDown,
    Home, End, PageUp, PageDown,

    // Numpad Numbers
    Numpad0, Numpad1, Numpad2, Numpad3, Numpad4,
    Numpad5, Numpad6, Numpad7, Numpad8, Numpad9,

    // Numpad Operators
    NumpadPlus,
    NumpadMinus,
    NumpadMultiply,
    NumpadDivide,
    NumpadDecimal,
    NumpadEnter,
    NumpadEqual,

    // Modifiers
    LeftShift, RightShift,
    LeftControl, RightControl,
    LeftAlt, RightAlt,
    LeftSystem, RightSystem,

    // Action Keys
    Space,
    Enter,
    Escape,
    Tab,
    Backspace,
    Delete,
    Insert,
    CapsLock,
    NumLock,
    ScrollLock,
    PrintScreen,
    Pause,

    // Punctuation
    Grave,
    Hyphen,
    Equal,
    LBracket,
    RBracket,
    Semicolon,
    Apostrophe,
    Comma,
    Period,
    Slash,
    Backslash,

    // Mouse Buttons
    MouseLeft,
    MouseRight,
    MouseMiddle,
    MouseExtra1,
    MouseExtra2,
    WheelUp,
    WheelDown,

    // Count
    Count
};

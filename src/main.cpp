#include <Core/Application.hpp>

int main() {
    Application::initialize(
        1280,
        720,
        "Logic Gates Sandbox"
    );

    Application::run();

    return 0;
}
#include <Core/Application.hpp>
#include "Graphics/TextureManager.hpp"

int main() {
    Application application(
        1280,
        720,
        "Logic Gates Sandbox"
    );

    application.run();

    return 0;
}

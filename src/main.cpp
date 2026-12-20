#include <Core/Application.hpp>
#include "Graphics/TextureManager.hpp"
#include "Graphics/SpritesManager.hpp"
#include "Graphics/Sprite.hpp"

int main() {
    Application application(
        1280,
        720,
        "Logic Gates Sandbox"
    );

    application.run();

    return 0;
}

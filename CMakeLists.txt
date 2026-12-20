cmake_minimum_required(VERSION 3.21)

project(LogicGatesSandbox
        VERSION 0.1.0
        LANGUAGES CXX
)

# Configurações do C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Diretórios de cabeçalhos
include_directories(include)

# Dependências
find_package(SFML 3 CONFIG REQUIRED COMPONENTS Graphics Window System)

# Arquivos do projeto
file(GLOB_RECURSE SOURCES
        CONFIGURE_DEPENDS
        src/*.cpp
)

# Executável
add_executable(LogicGatesSandbox ${SOURCES}
        src/Graphics/Sprite.cpp
        src/Graphics/SPritesManager.cpp
        src/Core/Time.cpp
        src/Core/Input.cpp
        src/Engine/Engine.cpp
        src/Engine/ObjectsManager.cpp
        src/Engine/Object.cpp
        src/Engine/Component.cpp
        src/Engine/Renderer.cpp
        src/Game/GameStarter.cpp
        src/Graphics/Camera.cpp
        src/Game/CameraController.cpp)

# Configurações do executável
set_target_properties(LogicGatesSandbox PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
        VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
)

# Copiar assets para a pasta de build
file(COPY ${CMAKE_SOURCE_DIR}/assets
        DESTINATION ${CMAKE_BINARY_DIR})

# Bibliotecas
target_link_libraries(LogicGatesSandbox PRIVATE
        SFML::Graphics
        SFML::Window
        SFML::System
)
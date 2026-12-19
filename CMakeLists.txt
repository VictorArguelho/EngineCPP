cmake_minimum_required(VERSION 3.21)

project(LogicGatesSandbox
        VERSION 1.0.0
        LANGUAGES CXX
)

# Configurações do C++
set(CMAKE_CXX_STANDARD 17)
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
        src/main.cpp
        src/Core/Application.cpp)

# Bibliotecas
target_link_libraries(LogicGatesSandbox PRIVATE
        SFML::Graphics
        SFML::Window
        SFML::System
)
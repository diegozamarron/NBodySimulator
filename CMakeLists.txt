cmake_minimum_required(VERSION 4.4)
project(NBodySimulator)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW ON
        SYSTEM
)

set(BUILD_SHARED_LIBS OFF)
FetchContent_MakeAvailable(SFML)

add_executable(NBodySimulator main.cpp
        Particle.cpp
        Particle.h
        Vector2D.cpp
        Vector2D.h
)

target_link_libraries(NBodySimulator PRIVATE SFML::Graphics)
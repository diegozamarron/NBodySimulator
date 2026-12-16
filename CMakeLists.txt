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
        ForceCalculator.h
        DirectSolver.cpp
        DirectSolver.h
        Constants.h
        QuadTreeNode.cpp
        QuadTreeNode.h
)

if(MINGW)
    target_link_options(NBodySimulator PRIVATE -static-libgcc -static-libstdc++)

    get_filename_component(MINGW_BIN ${CMAKE_CXX_COMPILER} DIRECTORY)
    add_custom_command(TARGET NBodySimulator POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MINGW_BIN}/libwinpthread-1.dll" $<TARGET_FILE_DIR:NBodySimulator>)
endif()

target_link_libraries(NBodySimulator PRIVATE SFML::Graphics)
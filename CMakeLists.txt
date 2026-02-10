cmake_minimum_required(VERSION 3.10)
project(KangorooJump)

set(CMAKE_CXX_STANDARD 20)

# Wskaż Homebrew SFML
set(CMAKE_PREFIX_PATH "/opt/homebrew/Cellar/sfml/3.0.2")

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(KangorooJump main.cpp Game.cpp Player.cpp)

target_link_libraries(KangorooJump
        SFML::Graphics
        SFML::Window
        SFML::System
)

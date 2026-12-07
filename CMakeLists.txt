
cmake_minimum_required(VERSION 3.16)
project(VisualNovel)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)

add_executable(vn
    src/main.cpp
    src/MusicManager.cpp
)

target_link_libraries(vn PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)

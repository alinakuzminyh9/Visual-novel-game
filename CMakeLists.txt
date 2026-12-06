cmake_minimum_required(VERSION 3.16)

project(VisualNovel)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(vn
    src/main.cpp
    src/Dialogue.cpp
    src/Story.cpp
)

target_link_libraries(vn PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)
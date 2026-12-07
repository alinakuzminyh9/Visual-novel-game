cmake_minimum_required(VERSION 3.16)

project(VisualNovel)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

if(WIN32)
    add_executable(vn WIN32
        src/main.cpp
        src/Dialogue.cpp
        src/Story.cpp
    )
else()
    add_executable(vn
        src/main.cpp
        src/Dialogue.cpp
        src/Story.cpp
    )
endif()

target_link_libraries(vn PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)
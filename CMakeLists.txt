cmake_minimum_required(VERSION 3.16)

project(VisualNovel LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)

add_executable(vn
    src/main.cpp
    src/Dialogue.cpp
    src/Story.cpp
    src/MusicManager.cpp
)

# Явно указываем, что это консольное приложение,
# использующее стандартную функцию main().
set_target_properties(vn PROPERTIES
    WIN32_EXECUTABLE FALSE
)

if(MSVC)
    target_link_options(vn PRIVATE /SUBSYSTEM:CONSOLE)
endif()

target_link_libraries(vn PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)

add_custom_command(TARGET vn POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:vn>/assets"
)

add_custom_command(TARGET vn POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:vn>/assets"
)
=======
)
# Копирование ресурсов в папку сборки
file(COPY ${CMAKE_SOURCE_DIR}/assets
     DESTINATION ${CMAKE_BINARY_DIR})
>>>>>>> Stashed changes



#include <SFML/Graphics.hpp>

#include <filesystem>
#include <optional>
#include <string>
#include <system_error>
#include <iostream>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include "Story.h"
#include "MusicManager.h"

int main(int argc, char* argv[])
{
    // Устанавливаем рабочую папку рядом с exe
#ifdef _WIN32

    wchar_t exePath[MAX_PATH];

    DWORD length = GetModuleFileNameW(
        nullptr,
        exePath,
        MAX_PATH
    );

    if (length > 0 && length < MAX_PATH)
    {
        std::filesystem::path executablePath(
            std::wstring(exePath, length)
        );

        std::filesystem::current_path(
            executablePath.parent_path()
        );
    }

#else

    if (argc > 0)
    {
        std::error_code error;

        auto executablePath =
            std::filesystem::absolute(argv[0], error);

        if (!error)
        {
            std::filesystem::current_path(
                executablePath.parent_path(),
                error
            );
        }
    }

#endif

    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Visual Novel"
    );

    window.setView(
        sf::View(
            sf::FloatRect(
                {0.f, 0.f},
                {
                    static_cast<float>(window.getSize().x),
                    static_cast<float>(window.getSize().y)
                }
            )
        )
    );

    sf::Font font;

    if (!font.openFromFile("assets/fonts/DejaVuSerif.ttf"))
    {
#ifdef _WIN32
        MessageBoxW(
            nullptr,
            L"Не удалось загрузить шрифт игры!",
            L"Visual Novel",
            MB_OK | MB_ICONERROR
        );
#endif
        return 1;
    }

    Story story;

MusicManager musicManager;

if (!musicManager.playMusic("assets/Music/menu.mp3.mp3"))
{
    std::cerr << "Не удалось загрузить музыку меню!\n";
}

    while (window.isOpen())
    {
        while (const std::optional<sf::Event> event =
            window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* resized =
                event->getIf<sf::Event::Resized>())
            {
                window.setView(
                    sf::View(
                        sf::FloatRect(
                            {0.f, 0.f},
                            {
                                static_cast<float>(resized->size.x),
                                static_cast<float>(resized->size.y)
                            }
                        )
                    )
                );
            }

            if (event->is<sf::Event::KeyPressed>())
            {
                const auto* key =
                    event->getIf<sf::Event::KeyPressed>();

                if (key)
                {
                    story.handleKey(key->code);
                }
            }
        }

        window.clear(sf::Color(40, 45, 55));

        story.draw(window, font);

        window.display();
    }

    return 0;
}

#include <SFML/Graphics.hpp>
#include <iostream>

#include "Story.h"

int main()
{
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
        std::cout << "Ошибка загрузки шрифта!" << std::endl;
        return 1;
    }

    Story story;

    
    while (window.isOpen())
    {
        while (const std::optional<sf::Event> event =
            window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* resized = event->getIf<sf::Event::Resized>())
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
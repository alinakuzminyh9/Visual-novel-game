#include <SFML/Graphics.hpp>

#include "Dialogue.h"

#include <iostream>

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({1280, 720}),
        "Visual Novel"
    );

    sf::Font font;

    if (!font.openFromFile(
        "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf"
    ))
    {
        std::cout << "Ошибка загрузки шрифта!" << std::endl;
        return 1;
    }

    Dialogue dialogue;

    dialogue.addLine(
        "Мужчина",
        "Если бы я просто промолчал, спокойно бы шел домой."
    );

    dialogue.addLine(
        "Мужчина",
        "Кажется, мне не обязательно было делиться своим мнением."
    );

    dialogue.addLine(
        "",
        "Начинает идти снег. Голоса приближаются."
    );

    dialogue.addLine(
        "Мужчина",
        "Лёд на реке давно застыл и выглядит толстым."
    );


    while (window.isOpen())
    {
        while (const std::optional<sf::Event> event =
            window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (event->is<sf::Event::KeyPressed>())
            {
                const auto* key =
                    event->getIf<sf::Event::KeyPressed>();

                if (key &&
                    (key->code == sf::Keyboard::Key::Space ||
                     key->code == sf::Keyboard::Key::Enter))
                {
                    dialogue.next();
                }
            }
        }

        window.clear(
            sf::Color(40, 45, 55)
        );

        dialogue.draw(window, font);

        window.display();
    }

    return 0;
}
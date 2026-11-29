#include <SFML/Graphics.hpp>
#include <iostream>

int main()
{
    // Создаём окно игры
    sf::RenderWindow window(
        sf::VideoMode({800, 600}),
        "Our Visual Novel"
    );

    window.setPosition({100, 100});

    // Загружаем фоновое изображение
    sf::Texture backgroundTexture;

    if (!backgroundTexture.loadFromFile("assets/images/forest.jpg"))
    {
        std::cout << "Ошибка загрузки фона!" << std::endl;
        return 1;
    }

    // Создаём спрайт для фонового изображения
    sf::Sprite background(backgroundTexture);

    // Подгоняем фон под размер окна
    background.setScale({
        800.0f / backgroundTexture.getSize().x,
        600.0f / backgroundTexture.getSize().y
    });

    // Загружаем шрифт
    sf::Font font;

    if (!font.openFromFile("assetss/fonts/Roboto-Regular.ttf"))
    {
        std::cout << "Ошибка загрузки шрифта!" << std::endl;
        return 1;
    }

    // Создаём диалоговое окно
    sf::RectangleShape dialogBox;

    dialogBox.setSize({760.0f, 150.0f});
    dialogBox.setPosition({20.0f, 430.0f});
    dialogBox.setFillColor(sf::Color(10, 15, 25, 210));
    dialogBox.setOutlineThickness(2.0f);
    dialogBox.setOutlineColor(sf::Color(180, 190, 200));

    // Создаём текст диалога
    sf::Text dialogueText(font);

    dialogueText.setString(
        "Мужчина быстро бежит по заснеженному лесу. "
        "Вдалеке слышатся крики. Кажется, он от кого-то убегает."
    );

    dialogueText.setCharacterSize(22);
    dialogueText.setFillColor(sf::Color::White);
    dialogueText.setPosition({45.0f, 455.0f});

    // Главный игровой цикл
    while (window.isOpen())
    {
        // Обрабатываем события
        while (const std::optional<sf::Event> event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        // Отображаем сцену
        window.clear();

        window.draw(background);
        window.draw(dialogBox);
        window.draw(dialogueText);

        window.display();
    }

    return 0;
}
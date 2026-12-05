#include "Dialogue.h"

#include <sstream>

// Конструктор
Dialogue::Dialogue()
{
    currentLine = 0;
}


// Добавление новой реплики
void Dialogue::addLine(
    const std::string& characterName,
    const std::string& text
)
{
    DialogueLine newLine;

    newLine.characterName = characterName;
    newLine.text = text;

    lines.push_back(newLine);
}


// Переход к следующей реплике
void Dialogue::next()
{
    if (currentLine < static_cast<int>(lines.size()))
    {
        currentLine++;
    }
}


// Проверка окончания диалогов
bool Dialogue::isFinished() const
{
    return currentLine >= static_cast<int>(lines.size());
}


// Перенос длинного текста
std::string Dialogue::wrapText(
    const std::string& text,
    int maxCharacters
)
{
    std::stringstream words(text);

    std::string word;
    std::string result;
    std::string currentLineText;

    while (words >> word)
    {
        if (!currentLineText.empty() &&
            currentLineText.size() + word.size() + 1 > maxCharacters)
        {
            result += currentLineText + "\n";
            currentLineText = word;
        }
        else
        {
            if (!currentLineText.empty())
            {
                currentLineText += " ";
            }

            currentLineText += word;
        }
    }

    result += currentLineText;

    return result;
}


// Отображение диалогового окна
void Dialogue::draw(
    sf::RenderWindow& window,
    const sf::Font& font
)
{
    if (isFinished())
    {
        return;
    }

    float windowWidth =
        static_cast<float>(window.getSize().x);

    float windowHeight =
        static_cast<float>(window.getSize().y);


    // Создаём диалоговое окно
    sf::RectangleShape dialogBox;

    dialogBox.setSize({
        windowWidth - 40.f,
        190.f
    });

    dialogBox.setPosition({
        20.f,
        windowHeight - 210.f
    });

    dialogBox.setFillColor(
        sf::Color(10, 10, 15, 220)
    );

    dialogBox.setOutlineThickness(2.f);

    dialogBox.setOutlineColor(
        sf::Color(200, 200, 200)
    );


    // Имя персонажа
    sf::Text nameText(font);

    nameText.setString(
    sf::String::fromUtf8(
        lines[currentLine].characterName.begin(),
        lines[currentLine].characterName.end()
    )
);

    nameText.setCharacterSize(26);

    nameText.setFillColor(
        sf::Color(230, 200, 150)
    );

    nameText.setPosition({
        45.f,
        windowHeight - 195.f
    });


    // Текст реплики
    sf::Text dialogueText(font);

    std::string wrapped = wrapText(lines[currentLine].text, 85);

    dialogueText.setString(
      sf::String::fromUtf8(
        wrapped.begin(),
        wrapped.end()
      )
    );

    dialogueText.setCharacterSize(23);

    dialogueText.setFillColor(sf::Color::White);

    dialogueText.setPosition({
        45.f,
        windowHeight - 150.f
    });


    // Подсказка
    sf::Text hintText(font);

    std::string hint = "SPACE / ENTER - далее";

    hintText.setString(
      sf::String::fromUtf8(hint.begin(), hint.end())
    );

    hintText.setCharacterSize(15);

    hintText.setFillColor(
        sf::Color(180, 180, 180)
    );

    hintText.setPosition({
        windowWidth - 230.f,
        windowHeight - 45.f
    });


    // Отображаем элементы
    window.draw(dialogBox);
    window.draw(nameText);
    window.draw(dialogueText);
    window.draw(hintText);
}
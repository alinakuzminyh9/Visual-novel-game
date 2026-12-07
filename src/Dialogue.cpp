#include "Dialogue.h"

#include <sstream>
#include <algorithm>


Dialogue::Dialogue()
{
    currentLine = 0;
    currentPage = 0;
}


void Dialogue::addLine(
    const std::string& characterName,
    const std::string& text,
    const std::string& backgroundPath
)
{
    lines.push_back({
        characterName,
        text,
        backgroundPath
    });
}

const std::string& Dialogue::getCurrentBackgroundPath() const
{
    static const std::string emptyPath;

    if (lines.empty() || currentLine >= lines.size())
        return emptyPath;

    return lines[currentLine].backgroundPath;
}


void Dialogue::clear()
{
    lines.clear();
    currentLine = 0;
    currentPage = 0;
    currentPages.clear();
}


void Dialogue::next()
{
    // Если есть следующая страница,
    // сначала показываем её
    if (currentPage + 1 < currentPages.size())
    {
        currentPage++;
        return;
    }

    // Если страниц больше нет,
    // переходим к следующей реплике
    if (!isFinished())
    {
        currentLine++;
        currentPage = 0;
        currentPages.clear();
    }
}


bool Dialogue::isFinished() const
{
    return currentLine >= lines.size();
}


std::size_t Dialogue::getCurrentLine() const
{
    return currentLine;
}


std::size_t Dialogue::getCurrentPage() const
{
    return currentPage;
}


void Dialogue::setCurrentLine(std::size_t line)
{
    if (line <= lines.size())
    {
        currentLine = line;
        currentPage = 0;
        currentPages.clear();
    }
}


void Dialogue::setCurrentPage(std::size_t page)
{
    currentPage = page;
}


const std::vector<DialogueLine>& Dialogue::getLines() const
{
    return lines;
}


void Dialogue::setLines(
    const std::vector<DialogueLine>& newLines
)
{
    lines = newLines;
    currentLine = 0;
    currentPage = 0;
    currentPages.clear();
}


// Перенос текста
std::string Dialogue::wrapText(
    const std::string& text,
    const sf::Font& font,
    unsigned int characterSize,
    float maxWidth
) const
{
    std::stringstream words(text);

    std::string word;
    std::string result;
    std::string currentLineText;

    sf::Text measurement(font);
    measurement.setCharacterSize(characterSize);

    while (words >> word)
    {
        std::string candidate = currentLineText.empty()
            ? word
            : currentLineText + " " + word;

        measurement.setString(
            sf::String::fromUtf8(
                candidate.begin(),
                candidate.end()
            )
        );

        if (!currentLineText.empty() &&
            measurement.getLocalBounds().size.x > maxWidth)
        {
            result += currentLineText + "\n";
            currentLineText = word;
        }
        else
        {
            currentLineText = candidate;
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


    // Размеры панели
    float boxHeight = windowHeight * 0.34f;

    float marginX = windowWidth * 0.025f;
    float marginY = windowHeight * 0.025f;

    float panelTop =
        windowHeight - boxHeight - marginY;


    // Диалоговая панель
    sf::RectangleShape dialogBox(
        sf::Vector2f(
            windowWidth - 2 * marginX,
            boxHeight
        )
    );

    dialogBox.setPosition(
        sf::Vector2f(marginX, panelTop)
    );

    dialogBox.setFillColor(
        sf::Color(10, 10, 15, 230)
    );

    dialogBox.setOutlineThickness(2.f);

    dialogBox.setOutlineColor(
        sf::Color(200, 200, 200)
    );

    window.draw(dialogBox);


    // Имя персонажа
    sf::Text nameText(font);

    std::string name =
        lines[currentLine].characterName;

    nameText.setString(
        sf::String::fromUtf8(
            name.begin(),
            name.end()
        )
    );

    nameText.setCharacterSize(23);

    nameText.setFillColor(
        sf::Color(230, 200, 150)
    );

    nameText.setPosition(
        sf::Vector2f(
            marginX + 25,
            panelTop + 12
        )
    );

    window.draw(nameText);


    // Подготовка страниц текста
    const unsigned int textSize = 20;

    float textWidth =
        windowWidth - 2 * marginX - 50.f;

    std::string wrapped = wrapText(
        lines[currentLine].text,
        font,
        textSize,
        textWidth
    );

    std::stringstream stream(wrapped);

    std::vector<std::string> allLines;

    std::string line;

    while (std::getline(stream, line))
    {
        allLines.push_back(line);
    }

    if (allLines.empty())
    {
        allLines.push_back("");
    }


    // Количество строк на одной странице
    float lineHeight = 27.f;

    float availableHeight = boxHeight - 110.f;

    std::size_t maxLines = std::max(
        1,
        static_cast<int>(availableHeight / lineHeight)
    );


    currentPages.clear();

    for (std::size_t i = 0; i < allLines.size(); i += maxLines)
    {
        std::string page;

        std::size_t end = std::min(
            i + maxLines,
            allLines.size()
        );

        for (std::size_t j = i; j < end; j++)
        {
            if (!page.empty())
            {
                page += "\n";
            }

            page += allLines[j];
        }

        currentPages.push_back(page);
    }

    if (currentPage >= currentPages.size())
    {
        currentPage = 0;
    }


    // Основной текст
    sf::Text dialogueText(font);

    dialogueText.setString(
        sf::String::fromUtf8(
            currentPages[currentPage].begin(),
            currentPages[currentPage].end()
        )
    );

    dialogueText.setCharacterSize(textSize);

    dialogueText.setFillColor(sf::Color::White);

    dialogueText.setLineSpacing(1.25f);

    dialogueText.setPosition(
        sf::Vector2f(
            marginX + 25,
            panelTop + 58
        )
    );

    window.draw(dialogueText);


    // Подсказка
    sf::Text hintText(font);

    std::string hint =
        "SPACE / ENTER - далее";

    if (currentPages.size() > 1)
    {
        hint += "   Страница " +
            std::to_string(currentPage + 1) +
            "/" +
            std::to_string(currentPages.size());
    }

    hintText.setString(
        sf::String::fromUtf8(
            hint.begin(),
            hint.end()
        )
    );

    hintText.setCharacterSize(14);

    hintText.setFillColor(
        sf::Color(180, 180, 180)
    );

    hintText.setPosition(
        sf::Vector2f(
            windowWidth - 300,
            panelTop + boxHeight - 32
        )
    );

    window.draw(hintText);
}
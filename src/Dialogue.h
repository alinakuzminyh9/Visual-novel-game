#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

struct DialogueLine
{
    std::string characterName;
    std::string text;
    std::string backgroundPath;
};

class Dialogue
{
private:
    std::vector<DialogueLine> lines;

    std::size_t currentLine;

    // Страницы текущей реплики
    std::vector<std::string> currentPages;
    std::size_t currentPage;

    std::string wrapText(
        const std::string& text,
        const sf::Font& font,
        unsigned int characterSize,
        float maxWidth
    ) const;

public:
    Dialogue();

    void addLine(
        const std::string& characterName,
        const std::string& text,
        const std::string& backgroundPath = ""
    );

    const std::string& getCurrentBackgroundPath() const;

    void clear();
    void next();

    bool isFinished() const;

    std::size_t getCurrentLine() const;
    std::size_t getCurrentPage() const;

    void setCurrentLine(std::size_t line);
    void setCurrentPage(std::size_t page);

    const std::vector<DialogueLine>& getLines() const;

    void setLines(const std::vector<DialogueLine>& newLines);

    void draw(
        sf::RenderWindow& window,
        const sf::Font& font
    );
};

#endif
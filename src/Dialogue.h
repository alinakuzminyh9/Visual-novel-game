#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

struct DialogueLine
{
    std::string characterName;
    std::string text;
};

class Dialogue
{
private:

    std::vector<DialogueLine> lines;

    int currentLine;

    std::string wrapText(
        const std::string& text,
        int maxCharacters
    );

public:

    Dialogue();

    void addLine(
        const std::string& characterName,
        const std::string& text
    );

    void next();

    bool isFinished() const;

    void draw(
        sf::RenderWindow& window,
        const sf::Font& font
    );
};

#endif
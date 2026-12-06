#ifndef STORY_H
#define STORY_H

#include "Dialogue.h"

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Story
{
private:
    enum class ChoiceType
    {
        None,
        First,
        Forest,
        River
    };

    Dialogue dialogue;

    bool choosing;
    bool inMenu;
    bool hasSave;

    int selectedChoice;
    int endingNumber;
    int menuSelection;

    ChoiceType choiceType;

    std::vector<std::string> choices;

    void startChoice(ChoiceType type);
    void makeChoice();
    void finishDialogue();

    void loadBeginning();
    void loadForestPath();
    void loadForestEnding(bool lookBack);
    void loadRiverPath();
    void loadRiverRescue();
    void loadRiverDeath();

    void startNewGame();
    bool loadSave();
    void saveProgress();
    void returnToMenu();

public:
    Story();

    Dialogue& getDialogue();

    void handleKey(sf::Keyboard::Key key);

    void draw(
        sf::RenderWindow& window,
        const sf::Font& font
    );
};

#endif
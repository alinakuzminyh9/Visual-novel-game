#include "Story.h"

#include <SFML/Graphics.hpp>

#include <string>
#include <system_error>
#include <fstream>
#include <iomanip>
#include <cstdio>
#include <limits>
#include <filesystem>
#include <cstdlib>
#include <iostream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

// Определение расположения файла сохранения
std::filesystem::path getSaveFilePath()
{
    std::filesystem::path directory;

#ifdef _WIN32
    const char* appData = std::getenv("APPDATA");

    if (appData != nullptr)
        directory = appData;
    else
        directory = std::filesystem::current_path();

    directory /= "VisualNovel";

#else
    const char* home = std::getenv("HOME");

    if (home != nullptr)
        directory = std::filesystem::path(home) / ".local" / "share" / "VisualNovel";
    else
        directory = std::filesystem::current_path() / "VisualNovel";
#endif

    std::filesystem::create_directories(directory);

    return directory / "save.txt";
}

// Преобразование UTF-8 в строку SFML
sf::String convertText(const std::string& text)
{
    return sf::String::fromUtf8(
        text.begin(),
        text.end()
    );
}


// Конструктор
Story::Story()
{
    choosing = false;
    inMenu = true;
    hasSave = false;

    selectedChoice = 0;
    endingNumber = 0;
    menuSelection = 0;

    choiceType = ChoiceType::None;

    loadBeginning();

    // Проверяем наличие сохранения
    hasSave = loadSave();

    // После загрузки всё равно показываем главное меню
    inMenu = true;
}


// Получение диалогов
Dialogue& Story::getDialogue()
{
    return dialogue;
}


// Начало новой игры
void Story::startNewGame()
{
    dialogue.clear();

    choosing = false;
    selectedChoice = 0;
    endingNumber = 0;

    choiceType = ChoiceType::None;
    choices.clear();

    loadBeginning();

    inMenu = false;

    saveProgress();
    hasSave = true;
}


// Возвращение в главное меню
void Story::returnToMenu()
{
    inMenu = true;
    menuSelection = 0;

    saveProgress();
    hasSave = true;
}


// Загрузка сохранения
bool Story::loadSave()
{
    std::ifstream file(getSaveFilePath());

    if (!file.is_open())
        return false;

    std::string signature;
    int version;

    if (!(file >> signature >> version))
        return false;

    if (signature != "VN_SAVE" || version != 2)
        return false;

    std::size_t savedLine;
    std::size_t savedPage;

    int savedChoosing;
    int savedSelectedChoice;
    int savedEndingNumber;
    int savedChoiceType;

    std::size_t lineCount;

    if (!(file
        >> savedLine
        >> savedPage
        >> savedChoosing
        >> savedSelectedChoice
        >> savedEndingNumber
        >> savedChoiceType
        >> lineCount))
    {
        return false;
    }

    if (lineCount > 10000 ||
        savedChoosing < 0 ||
        savedChoosing > 1 ||
        savedSelectedChoice < 0 ||
        savedSelectedChoice > 1 ||
        savedEndingNumber < 0 ||
        savedEndingNumber > 3 ||
        savedChoiceType < 0 ||
        savedChoiceType > 3)
    {
        return false;
    }

    std::vector<DialogueLine> savedLines;

    for (std::size_t i = 0; i < lineCount; i++)
    {
        DialogueLine line;

        if (!(file
            >> std::quoted(line.characterName)
            >> std::quoted(line.text)
            >> std::quoted(line.backgroundPath)))
        {
            return false;
        }

        savedLines.push_back(line);
    }

    std::size_t choiceCount;

    if (!(file >> choiceCount) || choiceCount > 100)
        return false;

    std::vector<std::string> savedChoices;

    for (std::size_t i = 0; i < choiceCount; i++)
    {
        std::string choice;

        if (!(file >> std::quoted(choice)))
            return false;

        savedChoices.push_back(choice);
    }

    if (savedLine > lineCount)
        return false;

    // Восстанавливаем состояние игры
    dialogue.setLines(savedLines);
    dialogue.setCurrentLine(savedLine);
    dialogue.setCurrentPage(savedPage);

    choosing = savedChoosing != 0;
    selectedChoice = savedSelectedChoice;
    endingNumber = savedEndingNumber;

    choiceType = static_cast<ChoiceType>(savedChoiceType);

    choices = savedChoices;

    // Восстанавливаем фоновое изображение
    currentBackgroundPath.clear();
    backgroundLoaded = false;

    const std::string& backgroundPath =
        dialogue.getCurrentBackgroundPath();

    if (!backgroundPath.empty())
        loadBackground(backgroundPath);

    return true;
}


// Сохранение прогресса
void Story::saveProgress()
{
    std::filesystem::path savePath = getSaveFilePath();
    std::filesystem::path tempPath = savePath;
    tempPath += ".tmp";

    std::ofstream file(tempPath, std::ios::trunc);

    if (!file.is_open())
        return;

    file << "VN_SAVE 2\n";

    file
        << dialogue.getCurrentLine() << " "
        << dialogue.getCurrentPage() << " "
        << static_cast<int>(choosing) << " "
        << selectedChoice << " "
        << endingNumber << " "
        << static_cast<int>(choiceType) << " "
        << dialogue.getLines().size()
        << "\n";

    for (const auto& line : dialogue.getLines())
    {
        file
            << std::quoted(line.characterName) << " "
            << std::quoted(line.text) << " "
            << std::quoted(line.backgroundPath)
            << "\n";
    }

    file << choices.size() << "\n";

    for (const auto& choice : choices)
    {
        file << std::quoted(choice) << "\n";
    }

    file.close();

    if (!file)
        return;

#ifdef _WIN32

    if (!MoveFileExW(
        tempPath.c_str(),
        savePath.c_str(),
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        std::error_code error;
        std::filesystem::remove(tempPath, error);
    }

#else

    std::error_code error;
    std::filesystem::rename(tempPath, savePath, error);

    if (error)
    {
        std::filesystem::remove(tempPath, error);
    }

#endif
}


// Начало игры
void Story::loadBeginning()
{
    dialogue.clear();

    choosing = false;
    endingNumber = 0;

    dialogue.addLine(
        "...",
        "Мужчина шел вечером с работы по пустынной улице.", "assets/images/scene_01.png"
    );

    dialogue.addLine(
        "...",
        "На повороте он встречает трех агрессивно настроенных мужчин. Они, заметив его, спросили, кто самый лучший политик.", "assets/images/scene_02.png"
    );

    dialogue.addLine(
        "...",
        "Ответ Людовик 14 им не понравился."
    );

    dialogue.addLine(
        "...",
        "Мужчина быстро бежит по заснеженному лесу, вдалеке слышаться крики. Кажется он от кого-то убегает.", "assets/images/scene_03.png"
    );

    dialogue.addLine(
        "Мужчина",
        "Если бы я просто промолчал, спокойно бы шел домой. Кажется, мне не обязательно было делиться своим мнением."
    );

    dialogue.addLine(
        "...",
        "Начинает идти снег, голоса приближаются.", "assets/images/scene_04.jpg"
    );

    dialogue.addLine(
        "...",
        "Мужчина выбегает к реке. Дальше дороги нет, только лес"
    );

    dialogue.addLine(
        "...",
        "От вашего выбора зависит судьба героя. Прежде чем принять решение, подумайте, какими могут быть последствия."
    );

    dialogue.addLine(
        "Мужчина",
        "Лёд на реке давно застыл и выглядит толстым, но бежать через неё всё равно страшно. Можно попробовать лесом: там я спокойно спрячусь. Но через большие сугробы будет тяжело идти, не догонят ли меня?"
    );
}


// Создание выбора
void Story::startChoice(ChoiceType type)
{
    choosing = true;

    selectedChoice = 0;

    choiceType = type;

    choices.clear();

    if (type == ChoiceType::First)
    {
        choices.push_back("Бежать через реку");
        choices.push_back("Бежать через лес");
    }

    else if (type == ChoiceType::Forest)
    {
        choices.push_back("Обернуться");
        choices.push_back("Не оборачиваться, продолжать бежать");
    }

    else if (type == ChoiceType::River)
    {
        choices.push_back(
            "Развернуться в другую сторону и аккуратно выползать вперед."
        );

        choices.push_back(
            "Оттолкнуться руками, чтобы вытащить ногу из-подо льда."
        );
    }
}


// Обработка клавиш
void Story::handleKey(sf::Keyboard::Key key)
{
    // Главное меню
    if (inMenu)
    {
        if (key == sf::Keyboard::Key::Up ||
            key == sf::Keyboard::Key::Left)
        {
            menuSelection = 0;
        }
        else if (key == sf::Keyboard::Key::Down ||
                 key == sf::Keyboard::Key::Right)
        {
            menuSelection = 1;
        }
        else if (key == sf::Keyboard::Key::Enter ||
                 key == sf::Keyboard::Key::Space)
        {
            if (menuSelection == 0)
            {
                startNewGame();
            }
            else if (menuSelection == 1 && hasSave)
            {
                inMenu = false;
            }
        }

        return;
    }


    // Если игрок достиг концовки
    if (endingNumber != 0 && dialogue.isFinished())
    {
        if (key == sf::Keyboard::Key::Enter ||
            key == sf::Keyboard::Key::Space)
        {
            returnToMenu();
        }

        return;
    }


    // Обработка выбора
    if (choosing)
    {
        if (key == sf::Keyboard::Key::Up ||
            key == sf::Keyboard::Key::Left)
        {
            selectedChoice = 0;
        }
        else if (key == sf::Keyboard::Key::Down ||
                 key == sf::Keyboard::Key::Right)
        {
            selectedChoice = 1;
        }
        else if (key == sf::Keyboard::Key::Enter ||
                 key == sf::Keyboard::Key::Space)
        {
            makeChoice();
        }

        saveProgress();

        return;
    }


    // Перелистывание диалога
    if (key == sf::Keyboard::Key::Space ||
        key == sf::Keyboard::Key::Enter)
    {
        if (!dialogue.isFinished())
        {
            dialogue.next();
        }

        if (dialogue.isFinished())
        {
            finishDialogue();
        }

        saveProgress();
    }
}


// Проверка завершения реплик
void Story::finishDialogue()
{
    if (endingNumber != 0)
    {
        return;
    }

    if (choiceType == ChoiceType::None)
    {
        startChoice(ChoiceType::First);
    }
    else if (choiceType == ChoiceType::Forest)
    {
        startChoice(ChoiceType::Forest);
    }
    else if (choiceType == ChoiceType::River)
    {
        startChoice(ChoiceType::River);
    }
}


// Обработка выбранного варианта
void Story::makeChoice()
{
    choosing = false;

    if (choiceType == ChoiceType::First)
    {
        if (selectedChoice == 0)
        {
            loadRiverPath();
        }
        else
        {
            loadForestPath();
        }
    }

    else if (choiceType == ChoiceType::Forest)
    {
        if (selectedChoice == 0)
        {
            loadForestEnding(true);
        }
        else
        {
            loadForestEnding(false);
        }
    }

    else if (choiceType == ChoiceType::River)
    {
        if (selectedChoice == 0)
        {
            loadRiverDeath();
        }
        else
        {
            loadRiverRescue();
        }
    }
}


// ЛЕСНАЯ ВЕТКА
void Story::loadForestPath()
{
    dialogue.clear();

    dialogue.addLine(
        "...",
        "Мужчина резко оборачивается - на углу виднеются три мужских силуета и они напрявляются точно в его сторону. Он моментально начинает двигаться в сторону леса. Как и ожидалось: снег сильно заструдняет передвижение, но на первых порах адреналин помогает преодолеть сильное сопротивление.", "assets/images/scene_les_01.jpg"
    );

    dialogue.addLine(
        "...",
        "Спустя пару минут начинают неметь голени от снега, вся ткань до колена промокла. Рыхлые сугробы легко проминаются под весом мужчины, но продолжать бежать по ним становится тяжелее.", "assets/images/scene_les_01.jpg"
    );

    dialogue.addLine(
        "...",
        "Наконец он видит что-то, что может его укрыть. Вдалеке виднеются три поваленных ели. Увидят ли его преследователи?", "assets/images/scene_les_01.jpg"
    );

    choiceType = ChoiceType::Forest;
}


// Лесная концовка
void Story::loadForestEnding(bool lookBack)
{
    dialogue.clear();

    if (lookBack)
    {
        dialogue.addLine(
            "...",
            "Мужчина решает обернуться. Голова гудит, дыхание почти сорвано, кажестя ему всё еще мерещатся собственные шаги по снегу, либо же это идут они. Лучше не тратить сейчас время на выяснения.", "assets/images/scene_les_01.jpg"
        );
    }
    else
    {
        dialogue.addLine(
            "...",
            "Лучше не тратить сейчас время на выяснения."
        );
    }

    dialogue.addLine(
        "...",
        "Он вновь движется в сторону укрытия. Вокруг множество поваленных единичных елей, но эти три очень удачно встретились ему сейчас."
    );

    dialogue.addLine(
        "...",
        "Наконец, мужчина приваливается спиной к самой нижней ели и выдыхает.", "assets/images/scene_les_02.jpg"
    );

    dialogue.addLine(
        "...",
        "Вдруг его резко хватают за ворот куртки и тянут наверх."
    );

    dialogue.addLine(
        "...",
        "Кажется, его всё-таки нашли."
    );

    endingNumber = 1;
    choiceType = ChoiceType::None;
}


// РЕЧНАЯ ВЕТКА
void Story::loadRiverPath()
{
    dialogue.clear();

    dialogue.addLine(
        "...",
        "Мужчина резко оборачивается - на углу виднеются три мужских силуета и они напрявляются точно в его сторону. Он понимает, что пересекать реку его преследователи точно не станут. Мужчина начинает сбегать вниз к берегу, его ботинки цепляют небольшие голые кустарнички, снег попадает на голени.", "assets/images/scene_04.jpg"
    );

    dialogue.addLine(
        "...",
        "Около самого льда он останавливается. Вроде бы он выглядит прочным, тем более зима длится уже 2 месяца, должен был сформироваться толстый промерзший слой. Медлить нет времени, мужчина аккуратно ступает по ледяной поверхности, переходя на быстрый шаг.", "assets/images/scene01_reka.jpg"
    );

    dialogue.addLine(
        "...",
        "Начинается метель."
    );

    dialogue.addLine(
        "Мужчина",
        "Идти ещё примерно минут 10, я не имею право провалиться под лёд, когда так удачно сбежал. Надо аккуратно пересечь середину реки, а дальше можно не беспокоиться."
    );

    dialogue.addLine(
        "...",
        "Мужчина накидывает на себя капюшон и прячет лицо за воротником, грубый ветер и снег режут лицо, затрудняя возможность видеть. Осталось еще немного и он пересечет середину реки."
    );

    dialogue.addLine(
        "...",
        "Внезапно его нога проваливается вниз. Паника вытесняет все мысли, он машинально старается оставить на поверхности как можно больше своего тела. Под его правой рукой начинает трещать лёд.", "assets/images/scene_02_reka.jpg"
    );

    choiceType = ChoiceType::River;
}


// РЕЧНАЯ КОНЦОВКА № 2 — СПАСЕНИЕ
void Story::loadRiverRescue()
{
    dialogue.clear();

    dialogue.addLine(
        "...",
        "Поверхность под мужчиной разламывается, он полностью погружается под воду.", "assets/images/scene03_reka_good.jpg"
    );

    dialogue.addLine(
        "...",
        "Но ему повезло, преследователи видели, что случилось, и подоспели на помощь. Вы выживите."
    );

    endingNumber = 2;
    choiceType = ChoiceType::None;
}


// РЕЧНАЯ КОНЦОВКА № 3 — СМЕРТЬ
void Story::loadRiverDeath()
{
    dialogue.clear();

    dialogue.addLine(
        "...",
        "Вторая нога мужчины соскальзывает в воду, всё его сознание сконцентрировалось только на мысли о том, чтобы выжить. Он медленно продвигается вперед, вытскивая конечности на сушу. Уроки ОБЖ учили, что самое главное занять как можно большую площадь и ползти в безопасное направление. Сзади опасно, поэтому ему остается двигаться в изначальном направлении.", "assets/images/scene_02_reka.jpg"
    );

    dialogue.addLine(
        "...",
        "Наконец он достигает противоположного берега. Кажется прошла вечность с тех пор, как он спасся. Весь предыдущий день кажется сном. Он уже и забыл, что за ним гнались. К ногам возвращается чувствительность, но ненадолго: они начинают онемевать от холода. Ладоней он не чувствует по тем же причинам. Он поднимается на ноги и бредёт к лесу.", "assets/images/scene_03_reka_bad.jpg"
    );

    dialogue.addLine(
        "Мужчина",
        "Мне срочно нужно в теплое место, через лес я доберусь до жилого поселка, а оттуда позвоню другу, чтобы он меня забрал. Сейчас главное быстро добраться до людей. Кажется здесь была небольшая тропинка."
    );

    dialogue.addLine(
        "...",
        "Мужчина осматривает чащу и замечает небольшую дорожку, ведущую вглубь. Кажется сюда ходят не так часто."
    );

    dialogue.addLine(
        "...",
        "Чтобы хоть как-то согреть руки, он кладёт их под шапку. Ледяной ветер и снег моментально достигают его ушей. Главное продержаться еще двадцать минут и он будет в тепле. Тропинка всё хуже проглядывается на снегу, возможно он уже сошел с неё и бредёт в неизвестном направлении.", "assets/images/scene04_reka_bad.png"
    );

    dialogue.addLine(
        "...",
        "Внезапно он чувствует, как летит вниз. Из-за метели он не заметил глубокий овраг и оступился. Он приземляется на свою ногу, она изгибается в другую сторону. Мужчина кричит от боли. Кажется, это конец.", "assets/images/scene05_reka_bad.png"
    );

    dialogue.addLine(
        "...",
        "Возможно вы сделали что-то не так?"
    );

    endingNumber = 3;
    choiceType = ChoiceType::None;
}


// ОТОБРАЖЕНИЕ ИГРЫ
void Story::draw(
    sf::RenderWindow& window,
    const sf::Font& font
)
{
    // Загрузка фона
    if (inMenu)
    {
        loadBackground("assets/images/menu.jpg");
    }
    else
    {
        const std::string& path =
            dialogue.getCurrentBackgroundPath();

        if (!path.empty())
            loadBackground(path);
    }

    // Отображение фона
    drawBackground(window);
    float windowWidth =
        static_cast<float>(window.getSize().x);

    float windowHeight =
        static_cast<float>(window.getSize().y);


    // ГЛАВНОЕ МЕНЮ
    if (inMenu)
    {
        sf::Text title(font);

        title.setString(convertText("ГЛАВНОЕ МЕНЮ"));
        title.setCharacterSize(42);
        title.setFillColor(sf::Color::White);

        title.setOrigin(
            sf::Vector2f(
                title.getLocalBounds().size.x / 2.f,
                title.getLocalBounds().size.y / 2.f
            )
        );

        title.setPosition(
            sf::Vector2f(
                windowWidth / 2.f,
                windowHeight * 0.30f
            )
        );

        window.draw(title);


        std::vector<std::string> menuItems =
        {
            "Новая игра",
            "Продолжить"
        };

        for (std::size_t i = 0; i < menuItems.size(); i++)
        {
            sf::Text item(font);

            item.setString(convertText(menuItems[i]));
            item.setCharacterSize(30);

            if (static_cast<int>(i) == menuSelection)
            {
                item.setFillColor(sf::Color(255, 215, 100));
            }
            else if (i == 1 && !hasSave)
            {
                item.setFillColor(sf::Color(100, 100, 100));
            }
            else
            {
                item.setFillColor(sf::Color::White);
            }

            item.setOrigin(
                sf::Vector2f(
                    item.getLocalBounds().size.x / 2.f,
                    item.getLocalBounds().size.y / 2.f
                )
            );

            item.setPosition(
                sf::Vector2f(
                    windowWidth / 2.f,
                    windowHeight * 0.48f + i * 65.f
                )
            );

            window.draw(item);
        }


        sf::Text hint(font);

        hint.setString(
            convertText("СТРЕЛКИ - выбор     ENTER - подтвердить")
        );

        hint.setCharacterSize(16);
        hint.setFillColor(sf::Color(180, 180, 180));

        hint.setOrigin(
            sf::Vector2f(
                hint.getLocalBounds().size.x / 2.f,
                hint.getLocalBounds().size.y / 2.f
            )
        );

        hint.setPosition(
            sf::Vector2f(
                windowWidth / 2.f,
                windowHeight * 0.85f
            )
        );

        window.draw(hint);

        return;
    }


    // ОТОБРАЖЕНИЕ КОНЦОВКИ
    if (dialogue.isFinished() && !choosing)
    {
        if (endingNumber != 0)
        {
            // Выбор изображения для концовки
            if (endingNumber == 1)
            {
                loadBackground("assets/images/theEnd_les.jpg");
            }
            else if (endingNumber == 2)
            {
                loadBackground("assets/images/theEnd_reka_good.jpg");
            }
            else if (endingNumber == 3)
            {
                loadBackground("assets/images/theEnd_reka_bad.jpg");
            }

            sf::Text endingText(font);

            std::string text =
                "КОНЦОВКА №" + std::to_string(endingNumber);

            endingText.setString(convertText(text));
            endingText.setCharacterSize(42);
            endingText.setFillColor(sf::Color::White);

            endingText.setOrigin(
                sf::Vector2f(
                    endingText.getLocalBounds().size.x / 2.f,
                    endingText.getLocalBounds().size.y / 2.f
                )
            );

            endingText.setPosition(
                sf::Vector2f(
                    windowWidth / 2.f,
                    windowHeight / 2.f
                )
            );

            window.draw(endingText);

            sf::Text hint(font);

            hint.setString(
                convertText("ENTER - вернуться в главное меню")
            );

            hint.setCharacterSize(16);
            hint.setFillColor(sf::Color(180, 180, 180));

            hint.setOrigin(
                sf::Vector2f(
                    hint.getLocalBounds().size.x / 2.f,
                    hint.getLocalBounds().size.y / 2.f
                )
            );

            hint.setPosition(
                sf::Vector2f(
                    windowWidth / 2.f,
                    windowHeight * 0.75f
                )
            );

            window.draw(hint);
        }
        else
        {
            dialogue.draw(window, font);
        }

        return;
    }

    // ОБЫЧНЫЙ ДИАЛОГ
    if (!choosing)
    {
        dialogue.draw(window, font);
        return;
    }


    float boxHeight = windowHeight * 0.30f;

    float marginX = windowWidth * 0.025f;
    float marginY = windowHeight * 0.025f;


    // Диалоговая панель
    sf::RectangleShape dialogBox(
        sf::Vector2f(
            windowWidth - 2 * marginX,
            boxHeight
        )
    );

    dialogBox.setPosition(
        sf::Vector2f(
            marginX,
            windowHeight - boxHeight - marginY
        )
    );

    dialogBox.setFillColor(
        sf::Color(10, 10, 15, 230)
    );

    dialogBox.setOutlineThickness(2.f);

    dialogBox.setOutlineColor(
        sf::Color(200, 200, 200)
    );

    window.draw(dialogBox);


    // Заголовок выбора
    sf::Text title(font);

    title.setString(convertText("Сделайте выбор"));
    title.setCharacterSize(25);
    title.setFillColor(sf::Color::White);

    title.setPosition(
        sf::Vector2f(
            marginX + 25,
            windowHeight - boxHeight + 20
        )
    );

    window.draw(title);


    // Варианты
    for (std::size_t i = 0; i < choices.size(); i++)
    {
        sf::Text choiceText(font);

        choiceText.setString(convertText(choices[i]));
        choiceText.setCharacterSize(21);

        if (static_cast<int>(i) == selectedChoice)
        {
            choiceText.setFillColor(
                sf::Color(255, 215, 100)
            );
        }
        else
        {
            choiceText.setFillColor(sf::Color::White);
        }

        choiceText.setPosition(
            sf::Vector2f(
                marginX + 45,
                windowHeight - boxHeight + 75 + i * 45
            )
        );

        window.draw(choiceText);
    }


    // Подсказка
    sf::Text hint(font);

    hint.setString(
        convertText("ARROWS - выбор     ENTER - подтвердить")
    );

    hint.setCharacterSize(14);
    hint.setFillColor(sf::Color(180, 180, 180));

    hint.setPosition(
        sf::Vector2f(
            windowWidth - 390,
            windowHeight - marginY - 30
        )
    );

    window.draw(hint);
}

void Story::loadBackground(const std::string& path)
{
    if (path.empty() || path == currentBackgroundPath)
        return;

    if (backgroundTexture.loadFromFile(path))
    {
        currentBackgroundPath = path;
        backgroundLoaded = true;
    }
    else
    {
        std::cerr << "Не удалось загрузить фон: "
                  << path << std::endl;
    }
}


void Story::drawBackground(sf::RenderWindow& window)
{
    if (!backgroundLoaded)
        return;

    sf::Sprite background(backgroundTexture);

    sf::Vector2u textureSize = backgroundTexture.getSize();
    sf::Vector2u windowSize = window.getSize();

    background.setScale(
        sf::Vector2f(
            static_cast<float>(windowSize.x) / textureSize.x,
            static_cast<float>(windowSize.y) / textureSize.y
        )
    );

    window.draw(background);
}

#ifndef MUSICMANAGER_H
#define MUSICMANAGER_H

#include <SFML/Audio.hpp>
#include <string>

class MusicManager
{
private:
    sf::Music music;
    std::string currentTrack;

public:
    MusicManager();

    bool playMusic(const std::string& filename);
    void stopMusic();
    void setVolume(float volume);
};

#endif

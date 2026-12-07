
#include "MusicManager.h"

MusicManager::MusicManager() = default;

bool MusicManager::playMusic(const std::string& filename)
{
    if (currentTrack == filename &&
        music.getStatus() == sf::SoundSource::Status::Playing)
    {
        return true;
    }

    if (!music.openFromFile(filename))
    {
        return false;
    }

    currentTrack = filename;

    music.setLooping(true);
    music.play();

    return true;
}

void MusicManager::stopMusic()
{
    music.stop();
    currentTrack.clear();
}

void MusicManager::setVolume(float volume)
{
    music.setVolume(volume);
}

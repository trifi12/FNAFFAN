#include "AudioManager.h"

#include <iostream>

namespace fnaf {

bool AudioManager::loadAll(const std::string& audioDir) {
    const std::array<std::string, 8> soundNames = {
        "cam_switch",
        "door_slam",
        "light_buzz",
        "footsteps",
        "clank_kitchen",
        "power_down",
        "jumpscare",
        "win_chime"
    };

    bool ok = true;
    for (const auto& name : soundNames) {
        sf::SoundBuffer buf;
        std::string path = audioDir + "/" + name + ".wav";
        if (buf.loadFromFile(path)) {
            buffers_[name] = std::move(buf);
        } else {
            std::cerr << "[AudioManager] Warning: failed to load " << path << '\n';
            ok = false;
        }
    }

    std::string ambientPath = audioDir + "/ambient_hum.wav";
    if (ambientMusic_.openFromFile(ambientPath)) {
        ambientMusic_.setLoop(true);
        ambientMusic_.setVolume(32.f);
        ambientLoaded_ = true;
    } else {
        std::cerr << "[AudioManager] Warning: failed to load " << ambientPath << '\n';
        ok = false;
    }
    return ok;
}

void AudioManager::playSound(const std::string& id, float volume, float pitch) {
    if (muted_) return;
    auto it = buffers_.find(id);
    if (it == buffers_.end()) return;

    for (auto& snd : soundPool_) {
        if (snd.getStatus() != sf::Sound::Playing) {
            snd.setBuffer(it->second);
            snd.setVolume(volume);
            snd.setPitch(pitch);
            snd.play();
            return;
        }
    }
    soundPool_[0].setBuffer(it->second);
    soundPool_[0].setVolume(volume);
    soundPool_[0].setPitch(pitch);
    soundPool_[0].play();
}

void AudioManager::startAmbient() {
    if (ambientLoaded_ && !muted_ && ambientMusic_.getStatus() != sf::Music::Playing) {
        ambientMusic_.play();
    }
}

void AudioManager::stopAmbient() {
    if (ambientLoaded_ && ambientMusic_.getStatus() == sf::Music::Playing) {
        ambientMusic_.stop();
    }
}

void AudioManager::setMuted(bool muted) {
    muted_ = muted;
    if (muted_) {
        stopAmbient();
        for (auto& snd : soundPool_) {
            snd.stop();
        }
    } else {
        startAmbient();
    }
}

} // namespace fnaf

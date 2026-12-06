#include "AudioManager.h"

#include <array>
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
        ambientMusic_.setLooping(true);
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

    activeSounds_.remove_if([](const sf::Sound& s) {
        return s.getStatus() == sf::Sound::Status::Stopped;
    });

    if (activeSounds_.size() >= 16) {
        activeSounds_.pop_front();
    }

    activeSounds_.emplace_back(it->second);
    sf::Sound& snd = activeSounds_.back();
    snd.setVolume(volume);
    snd.setPitch(pitch);
    snd.play();
}

void AudioManager::startAmbient() {
    if (ambientLoaded_ && !muted_ && ambientMusic_.getStatus() != sf::Sound::Status::Playing) {
        ambientMusic_.play();
    }
}

void AudioManager::stopAmbient() {
    if (ambientLoaded_ && ambientMusic_.getStatus() == sf::Sound::Status::Playing) {
        ambientMusic_.stop();
    }
}

void AudioManager::setMuted(bool muted) {
    muted_ = muted;
    if (muted_) {
        stopAmbient();
        for (auto& snd : activeSounds_) {
            snd.stop();
        }
        activeSounds_.clear();
    } else {
        startAmbient();
    }
}

} // namespace fnaf

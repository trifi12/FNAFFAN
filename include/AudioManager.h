#pragma once

#include <SFML/Audio.hpp>
#include <array>
#include <string>
#include <unordered_map>

namespace fnaf {

class AudioManager {
public:
    AudioManager() = default;
    ~AudioManager() = default;

    bool loadAll(const std::string& audioDir);
    void playSound(const std::string& id, float volume = 85.0f, float pitch = 1.0f);
    void startAmbient();
    void stopAmbient();
    void setMuted(bool muted);
    bool isMuted() const { return muted_; }

private:
    std::unordered_map<std::string, sf::SoundBuffer> buffers_;
    std::array<sf::Sound, 12> soundPool_;
    sf::Music ambientMusic_;
    bool ambientLoaded_ = false;
    bool muted_ = false;
};

} // namespace fnaf

#include "Player.h"

#include <algorithm>
#include <fstream>

namespace fnaf {

void Player::loadProgress(const std::string& savePath) {
    std::ifstream in(savePath);
    if (in.is_open()) {
        int val = 1;
        if (in >> val) {
            highestUnlockedNight_ = std::clamp(val, 1, 5);
        }
    }
}

void Player::saveProgress(const std::string& savePath) const {
    std::ofstream out(savePath);
    if (out.is_open()) {
        out << highestUnlockedNight_ << '\n';
    }
}

void Player::startNight(int night) {
    currentNight_ = std::clamp(night, 1, 5);
    hourFloat_ = 0.0f;
}

void Player::advanceClock(float dt) {
    hourFloat_ += dt / kSecondsPerInGameHour;
    if (hourFloat_ > 6.0f) {
        hourFloat_ = 6.0f;
    }
}

int Player::getDisplayHour() const {
    int h = static_cast<int>(hourFloat_);
    return (h == 0) ? 12 : h;
}

void Player::unlockNextNight() {
    if (currentNight_ >= highestUnlockedNight_ && highestUnlockedNight_ < 5) {
        highestUnlockedNight_ = currentNight_ + 1;
        saveProgress();
    }
}

} // namespace fnaf

#pragma once

#include <string>

namespace fnaf {

class Player {
public:
    Player() = default;

    void loadProgress(const std::string& savePath = "savegame.dat");
    void saveProgress(const std::string& savePath = "savegame.dat") const;

    void startNight(int night);
    void advanceClock(float dt);

    int getCurrentNight() const { return currentNight_; }
    int getHighestUnlockedNight() const { return highestUnlockedNight_; }
    void unlockNextNight();

    float getHourFloat() const { return hourFloat_; }
    int getDisplayHour() const;
    bool isNightComplete() const { return hourFloat_ >= 6.0f; }

private:
    static constexpr float kSecondsPerInGameHour = 45.0f;
    int currentNight_ = 1;
    int highestUnlockedNight_ = 1;
    float hourFloat_ = 0.0f;
};

} // namespace fnaf

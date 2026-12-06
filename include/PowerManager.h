#pragma once

namespace fnaf {

class PowerManager {
public:
    PowerManager() = default;

    void reset();
    void update(float dt, bool leftDoor, bool rightDoor, bool leftLight, bool rightLight, bool cameraOpen);

    float getPower() const { return power_; }
    int getUsageLevel() const { return usageLevel_; }
    bool isBlackout() const { return blackout_; }

private:
    float power_ = 100.0f;
    int usageLevel_ = 1;
    bool blackout_ = false;
};

} // namespace fnaf

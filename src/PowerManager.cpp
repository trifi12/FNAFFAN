#include "PowerManager.h"

#include <algorithm>

namespace fnaf {

void PowerManager::reset() {
    power_ = 100.0f;
    usageLevel_ = 1;
    blackout_ = false;
}

void PowerManager::update(float dt,
                          bool leftDoor,
                          bool rightDoor,
                          bool leftLight,
                          bool rightLight,
                          bool cameraOpen) {
    if (blackout_) {
        usageLevel_ = 0;
        return;
    }

    int usage = 1; // Base building systems
    if (leftDoor) ++usage;
    if (rightDoor) ++usage;
    if (leftLight) ++usage;
    if (rightLight) ++usage;
    if (cameraOpen) ++usage;
    usageLevel_ = std::min(5, usage);

    // Base drain ~0.16%/sec; each active system adds extra drain
    float drainPerSec = 0.16f;
    float doorDrain = 0.0f;
    if (leftDoor) doorDrain += 0.32f;
    if (rightDoor) doorDrain += 0.32f;
    // Closing both doors simultaneously incurs a significant overload penalty
    if (leftDoor && rightDoor) {
        doorDrain *= 1.6f;
    }

    drainPerSec += doorDrain;
    if (leftLight) drainPerSec += 0.24f;
    if (rightLight) drainPerSec += 0.24f;
    if (cameraOpen) drainPerSec += 0.28f;

    power_ = std::max(0.0f, power_ - drainPerSec * dt);
    if (power_ <= 0.0f) {
        power_ = 0.0f;
        blackout_ = true;
        usageLevel_ = 0;
    }
}

} // namespace fnaf

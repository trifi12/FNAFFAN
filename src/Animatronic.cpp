#include "Animatronic.h"

#include <algorithm>
#include <utility>

namespace fnaf {

Animatronic::Animatronic(AnimatronicId id,
                         std::string name,
                         DoorSide targetSide,
                         std::vector<CameraId> route,
                         float baseInterval)
    : id_(id),
      name_(std::move(name)),
      targetSide_(targetSide),
      route_(std::move(route)),
      baseInterval_(baseInterval) {}

bool Animatronic::loadTexture(const std::string& texturePath) {
    textureLoaded_ = texture_.loadFromFile(texturePath);
    return textureLoaded_;
}

int Animatronic::computeNightAggression(int night) const {
    int base = 2;
    switch (id_) {
        case AnimatronicId::Volt:  base = 3 + night * 3; break;
        case AnimatronicId::Rusty: base = 2 + night * 3; break;
        case AnimatronicId::Echo:  base = 1 + night * 3; break;
        case AnimatronicId::Clank: base = 2 + night * 2; break;
    }
    return std::clamp(base, 1, 20);
}

void Animatronic::reset(int night) {
    routeIndex_ = 0;
    state_ = AIState::Idle;
    aggression_ = computeNightAggression(night);
    decisionTimer_ = baseInterval_;
    doorWaitTimer_ = 0.0f;
    pirateCharge_ = 0.0f;
}

AnimatronicUpdateResult Animatronic::update(float dt,
                                            int night,
                                            bool leftDoorClosed,
                                            bool rightDoorClosed,
                                            bool cameraOpen,
                                            CameraId watchedCam,
                                            std::mt19937& rng) {
    AnimatronicUpdateResult result;
    aggression_ = computeNightAggression(night);

    const bool doorClosed = (targetSide_ == DoorSide::Left) ? leftDoorClosed : rightDoorClosed;

    // Echo (Pirate Cove) special watching mechanic
    if (id_ == AnimatronicId::Echo && state_ == AIState::Idle) {
        bool beingWatched = cameraOpen && (watchedCam == CameraId::PirateCove);
        if (beingWatched) {
            pirateCharge_ = std::max(0.0f, pirateCharge_ - dt * 1.4f);
            state_ = AIState::Watching;
        } else {
            pirateCharge_ += dt * (0.35f + night * 0.14f);
            if (pirateCharge_ >= 12.0f) {
                pirateCharge_ = 0.0f;
                state_ = AIState::Moving;
                routeIndex_ = std::min(routeIndex_ + 1, route_.size() - 1);
                result.moved = true;
            }
        }
    }

    // Handle Approaching (standing right outside the office door)
    if (state_ == AIState::Approaching) {
        doorWaitTimer_ -= dt;
        if (doorWaitTimer_ <= 0.0f) {
            if (doorClosed) {
                state_ = AIState::Retreating;
                routeIndex_ = (route_.size() > 1) ? 1 : 0;
                decisionTimer_ = baseInterval_;
                result.moved = true;
            } else {
                state_ = AIState::Attacking;
                result.triggeredJumpscare = true;
            }
        }
        return result;
    }

    if (state_ == AIState::Retreating) {
        state_ = AIState::Idle;
        return result;
    }

    decisionTimer_ -= dt;
    if (decisionTimer_ > 0.0f) {
        return result;
    }
    decisionTimer_ = baseInterval_;

    std::uniform_int_distribution<int> rollDist(1, 20);
    int roll = rollDist(rng);
    if (roll > aggression_) {
        if (state_ == AIState::Watching) {
            state_ = AIState::Idle;
        }
        return result;
    }

    // Advance along route
    if (routeIndex_ + 1 < route_.size()) {
        ++routeIndex_;
        state_ = AIState::Moving;
        result.moved = true;
        if (route_[routeIndex_] == CameraId::Kitchen) {
            result.kitchenClank = true;
        }
    } else {
        // Reached the end of the route -> standing outside office door
        state_ = AIState::Approaching;
        doorWaitTimer_ = std::max(3.0f, 6.5f - night * 0.6f);
        result.moved = true;
    }

    return result;
}

} // namespace fnaf

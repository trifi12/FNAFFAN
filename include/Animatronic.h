#pragma once

#include "CameraSystem.h"
#include <SFML/Graphics.hpp>
#include <random>
#include <string>
#include <vector>

namespace fnaf {

enum class AnimatronicId {
    Volt = 0,
    Rusty,
    Echo,
    Clank
};

enum class AIState {
    Idle,
    Watching,
    Moving,
    Approaching,
    Attacking,
    Retreating
};

enum class DoorSide {
    Left,
    Right
};

struct AnimatronicUpdateResult {
    bool moved = false;
    bool kitchenClank = false;
    bool triggeredJumpscare = false;
};

class Animatronic {
public:
    Animatronic(AnimatronicId id,
                std::string name,
                DoorSide targetSide,
                std::vector<CameraId> route,
                float baseInterval);

    bool loadTexture(const std::string& texturePath);
    void reset(int night);
    AnimatronicUpdateResult update(float dt,
                                   int night,
                                   bool leftDoorClosed,
                                   bool rightDoorClosed,
                                   bool cameraOpen,
                                   CameraId watchedCam,
                                   std::mt19937& rng);

    AnimatronicId getId() const { return id_; }
    const std::string& getName() const { return name_; }
    AIState getState() const { return state_; }
    CameraId getCurrentRoom() const { return route_[routeIndex_]; }
    DoorSide getTargetSide() const { return targetSide_; }
    bool isAtDoor() const { return state_ == AIState::Approaching || state_ == AIState::Attacking; }
    const sf::Texture* getTexture() const { return textureLoaded_ ? &texture_ : nullptr; }

private:
    AnimatronicId id_;
    std::string name_;
    DoorSide targetSide_;
    std::vector<CameraId> route_;
    size_t routeIndex_ = 0;

    AIState state_ = AIState::Idle;
    int aggression_ = 2;
    float baseInterval_ = 5.0f;
    float decisionTimer_ = 5.0f;
    float doorWaitTimer_ = 0.0f;
    float pirateCharge_ = 0.0f;

    sf::Texture texture_;
    bool textureLoaded_ = false;

    int computeNightAggression(int night) const;
};

} // namespace fnaf

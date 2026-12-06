#include "Office.h"
#include "AudioManager.h"

#include <algorithm>
#include <cmath>

namespace fnaf {

bool Office::loadAssets(const std::string& textureDir) {
    textureLoaded_ = officeTexture_.loadFromFile(textureDir + "/office.png");
    return textureLoaded_;
}

void Office::reset() {
    leftDoorClosed_ = false;
    rightDoorClosed_ = false;
    leftLightOn_ = false;
    rightLightOn_ = false;
    leftDoorAnim_ = 0.0f;
    rightDoorAnim_ = 0.0f;
    panOffset_ = 0.0f;
    lightFlickerTimer_ = 0.0f;
}

void Office::disableAllSystems() {
    leftDoorClosed_ = false;
    rightDoorClosed_ = false;
    leftLightOn_ = false;
    rightLightOn_ = false;
}

void Office::toggleLeftDoor(bool blackout, AudioManager& audio) {
    if (blackout) return;
    leftDoorClosed_ = !leftDoorClosed_;
    audio.playSound("door_slam", 90.f);
}

void Office::toggleRightDoor(bool blackout, AudioManager& audio) {
    if (blackout) return;
    rightDoorClosed_ = !rightDoorClosed_;
    audio.playSound("door_slam", 90.f);
}

void Office::toggleLeftLight(bool blackout, AudioManager& audio) {
    if (blackout) return;
    leftLightOn_ = !leftLightOn_;
    if (leftLightOn_) {
        rightLightOn_ = false;
        audio.playSound("light_buzz", 65.f);
    }
}

void Office::toggleRightLight(bool blackout, AudioManager& audio) {
    if (blackout) return;
    rightLightOn_ = !rightLightOn_;
    if (rightLightOn_) {
        leftLightOn_ = false;
        audio.playSound("light_buzz", 65.f);
    }
}

void Office::handleClick(const sf::Vector2f& mousePos, bool blackout, AudioManager& audio) {
    if (blackout) return;
    if (leftDoorBtn_.contains(mousePos)) {
        toggleLeftDoor(blackout, audio);
    } else if (leftLightBtn_.contains(mousePos)) {
        toggleLeftLight(blackout, audio);
    } else if (rightDoorBtn_.contains(mousePos)) {
        toggleRightDoor(blackout, audio);
    } else if (rightLightBtn_.contains(mousePos)) {
        toggleRightLight(blackout, audio);
    }
}

void Office::update(float dt, float mouseNormX, bool blackout) {
    if (blackout) {
        disableAllSystems();
    }

    const float doorSpeed = 4.5f;
    float leftTarget = leftDoorClosed_ ? 1.0f : 0.0f;
    float rightTarget = rightDoorClosed_ ? 1.0f : 0.0f;

    if (leftDoorAnim_ < leftTarget) leftDoorAnim_ = std::min(leftTarget, leftDoorAnim_ + doorSpeed * dt);
    else if (leftDoorAnim_ > leftTarget) leftDoorAnim_ = std::max(leftTarget, leftDoorAnim_ - doorSpeed * dt);

    if (rightDoorAnim_ < rightTarget) rightDoorAnim_ = std::min(rightTarget, rightDoorAnim_ + doorSpeed * dt);
    else if (rightDoorAnim_ > rightTarget) rightDoorAnim_ = std::max(rightTarget, rightDoorAnim_ - doorSpeed * dt);

    // Subtle horizontal look-around within the office
    float targetPan = (0.5f - std::clamp(mouseNormX, 0.0f, 1.0f)) * 42.0f;
    panOffset_ += (targetPan - panOffset_) * std::min(1.0f, dt * 8.0f);

    lightFlickerTimer_ += dt * 24.0f;
}

void Office::render(sf::RenderTarget& target,
                    const sf::Texture* leftDoorAnimatronic,
                    const sf::Texture* rightDoorAnimatronic,
                    bool blackout) const {
    if (textureLoaded_) {
        sf::Sprite bg(officeTexture_);
        bg.setPosition(panOffset_, 0.f);
        bg.setScale(1.06f, 1.0f);
        if (blackout) {
            bg.setColor(sf::Color(45, 45, 58));
        }
        target.draw(bg);
    } else {
        sf::RectangleShape fallback({1280.f, 720.f});
        fallback.setFillColor(blackout ? sf::Color(8, 8, 12) : sf::Color(20, 22, 28));
        target.draw(fallback);
    }

    const float flicker = 0.88f + 0.12f * std::sin(lightFlickerTimer_);

    // Left Doorway Light & Animatronic Reveal
    sf::FloatRect leftOpening(105.f + panOffset_ * 0.4f, 95.f, 145.f, 550.f);
    if (leftLightOn_ && !blackout) {
        sf::RectangleShape glow({leftOpening.width, leftOpening.height});
        glow.setPosition(leftOpening.left, leftOpening.top);
        glow.setFillColor(sf::Color(220, 215, 175, static_cast<sf::Uint8>(135 * flicker)));
        target.draw(glow);

        if (leftDoorAnimatronic != nullptr) {
            sf::Sprite enemy(*leftDoorAnimatronic);
            enemy.setPosition(leftOpening.left + 12.f, leftOpening.top + 140.f);
            enemy.setScale(0.55f, 0.55f);
            enemy.setColor(sf::Color(230, 230, 230, 235));
            target.draw(enemy);
        }
    }

    // Right Doorway Light & Animatronic Reveal
    sf::FloatRect rightOpening(1030.f + panOffset_ * 0.4f, 95.f, 145.f, 550.f);
    if (rightLightOn_ && !blackout) {
        sf::RectangleShape glow({rightOpening.width, rightOpening.height});
        glow.setPosition(rightOpening.left, rightOpening.top);
        glow.setFillColor(sf::Color(220, 215, 175, static_cast<sf::Uint8>(135 * flicker)));
        target.draw(glow);

        if (rightDoorAnimatronic != nullptr) {
            sf::Sprite enemy(*rightDoorAnimatronic);
            enemy.setPosition(rightOpening.left + 12.f, rightOpening.top + 140.f);
            enemy.setScale(0.55f, 0.55f);
            enemy.setColor(sf::Color(230, 230, 230, 235));
            target.draw(enemy);
        }
    }

    // Animated Blast Doors
    auto drawDoor = [&](const sf::FloatRect& opening, float anim) {
        if (anim <= 0.01f) return;
        float h = opening.height * anim;
        sf::RectangleShape door({opening.width, h});
        door.setPosition(opening.left, opening.top);
        door.setFillColor(sf::Color(62, 68, 78));
        door.setOutlineThickness(3.f);
        door.setOutlineColor(sf::Color(35, 38, 44));
        target.draw(door);

        // Hazard stripe at bottom edge of door
        if (h > 20.f) {
            sf::RectangleShape stripe({opening.width, 14.f});
            stripe.setPosition(opening.left, opening.top + h - 14.f);
            stripe.setFillColor(sf::Color(160, 120, 28));
            target.draw(stripe);
        }
    };

    drawDoor(leftOpening, leftDoorAnim_);
    drawDoor(rightOpening, rightDoorAnim_);

    // Wall Control Panels (Door & Light buttons)
    auto drawControlBtn = [&](const sf::FloatRect& rect, bool active, sf::Color onColor, const std::string&) {
        sf::RectangleShape box({rect.width, rect.height});
        box.setPosition(rect.left, rect.top);
        box.setFillColor(blackout ? sf::Color(25, 25, 30) : (active ? onColor : sf::Color(55, 60, 68)));
        box.setOutlineThickness(2.5f);
        box.setOutlineColor(sf::Color(140, 150, 165));
        target.draw(box);
    };

    drawControlBtn(leftDoorBtn_, leftDoorClosed_, sf::Color(185, 45, 45), "DOOR");
    drawControlBtn(leftLightBtn_, leftLightOn_, sf::Color(210, 195, 75), "LIGHT");
    drawControlBtn(rightDoorBtn_, rightDoorClosed_, sf::Color(185, 45, 45), "DOOR");
    drawControlBtn(rightLightBtn_, rightLightOn_, sf::Color(210, 195, 75), "LIGHT");
}

} // namespace fnaf

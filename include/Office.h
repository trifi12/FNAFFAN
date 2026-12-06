#pragma once

#include <SFML/Graphics.hpp>
#include <string>

namespace fnaf {

class AudioManager;

class Office {
public:
    Office() = default;

    bool loadAssets(const std::string& textureDir);
    void reset();
    void update(float dt, float mouseNormX, bool blackout);
    void handleClick(const sf::Vector2f& mousePos, bool blackout, AudioManager& audio);
    void toggleLeftDoor(bool blackout, AudioManager& audio);
    void toggleRightDoor(bool blackout, AudioManager& audio);
    void toggleLeftLight(bool blackout, AudioManager& audio);
    void toggleRightLight(bool blackout, AudioManager& audio);
    void disableAllSystems();

    void render(sf::RenderTarget& target,
                const sf::Texture* leftDoorAnimatronic,
                const sf::Texture* rightDoorAnimatronic,
                bool blackout) const;

    bool isLeftDoorClosed() const { return leftDoorClosed_; }
    bool isRightDoorClosed() const { return rightDoorClosed_; }
    bool isLeftLightOn() const { return leftLightOn_; }
    bool isRightLightOn() const { return rightLightOn_; }

private:
    sf::Texture officeTexture_;
    bool textureLoaded_ = false;

    bool leftDoorClosed_ = false;
    bool rightDoorClosed_ = false;
    bool leftLightOn_ = false;
    bool rightLightOn_ = false;

    float leftDoorAnim_ = 0.0f;
    float rightDoorAnim_ = 0.0f;
    float panOffset_ = 0.0f;
    float lightFlickerTimer_ = 0.0f;

    sf::FloatRect leftDoorBtn_{{22.f, 260.f}, {76.f, 52.f}};
    sf::FloatRect leftLightBtn_{{22.f, 326.f}, {76.f, 52.f}};
    sf::FloatRect rightDoorBtn_{{1182.f, 260.f}, {76.f, 52.f}};
    sf::FloatRect rightLightBtn_{{1182.f, 326.f}, {76.f, 52.f}};
};

} // namespace fnaf

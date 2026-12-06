#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <string>
#include <vector>

namespace fnaf {

class AudioManager;
class Animatronic;

enum class CameraId {
    ShowStage = 0,
    DiningArea,
    Backstage,
    PirateCove,
    WestHall,
    EastHall,
    SupplyCloset,
    Kitchen,
    Count
};

class CameraSystem {
public:
    CameraSystem() = default;

    bool loadAssets(const std::string& textureDir, const sf::Font& font);
    void reset();
    void toggle(bool blackout, AudioManager& audio);
    void close();
    void switchCamera(CameraId cam, AudioManager& audio);
    bool handleClick(const sf::Vector2f& mousePos, AudioManager& audio);
    void update(float dt);

    void render(sf::RenderTarget& target,
                const std::vector<Animatronic>& animatronics,
                const sf::Font& font) const;

    bool isOpen() const { return open_; }
    CameraId getCurrentCamera() const { return currentCam_; }
    static std::string getCameraName(CameraId cam);
    static std::string getCameraCode(CameraId cam);

private:
    bool open_ = false;
    CameraId currentCam_ = CameraId::ShowStage;
    float switchStaticTimer_ = 0.0f;
    float staticScroll_ = 0.0f;
    float recBlinkTimer_ = 0.0f;

    std::array<sf::Texture, static_cast<size_t>(CameraId::Count)> roomTextures_;
    sf::Texture staticTexture_;
    std::array<sf::FloatRect, static_cast<size_t>(CameraId::Count)> mapButtons_;
};

} // namespace fnaf

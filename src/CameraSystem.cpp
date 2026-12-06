#include "CameraSystem.h"
#include "Animatronic.h"
#include "AudioManager.h"

#include <algorithm>
#include <cmath>

namespace fnaf {

bool CameraSystem::loadAssets(const std::string& textureDir, const sf::Font&) {
    const std::array<std::string, static_cast<size_t>(CameraId::Count)> files = {
        "cam_stage.png",
        "cam_dining.png",
        "cam_backstage.png",
        "cam_cove.png",
        "cam_westhall.png",
        "cam_easthall.png",
        "cam_closet.png",
        "cam_kitchen.png"
    };

    bool ok = true;
    for (size_t i = 0; i < files.size(); ++i) {
        if (!roomTextures_[i].loadFromFile(textureDir + "/" + files[i])) {
            ok = false;
        }
    }
    if (!staticTexture_.loadFromFile(textureDir + "/static_noise.png")) {
        ok = false;
    }

    // Camera map layout (bottom-right radar panel)
    mapButtons_[static_cast<size_t>(CameraId::ShowStage)]    = {965.f, 405.f, 90.f, 38.f};
    mapButtons_[static_cast<size_t>(CameraId::DiningArea)]   = {965.f, 455.f, 90.f, 38.f};
    mapButtons_[static_cast<size_t>(CameraId::Backstage)]    = {860.f, 455.f, 90.f, 38.f};
    mapButtons_[static_cast<size_t>(CameraId::PirateCove)]   = {860.f, 505.f, 90.f, 38.f};
    mapButtons_[static_cast<size_t>(CameraId::WestHall)]     = {910.f, 560.f, 90.f, 38.f};
    mapButtons_[static_cast<size_t>(CameraId::SupplyCloset)] = {810.f, 560.f, 90.f, 38.f};
    mapButtons_[static_cast<size_t>(CameraId::EastHall)]     = {1025.f, 560.f, 90.f, 38.f};
    mapButtons_[static_cast<size_t>(CameraId::Kitchen)]      = {1075.f, 480.f, 90.f, 38.f};

    return ok;
}

void CameraSystem::reset() {
    open_ = false;
    currentCam_ = CameraId::ShowStage;
    switchStaticTimer_ = 0.0f;
    staticScroll_ = 0.0f;
    recBlinkTimer_ = 0.0f;
}

void CameraSystem::toggle(bool blackout, AudioManager& audio) {
    if (blackout) {
        open_ = false;
        return;
    }
    open_ = !open_;
    switchStaticTimer_ = 0.25f;
    audio.playSound("cam_switch", 75.f);
}

void CameraSystem::close() {
    open_ = false;
}

void CameraSystem::switchCamera(CameraId cam, AudioManager& audio) {
    if (cam == currentCam_) return;
    currentCam_ = cam;
    switchStaticTimer_ = 0.28f;
    audio.playSound("cam_switch", 80.f, 1.05f);
}

bool CameraSystem::handleClick(const sf::Vector2f& mousePos, AudioManager& audio) {
    if (!open_) return false;
    for (size_t i = 0; i < mapButtons_.size(); ++i) {
        if (mapButtons_[i].contains(mousePos)) {
            switchCamera(static_cast<CameraId>(i), audio);
            return true;
        }
    }
    return false;
}

void CameraSystem::update(float dt) {
    if (!open_) return;
    switchStaticTimer_ = std::max(0.0f, switchStaticTimer_ - dt);
    staticScroll_ += dt * 180.0f;
    if (staticScroll_ > 180.0f) staticScroll_ -= 180.0f;
    recBlinkTimer_ += dt;
}

std::string CameraSystem::getCameraName(CameraId cam) {
    switch (cam) {
        case CameraId::ShowStage:    return "CAM 1A - SHOW STAGE";
        case CameraId::DiningArea:   return "CAM 1B - DINING AREA";
        case CameraId::Backstage:    return "CAM 2A - BACKSTAGE";
        case CameraId::PirateCove:   return "CAM 2B - PIRATE COVE";
        case CameraId::WestHall:     return "CAM 3A - WEST HALL";
        case CameraId::EastHall:     return "CAM 3B - EAST HALL";
        case CameraId::SupplyCloset: return "CAM 4A - SUPPLY CLOSET";
        case CameraId::Kitchen:      return "CAM 4B - KITCHEN [AUDIO ONLY]";
        default:                     return "CAM --";
    }
}

std::string CameraSystem::getCameraCode(CameraId cam) {
    switch (cam) {
        case CameraId::ShowStage:    return "1A";
        case CameraId::DiningArea:   return "1B";
        case CameraId::Backstage:    return "2A";
        case CameraId::PirateCove:   return "2B";
        case CameraId::WestHall:     return "3A";
        case CameraId::EastHall:     return "3B";
        case CameraId::SupplyCloset: return "4A";
        case CameraId::Kitchen:      return "4B";
        default:                     return "--";
    }
}

void CameraSystem::render(sf::RenderTarget& target,
                          const std::vector<Animatronic>& animatronics,
                          const sf::Font& font) const {
    if (!open_) return;

    const size_t idx = static_cast<size_t>(currentCam_);
    sf::Sprite roomBg(roomTextures_[idx]);
    roomBg.setColor(sf::Color(200, 215, 210));
    target.draw(roomBg);

    // Render animatronics currently in this room (except Kitchen which is Audio Only)
    if (currentCam_ != CameraId::Kitchen) {
        std::vector<const Animatronic*> present;
        for (const auto& a : animatronics) {
            if (!a.isAtDoor() && a.getCurrentRoom() == currentCam_) {
                present.push_back(&a);
            }
        }
        for (size_t i = 0; i < present.size(); ++i) {
            const sf::Texture* tex = present[i]->getTexture();
            if (!tex) continue;
            sf::Sprite sprite(*tex);
            float spacing = 220.f;
            float startX = 640.f - ((present.size() - 1) * spacing * 0.5f) - 100.f;
            sprite.setPosition(startX + i * spacing, 220.f);
            sprite.setScale(0.78f, 0.78f);
            sprite.setColor(sf::Color(180, 195, 190, 235));
            target.draw(sprite);
        }
    } else {
        sf::Text disabledText("- CAMERA DISABLED / AUDIO ONLY -", font, 28);
        disabledText.setFillColor(sf::Color(210, 210, 210));
        disabledText.setPosition(365.f, 330.f);
        target.draw(disabledText);
    }

    // CRT Static Overlay
    sf::Sprite noise(staticTexture_);
    noise.setScale(4.0f, 4.0f);
    noise.setPosition(0.f, std::fmod(staticScroll_, 16.f) - 8.f);
    sf::Uint8 staticAlpha = (switchStaticTimer_ > 0.0f) ? 215 : 65;
    noise.setColor(sf::Color(255, 255, 255, staticAlpha));
    target.draw(noise);

    // CRT Monitor Border & Scanline Frame
    sf::RectangleShape frame({1240.f, 680.f});
    frame.setPosition(20.f, 20.f);
    frame.setFillColor(sf::Color::Transparent);
    frame.setOutlineThickness(4.f);
    frame.setOutlineColor(sf::Color(180, 200, 190, 160));
    target.draw(frame);

    // REC Indicator
    if (static_cast<int>(recBlinkTimer_ * 2.0f) % 2 == 0) {
        sf::CircleShape dot(10.f);
        dot.setFillColor(sf::Color(225, 45, 45));
        dot.setPosition(46.f, 44.f);
        target.draw(dot);
    }
    sf::Text recLabel("REC", font, 20);
    recLabel.setFillColor(sf::Color::White);
    recLabel.setPosition(74.f, 40.f);
    target.draw(recLabel);

    // Current Room Label
    sf::Text roomTitle(getCameraName(currentCam_), font, 22);
    roomTitle.setFillColor(sf::Color(220, 240, 225));
    roomTitle.setPosition(46.f, 80.f);
    target.draw(roomTitle);

    // Camera Map Background Box
    sf::RectangleShape mapPanel({440.f, 235.f});
    mapPanel.setPosition(785.f, 385.f);
    mapPanel.setFillColor(sf::Color(10, 14, 18, 205));
    mapPanel.setOutlineThickness(2.f);
    mapPanel.setOutlineColor(sf::Color(110, 130, 140));
    target.draw(mapPanel);

    // Map Buttons
    for (size_t i = 0; i < mapButtons_.size(); ++i) {
        CameraId cid = static_cast<CameraId>(i);
        bool selected = (cid == currentCam_);
        sf::RectangleShape btn({mapButtons_[i].width, mapButtons_[i].height});
        btn.setPosition(mapButtons_[i].left, mapButtons_[i].top);
        btn.setFillColor(selected ? sf::Color(70, 155, 95) : sf::Color(38, 44, 52));
        btn.setOutlineThickness(2.f);
        btn.setOutlineColor(selected ? sf::Color(180, 255, 195) : sf::Color(120, 130, 140));
        target.draw(btn);

        sf::Text code("CAM " + getCameraCode(cid), font, 14);
        code.setFillColor(sf::Color::White);
        code.setPosition(mapButtons_[i].left + 14.f, mapButtons_[i].top + 10.f);
        target.draw(code);
    }
}

} // namespace fnaf

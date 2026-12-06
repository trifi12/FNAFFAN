#pragma once

#include "Animatronic.h"
#include "AudioManager.h"
#include "CameraSystem.h"
#include "Office.h"
#include "Player.h"
#include "PowerManager.h"
#include "UI.h"

#include <SFML/Graphics.hpp>
#include <random>
#include <string>
#include <vector>

namespace fnaf {

enum class ScreenState {
    MainMenu,
    NightSelect,
    Playing,
    Blackout,
    Jumpscare,
    GameOver,
    NightCompleted,
    FinalVictory
};

class Game {
public:
    Game();
    void run();

private:
    static constexpr unsigned int kWindowWidth = 1280;
    static constexpr unsigned int kWindowHeight = 720;

    sf::RenderWindow window_;
    sf::Font font_;
    bool fontLoaded_ = false;

    ScreenState screen_ = ScreenState::MainMenu;
    Player player_;
    Office office_;
    CameraSystem cameraSystem_;
    PowerManager powerManager_;
    AudioManager audioManager_;
    UI ui_;

    std::vector<Animatronic> animatronics_;
    std::mt19937 rng_;

    float elapsedTime_ = 0.0f;
    float blackoutTimer_ = 0.0f;
    float jumpscareTimer_ = 0.0f;
    const sf::Texture* jumpscareTexture_ = nullptr;
    std::string killerName_ = "Unknown";

    void initAnimatronics();
    void startNight(int night);
    void triggerJumpscare(const std::string& killer, const sf::Texture* tex);

    void processEvents();
    void handleMenuAction(MenuAction action);
    void update(float dt);
    void render();
};

} // namespace fnaf

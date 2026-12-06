#include "Game.h"

#include <cmath>
#include <iostream>
#include <optional>

namespace fnaf {

Game::Game()
    : window_(sf::VideoMode({kWindowWidth, kWindowHeight}),
              "Five Nights at Starlight's (C++ / SFML 3)",
              sf::Style::Titlebar | sf::Style::Close),
      rng_(std::random_device{}()) {
    window_.setFramerateLimit(60);

    if (!font_.openFromFile("assets/fonts/DejaVuSans.ttf")) {
        std::cerr << "[Game] Warning: could not load assets/fonts/DejaVuSans.ttf\n";
    } else {
        fontLoaded_ = true;
    }

    player_.loadProgress();
    office_.loadAssets("assets/textures");
    cameraSystem_.loadAssets("assets/textures", font_);
    audioManager_.loadAll("assets/audio");
    ui_.init(font_);
    initAnimatronics();
}

void Game::initAnimatronics() {
    animatronics_.clear();

    animatronics_.emplace_back(
        AnimatronicId::Volt,
        "Barnaby the Brass Bear",
        DoorSide::Right,
        std::vector<CameraId>{
            CameraId::ShowStage, CameraId::DiningArea, CameraId::EastHall
        },
        5.0f
    );
    animatronics_.back().loadTexture("assets/textures/barnaby.png");

    animatronics_.emplace_back(
        AnimatronicId::Rusty,
        "Bramble the Cobalt Hare",
        DoorSide::Left,
        std::vector<CameraId>{
            CameraId::ShowStage, CameraId::DiningArea, CameraId::Backstage, CameraId::WestHall
        },
        4.8f
    );
    animatronics_.back().loadTexture("assets/textures/bramble.png");

    animatronics_.emplace_back(
        AnimatronicId::Echo,
        "Vex the Crimson Fox",
        DoorSide::Left,
        std::vector<CameraId>{
            CameraId::PirateCove, CameraId::WestHall
        },
        4.2f
    );
    animatronics_.back().loadTexture("assets/textures/vex.png");

    animatronics_.emplace_back(
        AnimatronicId::Clank,
        "Pippa the Cyber-Hen",
        DoorSide::Right,
        std::vector<CameraId>{
            CameraId::ShowStage, CameraId::DiningArea, CameraId::Kitchen,
            CameraId::SupplyCloset, CameraId::EastHall
        },
        5.5f
    );
    animatronics_.back().loadTexture("assets/textures/pippa.png");
}

void Game::startNight(int night) {
    player_.startNight(night);
    office_.reset();
    cameraSystem_.reset();
    powerManager_.reset();

    for (auto& a : animatronics_) {
        a.reset(player_.getCurrentNight());
    }

    blackoutTimer_ = 0.0f;
    jumpscareTimer_ = 0.0f;
    jumpscareTexture_ = nullptr;
    screen_ = ScreenState::Playing;
    audioManager_.startAmbient();
}

void Game::triggerJumpscare(const std::string& killer, const sf::Texture* tex) {
    killerName_ = killer;
    jumpscareTexture_ = tex;
    jumpscareTimer_ = 1.25f;
    cameraSystem_.close();
    audioManager_.stopAmbient();
    audioManager_.playSound("jumpscare", 100.f);
    screen_ = ScreenState::Jumpscare;
}

void Game::handleMenuAction(MenuAction action) {
    switch (action) {
        case MenuAction::StartNight1:   startNight(1); break;
        case MenuAction::ContinueNight: startNight(player_.getHighestUnlockedNight()); break;
        case MenuAction::OpenNightSelect: screen_ = ScreenState::NightSelect; break;
        case MenuAction::SelectNight1:  startNight(1); break;
        case MenuAction::SelectNight2:  startNight(2); break;
        case MenuAction::SelectNight3:  startNight(3); break;
        case MenuAction::SelectNight4:  startNight(4); break;
        case MenuAction::SelectNight5:  startNight(5); break;
        case MenuAction::BackToMenu:
            audioManager_.stopAmbient();
            screen_ = ScreenState::MainMenu;
            break;
        case MenuAction::RetryNight:
            startNight(player_.getCurrentNight());
            break;
        case MenuAction::NextNight:
            startNight(std::min(5, player_.getCurrentNight() + 1));
            break;
        case MenuAction::ToggleMute:
            audioManager_.setMuted(!audioManager_.isMuted());
            break;
        case MenuAction::ToggleCamera:
            if (screen_ == ScreenState::Playing) {
                cameraSystem_.toggle(powerManager_.isBlackout(), audioManager_);
            }
            break;
        case MenuAction::Quit:
            window_.close();
            break;
        default:
            break;
    }
}

void Game::processEvents() {
    while (const std::optional event = window_.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window_.close();
            return;
        }

        if (const auto* mouseMoved = event->getIf<sf::Event::MouseMoved>()) {
            sf::Vector2f pos(static_cast<float>(mouseMoved->position.x),
                             static_cast<float>(mouseMoved->position.y));
            ui_.updateHover(pos);
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->code == sf::Keyboard::Key::M) {
                audioManager_.setMuted(!audioManager_.isMuted());
            }
            if (screen_ == ScreenState::Playing) {
                if (keyPressed->code == sf::Keyboard::Key::Space) {
                    cameraSystem_.toggle(powerManager_.isBlackout(), audioManager_);
                } else if (!cameraSystem_.isOpen()) {
                    if (keyPressed->code == sf::Keyboard::Key::Q) {
                        office_.toggleLeftDoor(powerManager_.isBlackout(), audioManager_);
                    } else if (keyPressed->code == sf::Keyboard::Key::E) {
                        office_.toggleRightDoor(powerManager_.isBlackout(), audioManager_);
                    } else if (keyPressed->code == sf::Keyboard::Key::Z) {
                        office_.toggleLeftLight(powerManager_.isBlackout(), audioManager_);
                    } else if (keyPressed->code == sf::Keyboard::Key::C) {
                        office_.toggleRightLight(powerManager_.isBlackout(), audioManager_);
                    }
                }
            }
        }

        if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseBtn->button == sf::Mouse::Button::Left) {
                sf::Vector2f pos(static_cast<float>(mouseBtn->position.x),
                                 static_cast<float>(mouseBtn->position.y));

                if (screen_ == ScreenState::MainMenu) {
                    handleMenuAction(ui_.handleMainMenuClick(pos));
                } else if (screen_ == ScreenState::NightSelect) {
                    handleMenuAction(ui_.handleNightSelectClick(pos, player_.getHighestUnlockedNight()));
                } else if (screen_ == ScreenState::Playing) {
                    MenuAction hudAct = ui_.handleHudClick(pos);
                    if (hudAct != MenuAction::None) {
                        handleMenuAction(hudAct);
                    } else if (cameraSystem_.isOpen()) {
                        cameraSystem_.handleClick(pos, audioManager_);
                    } else {
                        office_.handleClick(pos, powerManager_.isBlackout(), audioManager_);
                    }
                } else if (screen_ == ScreenState::GameOver) {
                    handleMenuAction(ui_.handleEndScreenClick(pos, false));
                } else if (screen_ == ScreenState::NightCompleted) {
                    handleMenuAction(ui_.handleEndScreenClick(pos, true));
                } else if (screen_ == ScreenState::FinalVictory) {
                    handleMenuAction(ui_.handleEndScreenClick(pos, false));
                }
            }
        }
    }
}

void Game::update(float dt) {
    elapsedTime_ += dt;

    if (screen_ == ScreenState::Playing) {
        sf::Vector2i mp = sf::Mouse::getPosition(window_);
        float normX = static_cast<float>(mp.x) / static_cast<float>(kWindowWidth);
        office_.update(dt, normX, powerManager_.isBlackout());
        cameraSystem_.update(dt);

        powerManager_.update(
            dt,
            office_.isLeftDoorClosed(),
            office_.isRightDoorClosed(),
            office_.isLeftLightOn(),
            office_.isRightLightOn(),
            cameraSystem_.isOpen()
        );

        if (powerManager_.isBlackout()) {
            cameraSystem_.close();
            office_.disableAllSystems();
            audioManager_.stopAmbient();
            audioManager_.playSound("power_down", 95.f);
            std::uniform_real_distribution<float> dist(4.0f, 8.0f);
            blackoutTimer_ = dist(rng_);
            screen_ = ScreenState::Blackout;
            return;
        }

        player_.advanceClock(dt);
        if (player_.isNightComplete()) {
            cameraSystem_.close();
            audioManager_.stopAmbient();
            audioManager_.playSound("win_chime", 95.f);
            if (player_.getCurrentNight() >= 5) {
                screen_ = ScreenState::FinalVictory;
            } else {
                player_.unlockNextNight();
                screen_ = ScreenState::NightCompleted;
            }
            return;
        }

        for (auto& a : animatronics_) {
            AnimatronicUpdateResult res = a.update(
                dt,
                player_.getCurrentNight(),
                office_.isLeftDoorClosed(),
                office_.isRightDoorClosed(),
                cameraSystem_.isOpen(),
                cameraSystem_.getCurrentCamera(),
                rng_
            );
            if (res.kitchenClank) {
                audioManager_.playSound("clank_kitchen", 75.f);
            } else if (res.moved) {
                audioManager_.playSound("footsteps", 55.f);
            }
            if (res.triggeredJumpscare) {
                triggerJumpscare(a.getName(), a.getTexture());
                return;
            }
        }
    } else if (screen_ == ScreenState::Blackout) {
        office_.update(dt, 0.5f, true);
        blackoutTimer_ -= dt;
        if (blackoutTimer_ <= 0.0f) {
            triggerJumpscare(animatronics_[0].getName(), animatronics_[0].getTexture());
        }
    } else if (screen_ == ScreenState::Jumpscare) {
        jumpscareTimer_ -= dt;
        if (jumpscareTimer_ <= 0.0f) {
            screen_ = ScreenState::GameOver;
        }
    }
}

void Game::render() {
    window_.clear(sf::Color::Black);

    const sf::Texture* leftDoorTex = nullptr;
    const sf::Texture* rightDoorTex = nullptr;
    for (const auto& a : animatronics_) {
        if (a.isAtDoor()) {
            if (a.getTargetSide() == DoorSide::Left) leftDoorTex = a.getTexture();
            else rightDoorTex = a.getTexture();
        }
    }

    switch (screen_) {
        case ScreenState::MainMenu:
            ui_.renderMainMenu(window_, font_, player_.getHighestUnlockedNight(), elapsedTime_);
            break;
        case ScreenState::NightSelect:
            ui_.renderNightSelect(window_, font_, player_.getHighestUnlockedNight());
            break;
        case ScreenState::Playing:
        case ScreenState::Blackout:
            office_.render(window_, leftDoorTex, rightDoorTex, powerManager_.isBlackout());
            cameraSystem_.render(window_, animatronics_, font_);
            ui_.renderGameplayHUD(
                window_,
                font_,
                player_.getCurrentNight(),
                player_.getDisplayHour(),
                powerManager_.getPower(),
                powerManager_.getUsageLevel(),
                cameraSystem_.isOpen(),
                audioManager_.isMuted(),
                powerManager_.isBlackout()
            );
            break;
        case ScreenState::Jumpscare: {
            sf::RectangleShape flash({static_cast<float>(kWindowWidth), static_cast<float>(kWindowHeight)});
            flash.setFillColor((static_cast<int>(jumpscareTimer_ * 20.f) % 2 == 0)
                                   ? sf::Color(60, 8, 12)
                                   : sf::Color(10, 10, 14));
            window_.draw(flash);
            if (jumpscareTexture_ != nullptr) {
                sf::Sprite scare(*jumpscareTexture_);
                float scale = 1.35f + (1.25f - jumpscareTimer_) * 0.45f;
                float shakeX = std::sin(elapsedTime_ * 95.f) * 28.f;
                float shakeY = std::cos(elapsedTime_ * 80.f) * 20.f;
                scare.setScale({scale, scale});
                scare.setPosition({640.f - 192.f * scale + shakeX, 360.f - 220.f * scale + shakeY});
                window_.draw(scare);
            }
            break;
        }
        case ScreenState::GameOver:
            ui_.renderGameOver(window_, font_, killerName_, player_.getCurrentNight());
            break;
        case ScreenState::NightCompleted:
            ui_.renderNightCompleted(window_, font_, player_.getCurrentNight());
            break;
        case ScreenState::FinalVictory:
            ui_.renderFinalVictory(window_, font_);
            break;
    }

    window_.display();
}

void Game::run() {
    sf::Clock clock;
    while (window_.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.1f) dt = 0.1f;

        processEvents();
        update(dt);
        render();
    }
}

} // namespace fnaf

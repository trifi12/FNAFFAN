#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

namespace fnaf {

struct UIButton {
    sf::FloatRect bounds;
    std::string label;
    bool enabled = true;
    bool hovered = false;

    bool contains(const sf::Vector2f& p) const {
        return enabled && bounds.contains(p);
    }
};

enum class MenuAction {
    None,
    StartNight1,
    ContinueNight,
    OpenNightSelect,
    SelectNight1,
    SelectNight2,
    SelectNight3,
    SelectNight4,
    SelectNight5,
    BackToMenu,
    RetryNight,
    NextNight,
    ToggleMute,
    ToggleCamera,
    Quit
};

class UI {
public:
    UI() = default;

    void init(const sf::Font& font);
    void updateHover(const sf::Vector2f& mousePos);

    MenuAction handleMainMenuClick(const sf::Vector2f& mousePos) const;
    MenuAction handleNightSelectClick(const sf::Vector2f& mousePos, int highestUnlocked) const;
    MenuAction handleEndScreenClick(const sf::Vector2f& mousePos, bool hasNextNight) const;
    MenuAction handleHudClick(const sf::Vector2f& mousePos) const;

    void renderMainMenu(sf::RenderTarget& target, const sf::Font& font, int highestUnlocked, float timeSec) const;
    void renderNightSelect(sf::RenderTarget& target, const sf::Font& font, int highestUnlocked) const;
    void renderGameplayHUD(sf::RenderTarget& target,
                           const sf::Font& font,
                           int night,
                           int displayHour,
                           float powerPercent,
                           int usageLevel,
                           bool cameraOpen,
                           bool muted,
                           bool blackout) const;
    void renderGameOver(sf::RenderTarget& target, const sf::Font& font, const std::string& killerName, int night) const;
    void renderNightCompleted(sf::RenderTarget& target, const sf::Font& font, int completedNight) const;
    void renderFinalVictory(sf::RenderTarget& target, const sf::Font& font) const;

private:
    std::vector<UIButton> mainMenuButtons_;
    std::vector<UIButton> nightSelectButtons_;
    UIButton backButton_;
    UIButton retryButton_;
    UIButton nextNightButton_;
    UIButton endMenuButton_;
    UIButton muteHudButton_;
    UIButton camToggleBar_;

    void drawButton(sf::RenderTarget& target, const sf::Font& font, const UIButton& btn, sf::Color accent = sf::Color(70, 140, 210)) const;
};

} // namespace fnaf

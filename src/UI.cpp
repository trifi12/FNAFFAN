#include "UI.h"

#include <cmath>
#include <iomanip>
#include <sstream>

namespace fnaf {

void UI::init(const sf::Font&) {
    mainMenuButtons_.clear();
    mainMenuButtons_.push_back({{90.f, 310.f, 290.f, 52.f}, "New Game (Night 1)", true, false});
    mainMenuButtons_.push_back({{90.f, 378.f, 290.f, 52.f}, "Continue", true, false});
    mainMenuButtons_.push_back({{90.f, 446.f, 290.f, 52.f}, "Select Night", true, false});
    mainMenuButtons_.push_back({{90.f, 514.f, 290.f, 52.f}, "Quit", true, false});

    nightSelectButtons_.clear();
    for (int i = 0; i < 5; ++i) {
        nightSelectButtons_.push_back({
            {440.f, 210.f + i * 68.f, 400.f, 52.f},
            "Night " + std::to_string(i + 1),
            true,
            false
        });
    }

    backButton_      = {{90.f, 610.f, 220.f, 48.f}, "Back to Menu", true, false};
    retryButton_     = {{390.f, 440.f, 230.f, 54.f}, "Retry Night", true, false};
    nextNightButton_ = {{390.f, 440.f, 230.f, 54.f}, "Next Night", true, false};
    endMenuButton_   = {{660.f, 440.f, 230.f, 54.f}, "Main Menu", true, false};

    muteHudButton_   = {{1110.f, 20.f, 140.f, 34.f}, "Mute: OFF", true, false};
    camToggleBar_    = {{340.f, 662.f, 600.f, 42.f}, "MONITOR [SPACE]", true, false};
}

void UI::updateHover(const sf::Vector2f& mousePos) {
    for (auto& b : mainMenuButtons_) b.hovered = b.contains(mousePos);
    for (auto& b : nightSelectButtons_) b.hovered = b.contains(mousePos);
    backButton_.hovered = backButton_.contains(mousePos);
    retryButton_.hovered = retryButton_.contains(mousePos);
    nextNightButton_.hovered = nextNightButton_.contains(mousePos);
    endMenuButton_.hovered = endMenuButton_.contains(mousePos);
    muteHudButton_.hovered = muteHudButton_.contains(mousePos);
    camToggleBar_.hovered = camToggleBar_.contains(mousePos);
}

MenuAction UI::handleMainMenuClick(const sf::Vector2f& mousePos) const {
    if (mainMenuButtons_[0].contains(mousePos)) return MenuAction::StartNight1;
    if (mainMenuButtons_[1].contains(mousePos)) return MenuAction::ContinueNight;
    if (mainMenuButtons_[2].contains(mousePos)) return MenuAction::OpenNightSelect;
    if (mainMenuButtons_[3].contains(mousePos)) return MenuAction::Quit;
    return MenuAction::None;
}

MenuAction UI::handleNightSelectClick(const sf::Vector2f& mousePos, int highestUnlocked) const {
    if (backButton_.contains(mousePos)) return MenuAction::BackToMenu;
    for (int i = 0; i < 5; ++i) {
        if (i + 1 <= highestUnlocked && nightSelectButtons_[i].contains(mousePos)) {
            return static_cast<MenuAction>(static_cast<int>(MenuAction::SelectNight1) + i);
        }
    }
    return MenuAction::None;
}

MenuAction UI::handleEndScreenClick(const sf::Vector2f& mousePos, bool hasNextNight) const {
    if (hasNextNight && nextNightButton_.contains(mousePos)) return MenuAction::NextNight;
    if (!hasNextNight && retryButton_.contains(mousePos)) return MenuAction::RetryNight;
    if (endMenuButton_.contains(mousePos)) return MenuAction::BackToMenu;
    return MenuAction::None;
}

MenuAction UI::handleHudClick(const sf::Vector2f& mousePos) const {
    if (muteHudButton_.contains(mousePos)) return MenuAction::ToggleMute;
    if (camToggleBar_.contains(mousePos)) return MenuAction::ToggleCamera;
    return MenuAction::None;
}

void UI::drawButton(sf::RenderTarget& target, const sf::Font& font, const UIButton& btn, sf::Color accent) const {
    sf::RectangleShape box({btn.bounds.width, btn.bounds.height});
    box.setPosition(btn.bounds.left, btn.bounds.top);
    if (!btn.enabled) {
        box.setFillColor(sf::Color(25, 28, 34, 180));
        box.setOutlineColor(sf::Color(55, 60, 70));
    } else if (btn.hovered) {
        box.setFillColor(sf::Color(accent.r, accent.g, accent.b, 200));
        box.setOutlineColor(sf::Color::White);
    } else {
        box.setFillColor(sf::Color(22, 26, 34, 220));
        box.setOutlineColor(accent);
    }
    box.setOutlineThickness(2.f);
    target.draw(box);

    sf::Text text(btn.label, font, 20);
    text.setFillColor(btn.enabled ? sf::Color::White : sf::Color(110, 115, 125));
    sf::FloatRect tb = text.getLocalBounds();
    text.setPosition(
        btn.bounds.left + (btn.bounds.width - tb.width) * 0.5f - tb.left,
        btn.bounds.top + (btn.bounds.height - tb.height) * 0.5f - tb.top
    );
    target.draw(text);
}

void UI::renderMainMenu(sf::RenderTarget& target, const sf::Font& font, int highestUnlocked, float timeSec) const {
    sf::RectangleShape bg({1280.f, 720.f});
    bg.setFillColor(sf::Color(10, 12, 18));
    target.draw(bg);

    // Subtle horror scanlines
    for (int y = 0; y < 720; y += 6) {
        sf::RectangleShape line({1280.f, 2.f});
        line.setPosition(0.f, static_cast<float>(y));
        line.setFillColor(sf::Color(0, 0, 0, 60));
        target.draw(line);
    }

    sf::Text title("FIVE NIGHTS AT STARLIGHT'S", font, 48);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(225, 235, 245));
    title.setPosition(90.f, 110.f);
    target.draw(title);

    sf::Text subtitle("SECURITY ARCHIVE // NIGHT SHIFT SURVIVAL", font, 20);
    subtitle.setFillColor(sf::Color(160, 70, 80));
    subtitle.setPosition(92.f, 175.f);
    target.draw(subtitle);

    sf::Text unlocked("Highest Unlocked Night: " + std::to_string(highestUnlocked) + " / 5", font, 18);
    unlocked.setFillColor(sf::Color(150, 180, 210));
    unlocked.setPosition(92.f, 235.f);
    target.draw(unlocked);

    for (const auto& btn : mainMenuButtons_) {
        drawButton(target, font, btn, sf::Color(165, 55, 65));
    }

    // Flickering warning text on right side
    sf::Uint8 flickerAlpha = static_cast<sf::Uint8>(140 + 80 * std::sin(timeSec * 5.0f));
    sf::Text warn("CONTROLS:\n[A / D] or Mouse: Look\n[Q / E]: Left / Right Door\n[Z / C]: Left / Right Light\n[SPACE]: Security Monitor\n[M]: Mute Audio", font, 18);
    warn.setFillColor(sf::Color(190, 200, 215, flickerAlpha));
    warn.setPosition(760.f, 320.f);
    target.draw(warn);
}

void UI::renderNightSelect(sf::RenderTarget& target, const sf::Font& font, int highestUnlocked) const {
    sf::RectangleShape bg({1280.f, 720.f});
    bg.setFillColor(sf::Color(12, 14, 20));
    target.draw(bg);

    sf::Text title("SELECT NIGHT", font, 40);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color::White);
    title.setPosition(485.f, 95.f);
    target.draw(title);

    for (int i = 0; i < 5; ++i) {
        UIButton b = nightSelectButtons_[i];
        bool unlocked = (i + 1 <= highestUnlocked);
        b.enabled = unlocked;
        if (!unlocked) {
            b.label += "  [LOCKED]";
        }
        drawButton(target, font, b, sf::Color(70, 150, 195));
    }

    drawButton(target, font, backButton_, sf::Color(140, 140, 155));
}

void UI::renderGameplayHUD(sf::RenderTarget& target,
                           const sf::Font& font,
                           int night,
                           int displayHour,
                           float powerPercent,
                           int usageLevel,
                           bool cameraOpen,
                           bool muted,
                           bool blackout) const {
    // Top-right Time & Night
    std::ostringstream timeStr;
    timeStr << displayHour << ":00 AM";
    sf::Text clockText(timeStr.str(), font, 30);
    clockText.setStyle(sf::Text::Bold);
    clockText.setFillColor(sf::Color::White);
    clockText.setPosition(1105.f, 65.f);
    target.draw(clockText);

    sf::Text nightText("Night " + std::to_string(night), font, 20);
    nightText.setFillColor(sf::Color(195, 205, 220));
    nightText.setPosition(1145.f, 105.f);
    target.draw(nightText);

    UIButton muteBtn = muteHudButton_;
    muteBtn.label = muted ? "Mute: ON" : "Mute: OFF";
    drawButton(target, font, muteBtn, sf::Color(110, 125, 145));

    // Bottom-left Power & Usage Meter
    int pInt = static_cast<int>(std::ceil(powerPercent));
    sf::Text powerText("Power left: " + std::to_string(pInt) + "%", font, 22);
    powerText.setStyle(sf::Text::Bold);
    powerText.setFillColor(pInt <= 15 ? sf::Color(245, 80, 80) : sf::Color::White);
    powerText.setPosition(34.f, 628.f);
    target.draw(powerText);

    sf::Text usageLabel("Usage:", font, 20);
    usageLabel.setFillColor(sf::Color(210, 215, 225));
    usageLabel.setPosition(34.f, 666.f);
    target.draw(usageLabel);

    for (int i = 0; i < 5; ++i) {
        sf::RectangleShape bar({22.f, 22.f});
        bar.setPosition(112.f + i * 28.f, 666.f);
        if (i < usageLevel) {
            sf::Color c = (i < 2) ? sf::Color(60, 200, 90)
                        : (i < 4) ? sf::Color(235, 195, 55)
                                  : sf::Color(235, 65, 65);
            bar.setFillColor(c);
        } else {
            bar.setFillColor(sf::Color(38, 42, 48));
        }
        bar.setOutlineThickness(1.5f);
        bar.setOutlineColor(sf::Color(120, 130, 140));
        target.draw(bar);
    }

    if (!blackout) {
        UIButton camBar = camToggleBar_;
        camBar.label = cameraOpen ? "CLOSE MONITOR [SPACE]" : "OPEN MONITOR [SPACE]";
        drawButton(target, font, camBar, sf::Color(90, 165, 195));
    }
}

void UI::renderGameOver(sf::RenderTarget& target, const sf::Font& font, const std::string& killerName, int night) const {
    sf::RectangleShape bg({1280.f, 720.f});
    bg.setFillColor(sf::Color(18, 6, 8));
    target.draw(bg);

    sf::Text title("GAME OVER", font, 60);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(225, 45, 55));
    title.setPosition(445.f, 180.f);
    target.draw(title);

    sf::Text reason("Caught by " + killerName + " on Night " + std::to_string(night), font, 24);
    reason.setFillColor(sf::Color(220, 200, 200));
    reason.setPosition(415.f, 280.f);
    target.draw(reason);

    drawButton(target, font, retryButton_, sf::Color(185, 55, 65));
    drawButton(target, font, endMenuButton_, sf::Color(110, 120, 135));
}

void UI::renderNightCompleted(sf::RenderTarget& target, const sf::Font& font, int completedNight) const {
    sf::RectangleShape bg({1280.f, 720.f});
    bg.setFillColor(sf::Color(10, 14, 22));
    target.draw(bg);

    sf::Text title("6:00 AM", font, 68);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(135, 245, 165));
    title.setPosition(485.f, 180.f);
    target.draw(title);

    sf::Text sub("Night " + std::to_string(completedNight) + " Completed!", font, 28);
    sub.setFillColor(sf::Color::White);
    sub.setPosition(485.f, 285.f);
    target.draw(sub);

    drawButton(target, font, nextNightButton_, sf::Color(70, 175, 105));
    drawButton(target, font, endMenuButton_, sf::Color(110, 120, 135));
}

void UI::renderFinalVictory(sf::RenderTarget& target, const sf::Font& font) const {
    sf::RectangleShape bg({1280.f, 720.f});
    bg.setFillColor(sf::Color(10, 16, 26));
    target.draw(bg);

    sf::Text title("SHIFT COMPLETED - YOU SURVIVED!", font, 46);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(245, 215, 95));
    title.setPosition(220.f, 180.f);
    target.draw(title);

    sf::Text sub("You survived all 5 nights at Starlight Pizzeria & Arcade.\nYour final paycheck is ready.", font, 24);
    sub.setFillColor(sf::Color(215, 225, 235));
    sub.setPosition(310.f, 275.f);
    target.draw(sub);

    UIButton playAgain = retryButton_;
    playAgain.label = "Play Night 5 Again";
    drawButton(target, font, playAgain, sf::Color(200, 165, 65));
    drawButton(target, font, endMenuButton_, sf::Color(110, 120, 135));
}

} // namespace fnaf

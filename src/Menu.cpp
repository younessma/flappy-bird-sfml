#include "../include/Menu.h"
#include "../include/Assets.h"
#include "../include/Score.h"

#include <cmath>
#include <string>

namespace {
void drawCenteredText(sf::RenderWindow& window,
                      const sf::Font& font,
                      const std::string& str,
                      unsigned int size,
                      sf::Vector2f center,
                      sf::Color fillColor,
                      sf::Color outlineColor = sf::Color(34, 28, 24),
                      float outlineThickness = 3.0f) {
    sf::Text text(str, font, size);
    text.setFillColor(fillColor);
    text.setOutlineColor(outlineColor);
    text.setOutlineThickness(outlineThickness);
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width * 0.5f, bounds.top + bounds.height * 0.5f);
    text.setPosition(center);
    window.draw(text);
}
} // namespace

Menu::Menu(float windowWidth, float windowHeight)
    : m_windowWidth(windowWidth),
      m_windowHeight(windowHeight) {
    const float btnW = 176.0f;
    const float btnH = 56.0f;
    m_playButtonBounds = sf::FloatRect(
        (m_windowWidth - btnW) * 0.5f,
        m_windowHeight * 0.61f,
        btnW,
        btnH
    );
    m_restartButtonBounds = sf::FloatRect(
        (m_windowWidth - btnW) * 0.5f,
        m_windowHeight * 0.65f,
        btnW,
        btnH
    );
}

void Menu::resetAnimations() {
    m_animTime = 0.0f;
}

void Menu::update(float dt, sf::Vector2f mousePos, bool mouseDown) {
    m_animTime += dt;
    m_mouseDown = mouseDown;
    m_playHovered = m_playButtonBounds.contains(mousePos);
    m_restartHovered = m_restartButtonBounds.contains(mousePos);
}

bool Menu::isPlayClicked(sf::Vector2f mousePos) const {
    return m_playButtonBounds.contains(mousePos);
}

bool Menu::isRestartClicked(sf::Vector2f mousePos) const {
    return m_restartButtonBounds.contains(mousePos);
}

void Menu::drawButton(sf::RenderWindow& window,
                      const Assets& assets,
                      const sf::FloatRect& bounds,
                      const char* label,
                      bool hovered,
                      bool pressed,
                      sf::Color baseColor) const {
    const float pressOffset = (hovered && pressed) ? 3.0f : 0.0f;

    sf::RectangleShape shadow({bounds.width, bounds.height});
    shadow.setPosition(bounds.left, bounds.top + 5.0f);
    shadow.setFillColor(sf::Color(34, 28, 24, 200));
    window.draw(shadow);

    sf::RectangleShape box({bounds.width, bounds.height});
    box.setPosition(bounds.left, bounds.top + pressOffset);
    box.setFillColor(hovered ? sf::Color(
        static_cast<sf::Uint8>(std::min(255, baseColor.r + 22)),
        static_cast<sf::Uint8>(std::min(255, baseColor.g + 22)),
        static_cast<sf::Uint8>(std::min(255, baseColor.b + 22))
    ) : baseColor);
    box.setOutlineColor(sf::Color(255, 255, 255));
    box.setOutlineThickness(3.0f);
    window.draw(box);

    if (assets.hasFont()) {
        drawCenteredText(
            window,
            assets.getFont(),
            label,
            24,
            {bounds.left + bounds.width * 0.5f, bounds.top + bounds.height * 0.5f + pressOffset},
            sf::Color::White,
            sf::Color(34, 28, 24),
            2.5f
        );
    }
}

void Menu::drawStartMenu(sf::RenderWindow& window, const Assets& assets, int highScore) const {
    const float titleBob = std::sin(m_animTime * 3.2f) * 6.0f;

    if (assets.hasFont()) {
        drawCenteredText(
            window,
            assets.getFont(),
            "FLAPPY BIRD",
            44,
            {m_windowWidth * 0.5f, 152.0f + titleBob},
            sf::Color(255, 232, 86),
            sf::Color(38, 28, 24),
            4.5f
        );

        drawCenteredText(
            window,
            assets.getFont(),
            "SPACE OR CLICK TO FLAP",
            17,
            {m_windowWidth * 0.5f, 224.0f},
            sf::Color::White,
            sf::Color(38, 28, 24),
            2.0f
        );

        if (highScore > 0) {
            drawCenteredText(
                window,
                assets.getFont(),
                "BEST: " + std::to_string(highScore),
                20,
                {m_windowWidth * 0.5f, 384.0f},
                sf::Color(255, 246, 178),
                sf::Color(38, 28, 24),
                2.5f
            );
        }
    }

    drawButton(
        window,
        assets,
        m_playButtonBounds,
        "PLAY",
        m_playHovered,
        m_mouseDown,
        sf::Color(86, 198, 72)
    );
}

void Menu::drawGameOver(sf::RenderWindow& window, const Assets& assets, const Score& score) const {
    sf::RectangleShape dim({m_windowWidth, m_windowHeight});
    dim.setFillColor(sf::Color(0, 0, 0, 72));
    window.draw(dim);

    const float pop = std::min(1.0f, m_animTime / 0.18f);
    const float slideOffset = (1.0f - pop) * 24.0f;

    if (assets.hasFont()) {
        drawCenteredText(
            window,
            assets.getFont(),
            "GAME OVER",
            42,
            {m_windowWidth * 0.5f, 152.0f - slideOffset},
            sf::Color(255, 128, 64),
            sf::Color(38, 28, 24),
            4.5f
        );
    }

    // Scoreboard card
    const float cardW = 310.0f;
    const float cardH = 156.0f;
    const float cardX = (m_windowWidth - cardW) * 0.5f;
    const float cardY = 224.0f + slideOffset;

    sf::RectangleShape cardShadow({cardW, cardH});
    cardShadow.setPosition(cardX + 4.0f, cardY + 6.0f);
    cardShadow.setFillColor(sf::Color(34, 28, 24, 150));
    window.draw(cardShadow);

    sf::RectangleShape card({cardW, cardH});
    card.setPosition(cardX, cardY);
    card.setFillColor(sf::Color(222, 212, 146));
    card.setOutlineColor(sf::Color(84, 58, 36));
    card.setOutlineThickness(4.0f);
    window.draw(card);

    // Medal circle on the left of the card
    const int pts = score.getCurrent();
    sf::Color medalColor(168, 158, 122);
    if (pts >= 40) {
        medalColor = sf::Color(226, 242, 255); // Platinum
    } else if (pts >= 30) {
        medalColor = sf::Color(248, 206, 56);  // Gold
    } else if (pts >= 20) {
        medalColor = sf::Color(214, 220, 228); // Silver
    } else if (pts >= 10) {
        medalColor = sf::Color(206, 128, 66);  // Bronze
    }

    sf::CircleShape medal(28.0f);
    medal.setPosition(cardX + 28.0f, cardY + 52.0f);
    medal.setFillColor(medalColor);
    medal.setOutlineColor(sf::Color(112, 86, 52));
    medal.setOutlineThickness(3.0f);
    window.draw(medal);

    if (assets.hasFont()) {
        drawCenteredText(
            window,
            assets.getFont(),
            "MEDAL",
            14,
            {cardX + 56.0f, cardY + 32.0f},
            sf::Color(178, 108, 48),
            sf::Color::Transparent,
            0.0f
        );

        drawCenteredText(
            window,
            assets.getFont(),
            "SCORE",
            15,
            {cardX + 224.0f, cardY + 30.0f},
            sf::Color(178, 108, 48),
            sf::Color::Transparent,
            0.0f
        );
        drawCenteredText(
            window,
            assets.getFont(),
            std::to_string(score.getCurrent()),
            28,
            {cardX + 224.0f, cardY + 60.0f},
            sf::Color::White,
            sf::Color(38, 28, 24),
            2.5f
        );

        drawCenteredText(
            window,
            assets.getFont(),
            "BEST",
            15,
            {cardX + 224.0f, cardY + 98.0f},
            sf::Color(178, 108, 48),
            sf::Color::Transparent,
            0.0f
        );
        drawCenteredText(
            window,
            assets.getFont(),
            std::to_string(score.getHighScore()),
            28,
            {cardX + 224.0f, cardY + 128.0f},
            sf::Color(255, 232, 86),
            sf::Color(38, 28, 24),
            2.5f
        );
    }

    drawButton(
        window,
        assets,
        m_restartButtonBounds,
        "RESTART",
        m_restartHovered,
        m_mouseDown,
        sf::Color(238, 138, 46)
    );
}

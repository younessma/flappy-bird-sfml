#include "../include/Score.h"
#include "../include/Assets.h"

#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <string>

Score::Score() {
    loadHighScore();
}

void Score::reset() {
    m_current = 0;
}

void Score::increment() {
    ++m_current;
    m_highScore = std::max(m_highScore, m_current);
}

int Score::getCurrent() const {
    return m_current;
}

int Score::getHighScore() const {
    return m_highScore;
}

std::string Score::getSavePath() const {
    const char* home = std::getenv("HOME");
    if (home != nullptr && home[0] != '\0') {
        return std::string(home) + "/.flappy_bird_highscore";
    }
    return "highscore.dat";
}

void Score::loadHighScore() {
    std::ifstream file(getSavePath());
    if (file.is_open()) {
        int loaded = 0;
        if (file >> loaded && loaded >= 0) {
            m_highScore = loaded;
        }
    }
}

void Score::saveHighScore() {
    m_highScore = std::max(m_highScore, m_current);
    std::ofstream file(getSavePath(), std::ios::trunc);
    if (file.is_open()) {
        file << m_highScore << '\n';
    }
}

void Score::drawInGame(sf::RenderWindow& window, const Assets& assets, float windowWidth) const {
    if (!assets.hasFont()) return;

    const std::string textStr = std::to_string(m_current);

    sf::Text shadow(textStr, assets.getFont(), 52);
    shadow.setFillColor(sf::Color(24, 24, 24, 200));
    const sf::FloatRect bounds = shadow.getLocalBounds();
    shadow.setOrigin(bounds.left + bounds.width * 0.5f, bounds.top);
    shadow.setPosition(windowWidth * 0.5f + 3.0f, 35.0f);
    window.draw(shadow);

    sf::Text scoreText(textStr, assets.getFont(), 52);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setOutlineColor(sf::Color(30, 30, 30));
    scoreText.setOutlineThickness(3.0f);
    scoreText.setOrigin(bounds.left + bounds.width * 0.5f, bounds.top);
    scoreText.setPosition(windowWidth * 0.5f, 32.0f);
    window.draw(scoreText);
}

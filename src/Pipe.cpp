#include "../include/Pipe.h"

#include <algorithm>

Pipe::Pipe(float startX,
           float gapCenterY,
           float gapHeight,
           float groundY,
           const sf::Texture& bodyTexture,
           const sf::Texture& capTexture)
    : m_x(startX),
      m_gapCenterY(gapCenterY),
      m_gapHeight(gapHeight),
      m_groundY(groundY),
      m_bodyTexture(&bodyTexture),
      m_capTexture(&capTexture) {}

void Pipe::update(float dt, float speed) {
    m_x -= speed * dt;
}

bool Pipe::tryScore(float birdX) {
    if (!m_scored && birdX > m_x) {
        m_scored = true;
        return true;
    }
    return false;
}

bool Pipe::isOffScreen() const {
    const float capWidth = static_cast<float>(m_capTexture->getSize().x) * SCALE;
    return (m_x + capWidth * 0.5f) < -12.0f;
}

sf::FloatRect Pipe::getTopHitbox() const {
    const float bodyWidth = static_cast<float>(m_bodyTexture->getSize().x) * SCALE;
    const float topEdge = m_gapCenterY - m_gapHeight * 0.5f;
    return sf::FloatRect(
        m_x - bodyWidth * 0.5f,
        -200.0f,
        bodyWidth,
        topEdge + 200.0f
    );
}

sf::FloatRect Pipe::getBottomHitbox() const {
    const float bodyWidth = static_cast<float>(m_bodyTexture->getSize().x) * SCALE;
    const float bottomEdge = m_gapCenterY + m_gapHeight * 0.5f;
    return sf::FloatRect(
        m_x - bodyWidth * 0.5f,
        bottomEdge,
        bodyWidth,
        std::max(0.0f, m_groundY - bottomEdge)
    );
}

void Pipe::draw(sf::RenderWindow& window) const {
    const sf::Vector2u bodyTexSize = m_bodyTexture->getSize();
    const sf::Vector2u capTexSize = m_capTexture->getSize();

    const float bodyWidth = static_cast<float>(bodyTexSize.x) * SCALE;
    const float capWidth = static_cast<float>(capTexSize.x) * SCALE;
    const float capHeight = static_cast<float>(capTexSize.y) * SCALE;

    const float topEdge = m_gapCenterY - m_gapHeight * 0.5f;
    const float bottomEdge = m_gapCenterY + m_gapHeight * 0.5f;

    // Top pipe body
    const float topBodyHeight = std::max(0.0f, topEdge - capHeight);
    if (topBodyHeight > 0.0f) {
        sf::Sprite topBody(*m_bodyTexture);
        topBody.setScale(SCALE, SCALE);
        topBody.setTextureRect(sf::IntRect(
            0,
            0,
            static_cast<int>(bodyTexSize.x),
            static_cast<int>(topBodyHeight / SCALE) + 1
        ));
        topBody.setPosition(m_x - bodyWidth * 0.5f, 0.0f);
        window.draw(topBody);
    }

    // Top pipe cap
    {
        sf::Sprite topCap(*m_capTexture);
        topCap.setScale(SCALE, SCALE);
        topCap.setPosition(m_x - capWidth * 0.5f, topEdge - capHeight);
        window.draw(topCap);
    }

    // Bottom pipe body
    const float bottomBodyTop = bottomEdge + capHeight;
    const float bottomBodyHeight = std::max(0.0f, m_groundY - bottomBodyTop);
    if (bottomBodyHeight > 0.0f) {
        sf::Sprite bottomBody(*m_bodyTexture);
        bottomBody.setScale(SCALE, SCALE);
        bottomBody.setTextureRect(sf::IntRect(
            0,
            0,
            static_cast<int>(bodyTexSize.x),
            static_cast<int>(bottomBodyHeight / SCALE) + 1
        ));
        bottomBody.setPosition(m_x - bodyWidth * 0.5f, bottomBodyTop);
        window.draw(bottomBody);
    }

    // Bottom pipe cap
    {
        sf::Sprite bottomCap(*m_capTexture);
        bottomCap.setScale(SCALE, SCALE);
        bottomCap.setPosition(m_x - capWidth * 0.5f, bottomEdge);
        window.draw(bottomCap);
    }
}

#include "../include/Bird.h"

#include <algorithm>
#include <cmath>

namespace {
constexpr float GRAVITY = 1480.0f;
constexpr float JUMP_VELOCITY = -435.0f;
constexpr float MAX_FALL_SPEED = 640.0f;
constexpr float SPRITE_SCALE = 3.0f;
constexpr float CEILING_Y = 18.0f;
} // namespace

Bird::Bird(const std::array<sf::Texture, 3>& frames)
    : m_frames(frames) {}

void Bird::reset(sf::Vector2f pos) {
    m_position = pos;
    m_baseIdleY = pos.y;
    m_velocityY = 0.0f;
    m_rotation = 0.0f;
    m_animTimer = 0.0f;
    m_idleTime = 0.0f;
    m_frameIndex = 1;
    m_alive = true;
}

void Bird::jump() {
    if (!m_alive) return;
    m_velocityY = JUMP_VELOCITY;
    m_rotation = -26.0f;
    m_frameIndex = 0;
    m_animTimer = 0.0f;
}

void Bird::kill() {
    m_alive = false;
    if (m_velocityY < 0.0f) {
        m_velocityY = 0.0f;
    }
}

void Bird::updateIdle(float dt) {
    m_idleTime += dt;
    m_position.y = m_baseIdleY + std::sin(m_idleTime * 4.2f) * 8.0f;
    m_rotation = 0.0f;

    m_animTimer += dt;
    if (m_animTimer >= 0.12f) {
        m_animTimer = 0.0f;
        m_frameIndex = (m_frameIndex + 1) % m_frames.size();
    }
}

void Bird::update(float dt, float groundY) {
    m_velocityY = std::min(MAX_FALL_SPEED, m_velocityY + GRAVITY * dt);
    m_position.y += m_velocityY * dt;

    if (m_position.y < CEILING_Y) {
        m_position.y = CEILING_Y;
        if (m_velocityY < 0.0f) {
            m_velocityY = 0.0f;
        }
    }

    const float maxCenterY = groundY - 18.0f;
    if (m_position.y >= maxCenterY) {
        m_position.y = maxCenterY;
        m_velocityY = 0.0f;
    }

    if (m_velocityY < 120.0f) {
        m_rotation = std::max(-26.0f, m_rotation - 180.0f * dt);
    } else {
        const float t = std::min(1.0f, (m_velocityY - 120.0f) / 420.0f);
        m_rotation = std::min(90.0f, -26.0f + t * 116.0f);
    }

    if (m_alive) {
        m_animTimer += dt;
        if (m_animTimer >= 0.09f) {
            m_animTimer = 0.0f;
            m_frameIndex = (m_frameIndex + 1) % m_frames.size();
        }
    } else {
        m_frameIndex = 1;
    }
}

sf::FloatRect Bird::getHitbox() const {
    constexpr float hitboxW = 34.0f;
    constexpr float hitboxH = 24.0f;
    return sf::FloatRect(
        m_position.x - hitboxW * 0.5f,
        m_position.y - hitboxH * 0.5f,
        hitboxW,
        hitboxH
    );
}

sf::Vector2f Bird::getPosition() const {
    return m_position;
}

void Bird::draw(sf::RenderWindow& window) const {
    const sf::Texture& tex = m_frames[m_frameIndex];
    sf::Sprite sprite(tex);
    const sf::Vector2u size = tex.getSize();
    sprite.setOrigin(static_cast<float>(size.x) * 0.5f, static_cast<float>(size.y) * 0.5f);
    sprite.setScale(SPRITE_SCALE, SPRITE_SCALE);
    sprite.setPosition(m_position);
    sprite.setRotation(m_rotation);
    window.draw(sprite);
}

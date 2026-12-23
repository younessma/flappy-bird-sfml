#ifndef BIRD_H
#define BIRD_H

#include <SFML/Graphics.hpp>
#include <array>

class Bird {
public:
    explicit Bird(const std::array<sf::Texture, 3>& frames);

    void reset(sf::Vector2f pos);
    void jump();
    void kill();

    void updateIdle(float dt);
    void update(float dt, float groundY);

    sf::FloatRect getHitbox() const;
    sf::Vector2f getPosition() const;
    void draw(sf::RenderWindow& window) const;

private:
    const std::array<sf::Texture, 3>& m_frames;
    sf::Vector2f m_position{135.0f, 305.0f};
    float m_baseIdleY = 305.0f;
    float m_velocityY = 0.0f;
    float m_rotation = 0.0f;
    float m_animTimer = 0.0f;
    float m_idleTime = 0.0f;
    std::size_t m_frameIndex = 1;
    bool m_alive = true;
};

#endif // BIRD_H

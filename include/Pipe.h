#ifndef PIPE_H
#define PIPE_H

#include <SFML/Graphics.hpp>

class Pipe {
public:
    Pipe(float startX,
         float gapCenterY,
         float gapHeight,
         float groundY,
         const sf::Texture& bodyTexture,
         const sf::Texture& capTexture);

    void update(float dt, float speed);
    bool tryScore(float birdX);
    bool isOffScreen() const;

    sf::FloatRect getTopHitbox() const;
    sf::FloatRect getBottomHitbox() const;
    void draw(sf::RenderWindow& window) const;

private:
    float m_x;
    float m_gapCenterY;
    float m_gapHeight;
    float m_groundY;
    const sf::Texture* m_bodyTexture;
    const sf::Texture* m_capTexture;
    bool m_scored = false;

    static constexpr float SCALE = 3.0f;
};

#endif // PIPE_H

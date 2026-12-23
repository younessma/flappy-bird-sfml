#ifndef SCORE_H
#define SCORE_H

#include <SFML/Graphics.hpp>
#include <string>

class Assets;

class Score {
public:
    Score();

    void reset();
    void increment();

    int getCurrent() const;
    int getHighScore() const;
    void saveHighScore();

    void drawInGame(sf::RenderWindow& window, const Assets& assets, float windowWidth) const;

private:
    void loadHighScore();
    std::string getSavePath() const;

    int m_current = 0;
    int m_highScore = 0;
};

#endif // SCORE_H

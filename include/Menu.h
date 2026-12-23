#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>

class Assets;
class Score;

class Menu {
public:
    Menu(float windowWidth, float windowHeight);

    void resetAnimations();
    void update(float dt, sf::Vector2f mousePos, bool mouseDown);

    bool isPlayClicked(sf::Vector2f mousePos) const;
    bool isRestartClicked(sf::Vector2f mousePos) const;

    void drawStartMenu(sf::RenderWindow& window, const Assets& assets, int highScore) const;
    void drawGameOver(sf::RenderWindow& window, const Assets& assets, const Score& score) const;

private:
    void drawButton(sf::RenderWindow& window,
                    const Assets& assets,
                    const sf::FloatRect& bounds,
                    const char* label,
                    bool hovered,
                    bool pressed,
                    sf::Color baseColor) const;

    float m_windowWidth;
    float m_windowHeight;
    float m_animTime = 0.0f;

    sf::FloatRect m_playButtonBounds;
    sf::FloatRect m_restartButtonBounds;

    bool m_playHovered = false;
    bool m_restartHovered = false;
    bool m_mouseDown = false;
};

#endif // MENU_H

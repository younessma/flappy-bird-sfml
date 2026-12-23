#ifndef GAME_H
#define GAME_H

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <random>
#include <vector>

#include "Assets.h"
#include "Bird.h"
#include "Menu.h"
#include "Pipe.h"
#include "Score.h"

enum class GameState {
    MENU,
    PLAYING,
    GAME_OVER
};

class Game {
public:
    static constexpr unsigned int WINDOW_WIDTH = 480;
    static constexpr unsigned int WINDOW_HEIGHT = 708;
    static constexpr float GROUND_Y = 600.0f;

    Game();
    void run();

private:
    void processEvents();
    void update(float dt);
    void render();
    void drawBackground() const;

    void startNewGame();
    void spawnPipe();
    void checkCollisions();
    void triggerGameOver();

    float computeCurrentPipeSpeed() const;
    float computeCurrentGapHeight() const;

    mutable sf::RenderWindow m_window;
    GameState m_state = GameState::MENU;

    Assets m_assets;
    Bird m_bird;
    Menu m_menu;
    Score m_score;
    std::vector<Pipe> m_pipes;

    sf::Sound m_jumpSound;
    sf::Sound m_scoreSound;
    sf::Sound m_hitSound;

    std::mt19937 m_rng;

    float m_cloudOffset = 0.0f;
    float m_groundOffset = 0.0f;
    float m_lastGapCenterY = 300.0f;
    float m_distanceSinceLastPipe = 0.0f;
    float m_flashAlpha = 0.0f;
};

#endif // GAME_H

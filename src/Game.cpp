//
//  flappybird.cpp
//  Files.xcfilescontainer
//
//  Created by YOUNESS ELMOURABIT on 23/12/2026.
//

#include "../include/Game.h"

#include <algorithm>
#include <array>
#include <cmath>

Game::Game()
    : m_window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
               "Flappy Bird Arcade - C++ / SFML",
               sf::Style::Titlebar | sf::Style::Close),
      m_bird(m_assets.getBirdFrames()),
      m_menu(static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)),
      m_rng(std::random_device{}()) {
    m_window.setFramerateLimit(60);
    m_window.setKeyRepeatEnabled(false);

    // Génération en mémoire de toutes les textures et sons
    m_assets.loadAll();

    // Liaison des sons SFML aux tampons générés
    m_jumpSound.setBuffer(m_assets.getJumpSound());
    m_scoreSound.setBuffer(m_assets.getScoreSound());
    m_hitSound.setBuffer(m_assets.getHitSound());

    m_jumpSound.setVolume(65.0f);
    m_scoreSound.setVolume(75.0f);
    m_hitSound.setVolume(80.0f);

    m_bird.reset({135.0f, 305.0f});
}

void Game::run() {
    sf::Clock clock;

    while (m_window.isOpen()) {
        // Plafonne dt à 0.05s pour éviter les sauts de physique si la fenêtre est déplacée
        const float dt = std::min(clock.restart().asSeconds(), 0.05f);

        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event event{};
    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_window.close();
            continue;
        }

        const bool isSpacePressed =
            event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space;
        const bool isEnterPressed =
            event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter;
        const bool isMouseClick =
            event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left;

        if (m_state == GameState::MENU) {
            if (isSpacePressed || isEnterPressed) {
                startNewGame();
                m_bird.jump();
                m_jumpSound.play();
            } else if (isMouseClick) {
                const sf::Vector2f mousePos = m_window.mapPixelToCoords(
                    {event.mouseButton.x, event.mouseButton.y}
                );
                if (m_menu.isPlayClicked(mousePos)) {
                    startNewGame();
                    m_bird.jump();
                    m_jumpSound.play();
                }
            }
        } else if (m_state == GameState::PLAYING) {
            if (isSpacePressed || isMouseClick) {
                m_bird.jump();
                m_jumpSound.play();
            }
        } else if (m_state == GameState::GAME_OVER) {
            if (isSpacePressed || isEnterPressed) {
                startNewGame();
            } else if (isMouseClick) {
                const sf::Vector2f mousePos = m_window.mapPixelToCoords(
                    {event.mouseButton.x, event.mouseButton.y}
                );
                if (m_menu.isRestartClicked(mousePos)) {
                    startNewGame();
                }
            }
        }
    }
}

void Game::startNewGame() {
    m_pipes.clear();
    m_score.reset();
    m_bird.reset({135.0f, 305.0f});
    m_lastGapCenterY = 300.0f;
    m_distanceSinceLastPipe = 180.0f; // Premier tuyau apparaît rapidement
    m_flashAlpha = 0.0f;
    m_menu.resetAnimations();
    m_state = GameState::PLAYING;
}

float Game::computeCurrentPipeSpeed() const {
    // Vitesse initiale 185 px/s, progression fluide plafonnée à 315 px/s
    const float bonus = std::min(130.0f, static_cast<float>(m_score.getCurrent()) * 3.5f);
    return 185.0f + bonus;
}

float Game::computeCurrentGapHeight() const {
    // Ouverture confortable au départ (166 px), se resserre graduellement jusqu'à 126 px
    return std::max(126.0f, 166.0f - static_cast<float>(m_score.getCurrent()) * 1.1f);
}

void Game::spawnPipe() {
    const float gapHeight = computeCurrentGapHeight();
    const float margin = 76.0f + gapHeight * 0.5f;
    const float minCenter = margin;
    const float maxCenter = GROUND_Y - margin;

    // Variation bornée par rapport au tuyau précédent pour garantir l'accessibilité
    const float maxStepY = 175.0f;
    const float low = std::max(minCenter, m_lastGapCenterY - maxStepY);
    const float high = std::min(maxCenter, m_lastGapCenterY + maxStepY);

    std::uniform_real_distribution<float> dist(low, high);
    const float gapCenterY = dist(m_rng);
    m_lastGapCenterY = gapCenterY;

    m_pipes.emplace_back(
        static_cast<float>(WINDOW_WIDTH) + 24.0f,
        gapCenterY,
        gapHeight,
        GROUND_Y,
        m_assets.getPipeBodyTexture(),
        m_assets.getPipeCapTexture()
    );
}

void Game::checkCollisions() {
    const sf::FloatRect birdBox = m_bird.getHitbox();

    // Collision avec le sol
    if (birdBox.top + birdBox.height >= GROUND_Y) {
        triggerGameOver();
        return;
    }

    // Collision avec les tuyaux
    for (const auto& pipe : m_pipes) {
        if (birdBox.intersects(pipe.getTopHitbox()) ||
            birdBox.intersects(pipe.getBottomHitbox())) {
            triggerGameOver();
            return;
        }
    }
}

void Game::triggerGameOver() {
    if (m_state == GameState::GAME_OVER) return;

    m_state = GameState::GAME_OVER;
    m_bird.kill();
    m_hitSound.play();
    m_score.saveHighScore();
    m_flashAlpha = 180.0f;
    m_menu.resetAnimations();
}

void Game::update(float dt) {
    const sf::Vector2f mousePos = m_window.mapPixelToCoords(sf::Mouse::getPosition(m_window));
    const bool mouseDown = sf::Mouse::isButtonPressed(sf::Mouse::Left);

    if (m_flashAlpha > 0.0f) {
        m_flashAlpha = std::max(0.0f, m_flashAlpha - 620.0f * dt);
    }

    if (m_state == GameState::MENU) {
        m_cloudOffset = std::fmod(m_cloudOffset + 22.0f * dt, static_cast<float>(WINDOW_WIDTH));
        m_groundOffset = std::fmod(m_groundOffset + 120.0f * dt, 72.0f);
        m_bird.updateIdle(dt);
        m_menu.update(dt, mousePos, mouseDown);
    } else if (m_state == GameState::PLAYING) {
        const float speed = computeCurrentPipeSpeed();

        m_cloudOffset = std::fmod(m_cloudOffset + 28.0f * dt, static_cast<float>(WINDOW_WIDTH));
        m_groundOffset = std::fmod(m_groundOffset + speed * dt, 72.0f);

        m_bird.update(dt, GROUND_Y);

        m_distanceSinceLastPipe += speed * dt;
        constexpr float PIPE_SPAWN_SPACING = 248.0f;
        if (m_distanceSinceLastPipe >= PIPE_SPAWN_SPACING) {
            m_distanceSinceLastPipe = 0.0f;
            spawnPipe();
        }

        const float birdX = m_bird.getPosition().x;
        for (auto& pipe : m_pipes) {
            pipe.update(dt, speed);
            if (pipe.tryScore(birdX)) {
                m_score.increment();
                m_scoreSound.play();
            }
        }

        // Nettoyage des tuyaux sortis de l'écran (RAII, sans fuite mémoire)
        m_pipes.erase(
            std::remove_if(m_pipes.begin(), m_pipes.end(),
                           [](const Pipe& p) { return p.isOffScreen(); }),
            m_pipes.end()
        );

        checkCollisions();
    } else if (m_state == GameState::GAME_OVER) {
        m_bird.update(dt, GROUND_Y);
        m_menu.update(dt, mousePos, mouseDown);
    }
}

void Game::drawBackground() const {
    // Dégradé ciel bleu rétro
    sf::VertexArray sky(sf::Quads, 4);
    sky[0] = sf::Vertex({0.0f, 0.0f}, sf::Color(56, 189, 248));
    sky[1] = sf::Vertex({static_cast<float>(WINDOW_WIDTH), 0.0f}, sf::Color(56, 189, 248));
    sky[2] = sf::Vertex({static_cast<float>(WINDOW_WIDTH), GROUND_Y}, sf::Color(186, 230, 253));
    sky[3] = sf::Vertex({0.0f, GROUND_Y}, sf::Color(186, 230, 253));
    m_window.draw(sky);

    // Nuages pixel art en parallaxe lente
    sf::Sprite cloud(m_assets.getCloudTexture());
    cloud.setScale(2.4f, 2.4f);

    const std::array<sf::Vector2f, 4> cloudSeeds = {{
        {40.0f, 88.0f},
        {210.0f, 146.0f},
        {360.0f, 74.0f},
        {490.0f, 170.0f}
    }};

    const float wrapWidth = static_cast<float>(WINDOW_WIDTH) + 140.0f;
    for (const auto& seed : cloudSeeds) {
        float x = std::fmod(seed.x - m_cloudOffset + wrapWidth * 2.0f, wrapWidth) - 110.0f;
        cloud.setPosition(x, seed.y);
        m_window.draw(cloud);
    }
}

void Game::render() {
    m_window.clear();

    drawBackground();

    // Tuyaux verts
    for (const auto& pipe : m_pipes) {
        pipe.draw(m_window);
    }

    // Sol défilant pixel art (3x échelle pour une bande nette de 108px)
    sf::Sprite ground(m_assets.getGroundTexture());
    ground.setScale(3.0f, 3.0f);
    ground.setTextureRect(sf::IntRect(
        static_cast<int>(m_groundOffset / 3.0f),
        0,
        static_cast<int>(WINDOW_WIDTH / 3.0f) + 24,
        36
    ));
    ground.setPosition(0.0f, GROUND_Y);
    m_window.draw(ground);

    // Oiseau
    m_bird.draw(m_window);

    // Interface selon l'état du jeu
    if (m_state == GameState::MENU) {
        m_menu.drawStartMenu(m_window, m_assets, m_score.getHighScore());
    } else if (m_state == GameState::PLAYING) {
        m_score.drawInGame(m_window, m_assets, static_cast<float>(WINDOW_WIDTH));
    } else if (m_state == GameState::GAME_OVER) {
        m_menu.drawGameOver(m_window, m_assets, m_score);
    }

    // Flash bref lors d'une collision
    if (m_flashAlpha > 0.0f) {
        sf::RectangleShape flash({static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)});
        flash.setFillColor(sf::Color(255, 255, 255, static_cast<sf::Uint8>(m_flashAlpha)));
        m_window.draw(flash);
    }

    m_window.display();
}


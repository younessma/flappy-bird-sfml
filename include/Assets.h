#ifndef ASSETS_H
#define ASSETS_H

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <array>

class Assets {
public:
    void loadAll();

    const std::array<sf::Texture, 3>& getBirdFrames() const;
    const sf::Texture& getPipeBodyTexture() const;
    const sf::Texture& getPipeCapTexture() const;
    const sf::Texture& getCloudTexture() const;
    const sf::Texture& getGroundTexture() const;

    const sf::SoundBuffer& getJumpSound() const;
    const sf::SoundBuffer& getScoreSound() const;
    const sf::SoundBuffer& getHitSound() const;

    const sf::Font& getFont() const;
    bool hasFont() const;

private:
    void generateBirdFrames();
    void generatePipeTextures();
    void generateCloudTexture();
    void generateGroundTexture();
    void generateSounds();
    void loadSystemFont();

    std::array<sf::Texture, 3> m_birdFrames;
    sf::Texture m_pipeBodyTexture;
    sf::Texture m_pipeCapTexture;
    sf::Texture m_cloudTexture;
    sf::Texture m_groundTexture;

    sf::SoundBuffer m_jumpSound;
    sf::SoundBuffer m_scoreSound;
    sf::SoundBuffer m_hitSound;

    sf::Font m_font;
    bool m_fontLoaded = false;
};

#endif // ASSETS_H

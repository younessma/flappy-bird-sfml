#include "../include/Assets.h"

#include <cmath>
#include <cstdint>
#include <vector>

namespace {
sf::Color pixelColor(char c) {
    switch (c) {
        case 'K': return sf::Color(38, 28, 26);
        case 'Y': return sf::Color(248, 210, 46);
        case 'L': return sf::Color(255, 240, 128);
        case 'O': return sf::Color(224, 136, 24);
        case 'W': return sf::Color(255, 255, 255);
        case 'B': return sf::Color(20, 20, 20);
        case 'R': return sf::Color(238, 86, 42);
        case 'C': return sf::Color(252, 248, 224);
        default:  return sf::Color::Transparent;
    }
}

sf::Image buildSpriteFromAscii(const std::array<const char*, 12>& rows, unsigned int width) {
    sf::Image img;
    img.create(width, static_cast<unsigned int>(rows.size()), sf::Color::Transparent);
    for (unsigned int y = 0; y < rows.size(); ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            img.setPixel(x, y, pixelColor(rows[y][x]));
        }
    }
    return img;
}
} // namespace

void Assets::loadAll() {
    generateBirdFrames();
    generatePipeTextures();
    generateCloudTexture();
    generateGroundTexture();
    generateSounds();
    loadSystemFont();
}

void Assets::generateBirdFrames() {
    // 17x12 pixel-art bird: wing up, wing mid, wing down
    const std::array<std::array<const char*, 12>, 3> framesAscii = {{
        {{
            "......KKKKKK.....",
            "....KKLLLLYYKK...",
            "...KLLYYYYKWKWK..",
            "..KLYYYYYYKWKBK..",
            ".KCKKYYYYYKWKWK..",
            "KCCCCKYYYYKKKKKK.",
            "KCCCKYYYYKRRRRRRK",
            ".KKKOOOOOKRKKKKK.",
            "..KOOOOOOOKRRRRK.",
            "...KKOOOOOOKKKK..",
            ".....KKKKKK......",
            "................."
        }},
        {{
            "......KKKKKK.....",
            "....KKLLLLYYKK...",
            "...KLLYYYYKWKWK..",
            "..KLYYYYYYKWKBK..",
            ".KLYYYYYYYKWKWK..",
            ".KCKKYYYYYKKKKKK.",
            "KCCCCKYYYKRRRRRRK",
            "KCCCCKOOOKRKKKKK.",
            ".KKKKOOOOOKRRRRK.",
            "...KKOOOOOOKKKK..",
            ".....KKKKKK......",
            "................."
        }},
        {{
            "......KKKKKK.....",
            "....KKLLLLYYKK...",
            "...KLLYYYYKWKWK..",
            "..KLYYYYYYKWKBK..",
            ".KLYYYYYYYKWKWK..",
            ".KLYYYYYYYKKKKKK.",
            ".KCKKYYYYKRRRRRRK",
            "KCCCCKOOOKRKKKKK.",
            "KCCCKOOOOOKRRRRK.",
            ".KKKOOOOOOOKKKK..",
            "....KKKKKKK......",
            "................."
        }}
    }};

    for (std::size_t i = 0; i < m_birdFrames.size(); ++i) {
        sf::Image img = buildSpriteFromAscii(framesAscii[i], 17);
        m_birdFrames[i].loadFromImage(img);
        m_birdFrames[i].setSmooth(false);
    }
}

void Assets::generatePipeTextures() {
    // Pipe body: 26x16 tileable
    {
        sf::Image img;
        img.create(26, 16, sf::Color::Transparent);
        for (unsigned int y = 0; y < 16; ++y) {
            for (unsigned int x = 0; x < 26; ++x) {
                sf::Color color(88, 196, 48);
                if (x == 0 || x == 25) {
                    color = sf::Color(32, 68, 20);
                } else if (x == 1 || x == 2) {
                    color = sf::Color(116, 224, 68);
                } else if (x >= 4 && x <= 7) {
                    color = sf::Color(158, 242, 102);
                } else if (x == 8) {
                    color = sf::Color(116, 224, 68);
                } else if (x >= 20 && x <= 23) {
                    color = sf::Color(62, 152, 32);
                } else if (x == 24) {
                    color = sf::Color(46, 118, 24);
                }
                img.setPixel(x, y, color);
            }
        }
        m_pipeBodyTexture.loadFromImage(img);
        m_pipeBodyTexture.setRepeated(true);
        m_pipeBodyTexture.setSmooth(false);
    }

    // Pipe cap: 30x12
    {
        sf::Image img;
        img.create(30, 12, sf::Color::Transparent);
        for (unsigned int y = 0; y < 12; ++y) {
            for (unsigned int x = 0; x < 30; ++x) {
                sf::Color color(92, 204, 52);
                if (x == 0 || x == 29 || y == 0 || y == 11) {
                    color = sf::Color(32, 68, 20);
                } else if (y == 1) {
                    color = sf::Color(158, 242, 102);
                } else if (y == 10) {
                    color = sf::Color(54, 138, 28);
                } else if (x == 1 || x == 2) {
                    color = sf::Color(124, 228, 76);
                } else if (x >= 4 && x <= 8) {
                    color = sf::Color(168, 246, 112);
                } else if (x >= 23 && x <= 27) {
                    color = sf::Color(62, 152, 32);
                } else if (x == 28) {
                    color = sf::Color(46, 118, 24);
                }
                img.setPixel(x, y, color);
            }
        }
        m_pipeCapTexture.loadFromImage(img);
        m_pipeCapTexture.setSmooth(false);
    }
}

void Assets::generateCloudTexture() {
    sf::Image img;
    img.create(40, 18, sf::Color::Transparent);

    auto fillCircle = [&](float cx, float cy, float r, sf::Color col) {
        for (unsigned int y = 0; y < 18; ++y) {
            for (unsigned int x = 0; x < 40; ++x) {
                const float dx = static_cast<float>(x) - cx;
                const float dy = static_cast<float>(y) - cy;
                if (dx * dx + dy * dy <= r * r) {
                    img.setPixel(x, y, col);
                }
            }
        }
    };

    const sf::Color shadowCol(214, 238, 252, 235);
    const sf::Color mainCol(252, 254, 255, 245);

    fillCircle(10.0f, 12.0f, 5.2f, shadowCol);
    fillCircle(18.0f, 9.0f, 6.8f, shadowCol);
    fillCircle(27.0f, 10.5f, 5.8f, shadowCol);
    fillCircle(32.0f, 13.0f, 4.2f, shadowCol);

    fillCircle(10.0f, 10.5f, 4.8f, mainCol);
    fillCircle(18.0f, 7.8f, 6.4f, mainCol);
    fillCircle(27.0f, 9.4f, 5.2f, mainCol);
    fillCircle(32.0f, 11.8f, 3.6f, mainCol);

    m_cloudTexture.loadFromImage(img);
    m_cloudTexture.setSmooth(false);
}

void Assets::generateGroundTexture() {
    // 24x36 seamless repeating ground tile (matches 72px wrap at 3x scale)
    sf::Image img;
    img.create(24, 36, sf::Color(222, 214, 148));

    for (unsigned int y = 0; y < 36; ++y) {
        for (unsigned int x = 0; x < 24; ++x) {
            if (y == 0) {
                img.setPixel(x, y, sf::Color(68, 124, 32));
            } else if (y == 1) {
                img.setPixel(x, y, sf::Color(156, 232, 84));
            } else if (y >= 2 && y <= 5) {
                const bool stripe = ((x + y) % 12) < 6;
                img.setPixel(x, y, stripe ? sf::Color(116, 208, 56) : sf::Color(92, 178, 42));
            } else if (y == 6) {
                img.setPixel(x, y, sf::Color(84, 132, 42));
            } else if (y == 7) {
                img.setPixel(x, y, sf::Color(198, 174, 108));
            } else {
                // Warm sandy soil with subtle pixel texture
                const unsigned int hash = (x * 73856093u) ^ (y * 19349663u);
                if (hash % 17 == 0) {
                    img.setPixel(x, y, sf::Color(204, 186, 120));
                } else if (hash % 23 == 0) {
                    img.setPixel(x, y, sf::Color(234, 224, 162));
                } else {
                    img.setPixel(x, y, sf::Color(222, 212, 146));
                }
            }
        }
    }

    m_groundTexture.loadFromImage(img);
    m_groundTexture.setRepeated(true);
    m_groundTexture.setSmooth(false);
}

void Assets::generateSounds() {
    constexpr unsigned int sampleRate = 44100;
    constexpr float twoPi = 6.28318530718f;

    // Jump: short upward chirp
    {
        const std::size_t count = static_cast<std::size_t>(sampleRate * 0.11f);
        std::vector<sf::Int16> samples(count);
        float phase = 0.0f;
        for (std::size_t i = 0; i < count; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(count);
            const float freq = 320.0f + 420.0f * t;
            phase += twoPi * freq / static_cast<float>(sampleRate);
            const float env = (1.0f - t) * (1.0f - t);
            const float wave = std::sin(phase) * 0.65f + std::sin(phase * 2.0f) * 0.20f;
            samples[i] = static_cast<sf::Int16>(wave * env * 22000.0f);
        }
        m_jumpSound.loadFromSamples(samples.data(), samples.size(), 1, sampleRate);
    }

    // Score: two-tone coin chime
    {
        const std::size_t count = static_cast<std::size_t>(sampleRate * 0.24f);
        std::vector<sf::Int16> samples(count);
        float phase = 0.0f;
        for (std::size_t i = 0; i < count; ++i) {
            const float sec = static_cast<float>(i) / static_cast<float>(sampleRate);
            const float t = static_cast<float>(i) / static_cast<float>(count);
            const float freq = (sec < 0.075f) ? 987.77f : 1318.51f;
            phase += twoPi * freq / static_cast<float>(sampleRate);
            const float env = std::exp(-t * 4.5f);
            const float wave = std::sin(phase);
            samples[i] = static_cast<sf::Int16>(wave * env * 24000.0f);
        }
        m_scoreSound.loadFromSamples(samples.data(), samples.size(), 1, sampleRate);
    }

    // Hit: punchy thud + noise burst
    {
        const std::size_t count = static_cast<std::size_t>(sampleRate * 0.20f);
        std::vector<sf::Int16> samples(count);
        float phase = 0.0f;
        std::uint32_t rngState = 0x12345678u;
        for (std::size_t i = 0; i < count; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(count);
            const float freq = 180.0f * (1.0f - 0.7f * t);
            phase += twoPi * freq / static_cast<float>(sampleRate);
            rngState = rngState * 1664525u + 1013904223u;
            const float noise = (static_cast<float>((rngState >> 16) & 0xFFFF) / 32768.0f) - 1.0f;
            const float env = std::exp(-t * 9.0f);
            const float wave = std::sin(phase) * 0.6f + noise * 0.4f;
            samples[i] = static_cast<sf::Int16>(wave * env * 28000.0f);
        }
        m_hitSound.loadFromSamples(samples.data(), samples.size(), 1, sampleRate);
    }
}

void Assets::loadSystemFont() {
    const std::array<const char*, 4> candidatePaths = {{
        "/System/Library/Fonts/Supplemental/Arial Black.ttf",
        "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
        "/System/Library/Fonts/SFNSRounded.ttf",
        "/System/Library/Fonts/Helvetica.ttc"
    }};

    for (const char* path : candidatePaths) {
        if (m_font.loadFromFile(path)) {
            m_fontLoaded = true;
            return;
        }
    }
    m_fontLoaded = false;
}

const std::array<sf::Texture, 3>& Assets::getBirdFrames() const {
    return m_birdFrames;
}

const sf::Texture& Assets::getPipeBodyTexture() const {
    return m_pipeBodyTexture;
}

const sf::Texture& Assets::getPipeCapTexture() const {
    return m_pipeCapTexture;
}

const sf::Texture& Assets::getCloudTexture() const {
    return m_cloudTexture;
}

const sf::Texture& Assets::getGroundTexture() const {
    return m_groundTexture;
}

const sf::SoundBuffer& Assets::getJumpSound() const {
    return m_jumpSound;
}

const sf::SoundBuffer& Assets::getScoreSound() const {
    return m_scoreSound;
}

const sf::SoundBuffer& Assets::getHitSound() const {
    return m_hitSound;
}

const sf::Font& Assets::getFont() const {
    return m_font;
}

bool Assets::hasFont() const {
    return m_fontLoaded;
}

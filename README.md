# Flappy Bird Arcade (C++ / SFML)

A retro Flappy Bird arcade game written in C++17 using SFML 2.6.

## Features
- Procedural in-memory pixel-art textures (animated bird, pipes, clouds, scrolling ground)
- Procedural in-memory retro sound effects (jump, score, hit)
- Dynamic difficulty scaling (pipe speed increases and gap narrows with score)
- Persistent high score (`~/.flappy_bird_highscore`)
- Start menu, live score HUD, and Game Over scoreboard with medal tiers

## Controls
- `Space` / `Enter` / Left Click: Start / Restart
- `Space` / Left Click: Flap

## Build & Run (macOS with SFML 2.6.2)
```sh
make
./flappybird
```
Or:
```sh
make run
```

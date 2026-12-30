# Flappy Bird in Qt

A Flappy Bird clone written in C++17 with Qt 6 Widgets.

Built with a teammate in Fall 2026 for CMPE 230 (Systems Programming) at Boğaziçi University.

| Ready | Playing | Game over |
|---|---|---|
| ![Ready](screenshots/ready.png) | ![Playing](screenshots/playing.png) | ![Game over](screenshots/over.png) |

## Features

- Game loop at about 60 FPS driven by `QTimer`, drawn with `QPainter`
- Gravity, flapping and smooth rotation based on velocity
- Randomly placed pipes and parallax scrolling
- Collision detection, score and best score for the session
- Bronze, silver and gold medals
- Ready, playing, paused and game over states

## Controls

| Key | Action |
|---|---|
| Space / W / Up / left click | Flap |
| P | Pause / resume |
| R | Restart |

## Build and run

Requires CMake 3.21+, a C++17 compiler and Qt 6 (Widgets).

```bash
cmake -S . -B build
cmake --build build
./build/flappybird
```

## Credits

Sprites and the starter template were provided by the course.

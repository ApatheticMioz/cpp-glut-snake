# Snake Game (OpenGL/GLUT)

A classic snake implementation in C++ using OpenGL/GLUT for rendering. The game includes a menu with difficulty selection, high-score tracking, and recent score history stored on disk.

## Features
- Real-time snake gameplay with wraparound movement.
- Menu flow with play, resume, difficulty selection, high score, and history panels.
- Three difficulty presets that adjust frame rate and obstacle density.
- Persistent score files: high score (highscore.txt) and last three scores (scores.txt).

## Requirements
- g++ with OpenGL/GLU and X11 development headers.
- freeglut, GLEW, and FreeImage development libraries.
- On Debian/Ubuntu, install via [install-libraries.sh](install-libraries.sh) or manually: `sudo apt-get install freeglut3-dev glew-utils libglew-dev libfreeimage-dev`.

## Build
From the repository root:

1. Install dependencies (see above).
2. Compile: `make` (builds the `game-release` binary).
3. Clean artifacts: `make clean`.

The [Makefile](Makefile) links against GLUT, GLU/GL, X11, and FreeImage.

## Run
Execute the built binary from the project root with an available X server:

```
./game-release
```

## Controls
- Arrow keys: Move snake; navigate menu options and difficulty slider.
- Enter: Select highlighted menu option or confirm dialogs.
- Esc: Back to menu or exit from the menu.
- P: Return to menu during gameplay.

## Project layout
- [game-release.cpp](game-release.cpp): Main game loop, state machine, rendering, input handling.
- [util.cpp](util.cpp) / [util.h](util.h): OpenGL drawing helpers and color definitions.
- [Makefile](Makefile): Build rules for the native binary.
- [install-libraries.sh](install-libraries.sh): Convenience installer for Debian/Ubuntu dependencies.
- [scores.txt](scores.txt), [highscore.txt](highscore.txt): Saved score data used at runtime.

## Notes
- No automated tests are included; validate changes by building and running the game.
- The game opens a GLUT window; ensure graphics drivers and X11 are available (use WSLg or a desktop Linux session).

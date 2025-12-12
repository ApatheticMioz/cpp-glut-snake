# OpenGL Snake Game

A classic snake game implementation in C++ using OpenGL/GLUT for rendering. Features a full menu system, multiple difficulty levels, obstacle generation, and persistent score tracking.

> **Status:** Archived / Refactored

## Features

- Real-time snake gameplay with wraparound movement
- Complete menu system with:
  - Start/Resume game
  - Difficulty selection
  - High score display
  - Game history (last 3 scores)
- Three difficulty presets:
  - **Easy:** 5 FPS, 1 obstacle set
  - **Hard:** 15 FPS, 2 obstacle sets
  - **Insane:** 30 FPS, 3 obstacle sets
- Dynamic obstacle generation (lines, U-shapes, L-shapes, Z-shapes)
- Regular food and super food pickups
- Persistent score files saved to disk

## Project Structure

```
.
├── game-release.cpp    # Main game loop, state machine, rendering, input
├── util.cpp            # OpenGL drawing helpers (shapes, text, colors)
├── util.h              # Header file with color definitions and function declarations
├── Makefile            # Build rules for native binary
├── install-libraries.sh # Dependency installer for Debian/Ubuntu
├── scores.txt          # Last 3 game scores (runtime data)
└── highscore.txt       # All-time high score (runtime data)
```

## Requirements

- g++ compiler with C++11 support
- OpenGL and GLU development headers
- freeglut3 development libraries
- GLEW development libraries
- FreeImage development libraries
- X11 development libraries (Linux)

## Installation

### Debian/Ubuntu

```bash
# Option 1: Use the provided script
./install-libraries.sh

# Option 2: Manual installation
sudo apt-get install freeglut3-dev glew-utils libglew-dev libfreeimage-dev
```

### Build

```bash
# Compile the game
make

# Clean build artifacts
make clean
```

## Usage

Run the game from the project root with an X server available:

```bash
./game-release
```

## Controls

| Key | Action |
|-----|--------|
| Arrow Keys | Move snake / Navigate menus |
| Enter | Select menu option / Confirm |
| Esc | Back to menu / Exit game |
| P | Pause and return to menu |

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Contributing

Contributions are welcome! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

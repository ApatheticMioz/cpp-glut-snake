# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/).

## [1.0.0] - Initial Archival Release

### Added
- Classic snake gameplay with wraparound movement
- Menu system with play, resume, difficulty selection, high score, and history panels
- Three difficulty presets (Easy, Hard, Insane) adjusting frame rate and obstacle density
- Persistent score tracking via `highscore.txt` and `scores.txt`
- OpenGL/GLUT rendering with custom drawing utilities
- Installation script for Debian/Ubuntu dependencies

### Project Structure
- `game-release.cpp` - Main game loop, state machine, rendering, input handling
- `util.cpp` / `util.h` - OpenGL drawing helpers and color definitions
- `Makefile` - Build rules for native binary compilation
- `install-libraries.sh` - Convenience installer for dependencies

### Documentation
- Comprehensive README with build and run instructions
- MIT License
- Contributing guidelines
- EditorConfig for consistent code style

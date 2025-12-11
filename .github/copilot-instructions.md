# Copilot Instructions

## Project summary
- Single-binary C++ OpenGL/GLUT snake game; main loop and GLUT callbacks live in game-release.cpp and depend on utility drawing helpers in util.cpp/util.h.
- Build artifacts are native executables; assets/data are small text files (scores.txt, highscore.txt).

## Build
- Dependencies: g++, OpenGL/GLU, GLUT (freeglut), X11, FreeImage, and GLEW headers; Debian/Ubuntu installs via `install-libraries.sh`.
- Build from repo root: `make` (produces `game-release`).
- Clean: `make clean`.

## Run/Test
- Run locally with an available X server: `./game-release`.
- No automated tests; verify by launching the game, navigating the menu, and playing a short session.

## Notes
- Keep util.h and util.cpp signatures in sync; game-release.cpp includes util.h directly.
- Score persistence uses scores.txt and highscore.txt in the working directory.

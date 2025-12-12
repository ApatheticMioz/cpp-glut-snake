# Contributing to OpenGL Snake Game

Thank you for your interest in contributing to this project! This document provides guidelines and instructions for contributing.

## Getting Started

1. Fork the repository
2. Clone your fork locally
3. Set up the development environment (see README.md for dependencies)
4. Create a new branch for your feature or bug fix

## Development Setup

### Prerequisites

- g++ compiler with C++11 support or later
- OpenGL/GLU development headers
- freeglut3 development libraries
- GLEW development libraries
- FreeImage development libraries
- X11 development libraries (Linux)

### Building

```bash
# Install dependencies (Debian/Ubuntu)
./install-libraries.sh

# Build the project
make

# Clean build artifacts
make clean
```

## Making Changes

1. Create a descriptive branch name: `feature/your-feature` or `fix/bug-description`
2. Make your changes in small, focused commits
3. Write clear commit messages
4. Test your changes by building and running the game
5. Ensure your code follows the existing style

## Code Style

- Use consistent indentation (tabs for this project)
- Follow existing naming conventions in the codebase
- Comment complex logic when necessary
- Keep functions focused and reasonably sized

## Submitting Changes

1. Push your changes to your fork
2. Create a Pull Request against the `main` branch
3. Provide a clear description of your changes
4. Reference any related issues

## Reporting Issues

When reporting issues, please include:

- A clear description of the problem
- Steps to reproduce the issue
- Your operating system and compiler version
- Any relevant error messages or screenshots

## Code of Conduct

- Be respectful and inclusive
- Provide constructive feedback
- Focus on the code, not the person

## Questions?

Feel free to open an issue for any questions about contributing.

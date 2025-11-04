# Breakout Game

## Description

A classic breakout game developed in C using the SDL2 library.
The player controls a paddle to bounce a ball and destroy all the bricks.

## Features

### Improvements made to the original code:

1. **Better organized and structured code**

   - Clear data structures (`Ball`, `Paddle`, `Brick`)
   - Well-separated and explicitly named functions
   - Organized and documented global variables

2. **Enhanced gameplay**

   - Functional life system (3 lives)
   - Score displayed on screen
   - Bricks with different resistance levels (different colors)
   - Bounce angle on paddle based on impact position
   - Victory detection when all bricks are destroyed

3. **Improved controls**

   - Support for arrow keys in addition to Q/D
   - SPACE to launch ball and restart after death
   - R for complete game reset
   - P for test mode (diagonal launch)
   - ESCAPE to quit

4. **Enhanced physics**

   - More precise collision with walls and paddle
   - More realistic bounces
   - Variable speed based on strike angle

5. **User interface**
   - Display of remaining lives (small circles in top left)
   - Distinctive colors for bricks based on their resistance
   - Game Over screen

## Compilation and Execution

### Using Makefile (Recommended)

```bash
# Check dependencies
make check-deps

# Build the game
make

# Build and run
make run

# Build debug version
make debug

# Run debug version
make run-debug

# Clean build files
make clean

# Show all available commands
make help
```

### Manual Compilation

```bash
# Compilation
gcc -o breakout main.c function.c -lSDL2 -lm

# Execution
./breakout
```

## Controls

- **Q / Left Arrow** : Move paddle left
- **D / Right Arrow** : Move paddle right
- **SPACE** : Launch ball / Restart after death
- **P** : Test mode (diagonal launch)
- **R** : Complete game reset
- **ESCAPE** : Quit game

## Code Structure

- `main.c` : Main game code
- `function.c` : SDL2 utility functions
- `function.h` : Function headers
- `Makefile` : Build automation

## Prerequisites

- SDL2 development libraries
- GCC compiler
- Linux/Unix system

### Installing SDL2 on Ubuntu/Debian:

```bash
sudo apt update
sudo apt install libsdl2-dev
```

### Installing SDL2 on Fedora/CentOS:

```bash
sudo dnf install SDL2-devel
# or
sudo yum install SDL2-devel
```

### Installing SDL2 on macOS:

```bash
brew install sdl2
```

## Makefile Commands

- `make` or `make all` : Build the release version
- `make debug` : Build debug version with debugging symbols
- `make run` : Build and run the game
- `make run-debug` : Build and run debug version
- `make clean` : Remove object files
- `make distclean` : Remove all generated files
- `make install` : Install to /usr/local/bin (requires sudo)
- `make uninstall` : Remove from /usr/local/bin (requires sudo)
- `make check-deps` : Check if dependencies are installed
- `make package` : Create source code package
- `make help` : Show all available commands

## Future Possible Improvements

1. Multiple level system
2. Power-ups (wider paddle, faster ball, etc.)
3. Sound effects
4. Better text display system
5. High score saving
6. Main menu
7. Different types of bricks (unbreakable, bonus, etc.)
8. Particle effects
9. Background music
10. Configuration file

## Technical Notes

The game uses a main loop at 60 FPS and handles SDL2 events for keyboard input.
Collisions are calculated using rectangular bounding boxes for bricks and paddle,
and circular detection for the ball.

## Contributing

Feel free to fork this project and submit pull requests for improvements!

## License

This project is open source. Feel free to use and modify as needed.

## Space Invaders

An academic arcade-shooter prototype written in C, using the educational `libTableauNoir` graphics library. The project explores graphical programming, game loops, keyboard input, collision detection and the use of C structures to represent game state.

### Features

- Player-controlled spaceship with horizontal movement and projectile firing.
- Formation of 55 aliens arranged in five rows, with horizontal movement and downward progression.
- Player and enemy projectile handling and collision checks.
- Shield rendering and damage states.
- Sprite-based rendering and a basic score/lives display.

### Controls

| Key | Action |
| --- | --- |
| Left / right arrow | Move the spaceship |
| Space | Fire a projectile |

### Project structure

| File / directory | Purpose |
| --- | --- |
| `projet.c` | Game loop, state structures, input, rendering and collision logic |
| `media/` | Images used by the graphical interface |

### Running locally

The project requires a C compiler and the course's `libTableauNoir` development library, including its header and appropriate linker flags. The library is not bundled in the repository.

The source uses relative image paths under `../media/`, so the executable is intended to be launched from a subdirectory of the repository, such as `build/`.

### Notes

This is an academic prototype, not a fully finished game. The score display and end-of-game handling are incomplete. A helper function for shield rendering contains inconsistent array indexing, and the source references `aliens_fond.png`, which is not included in the repository. These issues need to be resolved before a complete build and graphical test.

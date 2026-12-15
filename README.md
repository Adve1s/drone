# drone

A real-time physics simulation in C++ with raylib.

## Build and run
See [docs/build.md](docs/build.md). The executable is in `build/<preset>/app/`.

## Controls
SPACE - Hold for thrust of twice the box's weight, so the box accelerates upward.
H - Hover: hold for thrust equal to the box's weight, so the box keeps its current velocity.
B - Burn: thrust of twice the box's weight for exactly 1 s.
1-4 - Switch FPS cap (20, 60, 144, unlimited).

## Docs
- [Build](docs/build.md)
- [Game loop](docs/game_loop.md)
- [Conventions](docs/conventions.md)
- [Physics](docs/physics.md)

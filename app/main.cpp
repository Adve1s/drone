#include "sim/box.h"
#include "sim/vec2.h"
#include <raylib.h>

namespace {
Vector2 to_raylib(sim::Vec2 v) { return {static_cast<float>(v.x), static_cast<float>(v.y)}; }
} // namespace

int main() {
  // Initialization
  const int screen_width = 800;
  const int screen_height = 450;
  sim::Box box{.position = {.x = screen_width / 2.0, .y = screen_height / 2.0}};
  box.position.x -= box.size.x / 2.0;
  box.position.y -= box.size.y / 2.0;

  InitWindow(screen_width, screen_height, "");

  SetTargetFPS(60);

  // Main game loop
  while (!WindowShouldClose()) {
    double dt = GetFrameTime();
    sim::BoxCommand command{};

    // Update
    if (IsKeyDown(KEY_RIGHT)) {
      command.direction.x += 1.0;
    }
    if (IsKeyDown(KEY_LEFT)) {
      command.direction.x -= 1.0;
    }
    if (IsKeyDown(KEY_UP)) {
      command.direction.y -= 1.0;
    }
    if (IsKeyDown(KEY_DOWN)) {
      command.direction.y += 1.0;
    }

    box = sim::step(box, command, dt);

    // Draw
    BeginDrawing();

    ClearBackground(RAYWHITE);

    DrawRectangleV(to_raylib(box.position), to_raylib(box.size), MAROON);

    EndDrawing();
  }

  // De-Initialization
  CloseWindow();

  return 0;
}

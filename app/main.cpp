#include "sim/box.h"
#include "sim/timing.h"
#include "sim/vec2.h"
#include <format>
#include <raylib.h>

namespace {
inline constexpr double max_frame_time = 0.25;
Vector2 to_raylib(sim::Vec2 v) { return {static_cast<float>(v.x), static_cast<float>(v.y)}; }
sim::Vec2 interpolation(sim::Vec2 previous, sim::Vec2 current, double alpha) {
  sim::Vec2 result{.x = previous.x * (1 - alpha) + current.x * alpha,
                   .y = previous.y * (1 - alpha) + current.y * alpha};
  return result;
}
} // namespace

int main() {
  // Initialization
  const int screen_width = 800;
  const int screen_height = 450;
  sim::Box current{.position = {.x = screen_width / 2.0, .y = screen_height / 2.0}};
  current.position.x -= current.size.x / 2.0;
  current.position.y -= current.size.y / 2.0;
  sim::Box previous = current;

  InitWindow(screen_width, screen_height, "Simulation");

  SetTargetFPS(60);

  // Main game loop
  double accumulator = 0.0;
  int step_counter = 0;

  while (!WindowShouldClose()) {
    double frame_time = GetFrameTime();
    if (frame_time > max_frame_time) {
      frame_time = max_frame_time;
    }
    accumulator += frame_time;
    int steps_this_frame = 0;

    if (IsKeyPressed(KEY_ONE)) {
      SetTargetFPS(20);
    }
    if (IsKeyPressed(KEY_TWO)) {
      SetTargetFPS(60);
    }
    if (IsKeyPressed(KEY_THREE)) {
      SetTargetFPS(144);
    }
    if (IsKeyPressed(KEY_FOUR)) {
      SetTargetFPS(0);
    }

    // Get command
    sim::BoxCommand command{};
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

    // Move forward in simulation
    while (accumulator >= sim::fixed_dt) {
      previous = current;
      current = sim::step(current, command, sim::fixed_dt);
      accumulator -= sim::fixed_dt;
      step_counter++;
      steps_this_frame++;
    }

    // Draw
    BeginDrawing();

    ClearBackground(RAYWHITE);

    const double alpha = accumulator / sim::fixed_dt;

    sim::Vec2 draw_position = interpolation(previous.position, current.position, alpha);
    DrawRectangleV(to_raylib(draw_position), to_raylib(previous.size), MAROON);
    DrawFPS(10, 10);
    DrawText(std::format("Steps this frame: {}", steps_this_frame).c_str(), 10, 30, 20, DARKGRAY);
    DrawText(std::format("Simulation time: {:.2f}", step_counter * sim::fixed_dt).c_str(), 10, 50,
             20, DARKGRAY);
    EndDrawing();
  }

  // De-Initialization
  CloseWindow();

  return 0;
}

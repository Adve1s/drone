#include "sim/box.h"
#include "sim/timing.h"
#include "sim/vec2.h"
#include "sim/world.h"
#include <cmath>
#include <format>
#include <optional>
#include <raylib.h>
#include <string>

namespace {

constexpr double max_frame_time = 0.25; // seconds
constexpr int screen_width = 800;       // pixels
constexpr int screen_height = 450;      // pixels
constexpr double floor_margin = 20.0;   // pixels
constexpr double grid_spacing = 1.0;    // metres
constexpr double pixels_per_metre = 40.0;
constexpr double half_width_metres = screen_width / 2.0 / pixels_per_metre;
constexpr double top_metres = (screen_height - floor_margin) / pixels_per_metre;
constexpr int grid_lines_per_side = static_cast<int>(half_width_metres / grid_spacing);
constexpr int grid_lines_up = static_cast<int>(top_metres / grid_spacing);

Vector2 world_to_screen(sim::Vec2 v) {
  const double screen_x = screen_width / 2.0 + v.x * pixels_per_metre;
  const double screen_y = screen_height - floor_margin - v.y * pixels_per_metre;
  return {.x = static_cast<float>(screen_x), .y = static_cast<float>(screen_y)}; // pixels
}
Vector2 world_size_to_screen(sim::Vec2 v) {
  const double size_x = v.x * pixels_per_metre;
  const double size_y = v.y * pixels_per_metre;
  return {.x = static_cast<float>(size_x), .y = static_cast<float>(size_y)}; // pixels
}

sim::Vec2 interpolation(sim::Vec2 previous, sim::Vec2 current, double alpha) {
  const sim::Vec2 result{.x = previous.x * (1.0 - alpha) + current.x * alpha,
                         .y = previous.y * (1.0 - alpha) + current.y * alpha};
  return result;
}

} // namespace

int main() {
  // Window information
  InitWindow(screen_width, screen_height, "Simulation");
  SetTargetFPS(60);

  // Box information
  sim::Box box;
  box.position.y = box.size.y / 2.0;
  sim::Box previous_box = box;

  // Manual information
  constexpr double manual_weight_multiple = 2.0;

  // Burn information
  constexpr double burn_weight_multiple = 2.0;
  constexpr double burn_duration = 1.0; // seconds
  const int burn_steps = static_cast<int>(std::lround(burn_duration / sim::fixed_dt));

  int burn_steps_left = 0;
  std::optional<double> burn_height; // metres

  // Main game loop
  double accumulator = 0.0; // seconds
  int step_counter = 0;

  while (!WindowShouldClose()) {
    double frame_time = GetFrameTime(); // seconds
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

    // Thrust levels
    const double hover_thrust = box.mass * sim::gravity; // newtons, equals the weight
    const double manual_thrust = manual_weight_multiple * hover_thrust;
    const double burn_thrust = burn_weight_multiple * hover_thrust;

    // Get command
    sim::BoxCommand command{};
    if (IsKeyDown(KEY_SPACE)) {
      command.thrust = manual_thrust;
    } else if (IsKeyDown(KEY_H)) {
      command.thrust = hover_thrust;
    }
    if (IsKeyPressed(KEY_B) && burn_steps_left == 0) {
      burn_steps_left = burn_steps;
    }

    // Move forward in simulation
    while (accumulator >= sim::fixed_dt) {
      previous_box = box;

      sim::BoxCommand step_command = command;
      const bool is_burn_step = burn_steps_left > 0;
      if (is_burn_step) {
        step_command.thrust = burn_thrust;
        --burn_steps_left;
      }

      box = sim::step(box, step_command, sim::fixed_dt);

      if (is_burn_step) {
        burn_height = sim::bottom_height(box); // metres
      }

      accumulator -= sim::fixed_dt;
      ++step_counter;
      ++steps_this_frame;
    }

    // Draw
    BeginDrawing();
    ClearBackground(RAYWHITE);

    // Draw grid
    for (int i = -grid_lines_per_side; i <= grid_lines_per_side; ++i) {
      const double x = static_cast<double>(i) * grid_spacing; // metres
      DrawLineV(world_to_screen(sim::Vec2{.x = x, .y = 0.0}),
                world_to_screen(sim::Vec2{.x = x, .y = top_metres}), LIGHTGRAY);
    }
    for (int i = 0; i <= grid_lines_up; ++i) {
      const double y = static_cast<double>(i) * grid_spacing; // metres
      DrawLineV(world_to_screen(sim::Vec2{.x = -half_width_metres, .y = y}),
                world_to_screen(sim::Vec2{.x = half_width_metres, .y = y}), LIGHTGRAY);
    }

    // Draw floor
    constexpr float floor_thickness = 2.0f;
    DrawLineEx(world_to_screen(sim::Vec2{.x = -half_width_metres, .y = 0.0}),
               world_to_screen(sim::Vec2{.x = half_width_metres, .y = 0.0}), floor_thickness,
               DARKGRAY);

    // Draw box
    const double alpha = accumulator / sim::fixed_dt;

    const sim::Vec2 draw_position =
        interpolation(previous_box.position, box.position, alpha); // metres
    const Vector2 centre = world_to_screen(draw_position);         // pixels
    const Vector2 size = world_size_to_screen(box.size);           // pixels

    const Rectangle rectangle{.x = centre.x, .y = centre.y, .width = size.x, .height = size.y};
    const Vector2 pivot{.x = size.x / 2.0f, .y = size.y / 2.0f}; // centre of the rectangle
    constexpr float rotation_degrees = 0.0f;
    DrawRectanglePro(rectangle, pivot, rotation_degrees, MAROON);

    // Draw info text
    DrawFPS(10, 10);
    DrawText(std::format("Steps this frame: {}", steps_this_frame).c_str(), 10, 30, 20, DARKGRAY);
    DrawText(std::format("Simulation time: {:.2f} s", step_counter * sim::fixed_dt).c_str(), 10, 50,
             20, DARKGRAY);
    DrawText(std::format("Velocity: {:.2f} m/s", box.velocity.y).c_str(), 10, 70, 20, DARKGRAY);
    const std::string burn_text = burn_height ? std::format("Burn height: {:.3f} m", *burn_height)
                                              : std::string{"Burn height: no burn yet"};
    DrawText(burn_text.c_str(), 10, 90, 20, DARKGRAY);
    DrawText(std::format("Box height: {:.2f} m", sim::bottom_height(box)).c_str(), 10, 110, 20,
             DARKGRAY);

    EndDrawing();
  }

  // De-Initialization
  CloseWindow();

  return 0;
}

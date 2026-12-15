#pragma once
#include "sim/vec2.h"

namespace sim {
struct Box {
  Vec2 position{.x = 0.0, .y = 0.0}; // metres - box centre
  Vec2 size{.x = 0.5, .y = 0.5};     // metres
  Vec2 velocity{.x = 0.0, .y = 0.0}; // metres / second
  double mass = 2.0;                 // kilograms
};
struct BoxCommand {
  double thrust = 0.0; // newtons straight up
};
Box step(Box box, BoxCommand command, double dt); // dt in seconds
double bottom_height(const Box& box); // metres, height of the box's bottom above the floor
} // namespace sim

#pragma once
#include "sim/vec2.h"

namespace sim {
struct Box {
  Vec2 position{.x = 0.0, .y = 0.0};
  Vec2 size{.x = 50.0, .y = 50.0};
  double speed = 200.0;
};
struct BoxCommand {
  Vec2 direction{.x = 0.0, .y = 0.0};
};
Box step(Box box, BoxCommand command, double dt);
} // namespace sim

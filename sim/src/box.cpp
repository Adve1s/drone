#include "sim/box.h"
#include "sim/world.h"

namespace sim {
Box step(Box box, BoxCommand command, double dt) {
  const double net_force = command.thrust - box.mass * gravity; // newtons
  const double acceleration = net_force / box.mass;             // metres / second^2
  box.velocity.y += acceleration * dt;                          // metres / second
  box.position.y += box.velocity.y * dt;                        // metres
  if (bottom_height(box) < 0.0) {
    box.position.y = box.size.y / 2.0;
    box.velocity.y = 0.0;
  }
  return box;
}

double bottom_height(const Box& box) { return box.position.y - box.size.y / 2.0; }
} // namespace sim

#include "sim/box.h"

namespace sim {
Box step(Box box, BoxCommand command, double dt) {
  box.position.x += command.direction.x * box.speed * dt;
  box.position.y += command.direction.y * box.speed * dt;
  return box;
}
} // namespace sim

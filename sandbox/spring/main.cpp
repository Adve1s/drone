#include <cmath>
#include <format>
#include <iostream>

namespace {
constexpr double mass = 1.0;           // kilograms
constexpr double stiffness = 100.0;    // newtons / metre, the k in F = -k·x
constexpr double dt = 0.01;            // seconds
constexpr double run_time = 10.0;      // seconds
constexpr double print_interval = 1.0; // seconds

struct SpringState {
  double position = 0.0; // metres from the rest point, the x in the maths
  double velocity = 0.0; // metres / second
};

double acceleration(const SpringState& state) { // metres / second^2, from F = -k·x and a = F / m
  return -stiffness * state.position / mass;
}

double energy(const SpringState& state) { // joules
  return 0.5 * mass * state.velocity * state.velocity +
         0.5 * stiffness * state.position * state.position;
}

SpringState step_explicit(SpringState state) {
  const double start_acceleration = acceleration(state);
  state.position += state.velocity * dt;
  state.velocity += start_acceleration * dt;
  return state;
}

SpringState step_semi_implicit(SpringState state) {
  state.velocity += acceleration(state) * dt;
  state.position += state.velocity * dt;
  return state;
}

SpringState step_average_velocity(SpringState state) {
  SpringState pos_first = state;
  const double start_acceleration = acceleration(pos_first);
  pos_first.position += pos_first.velocity * dt;
  pos_first.velocity += start_acceleration * dt;

  SpringState vel_first = state;
  vel_first.velocity += acceleration(vel_first) * dt;
  vel_first.position += vel_first.velocity * dt;

  state.position = (pos_first.position + vel_first.position) / 2.0;
  state.velocity = (pos_first.velocity + vel_first.velocity) / 2.0;
  return state;
}

SpringState step_velocity_verlet(SpringState state) {
  const double start_acceleration = acceleration(state);
  state.position += state.velocity * dt + 0.5 * start_acceleration * dt * dt;
  state.velocity += 0.5 * (start_acceleration + acceleration(state)) * dt;
  return state;
}
} // namespace

int main() {
  constexpr SpringState start{.position = 1.0, .velocity = 0.0};
  const int step_count = static_cast<int>(std::lround(run_time / dt));
  const int steps_per_print = static_cast<int>(std::lround(print_interval / dt));

  SpringState explicit_state = start;
  SpringState semi_implicit_state = start;
  SpringState average_state = start;
  SpringState verlet_state = start;

  for (int i = 1; i <= step_count; ++i) {
    explicit_state = step_explicit(explicit_state);
    semi_implicit_state = step_semi_implicit(semi_implicit_state);
    average_state = step_average_velocity(average_state);
    verlet_state = step_velocity_verlet(verlet_state);
    if (i % steps_per_print == 0) {
      const double elapsed_time = i * dt; // seconds
      std::cout << std::format("{:4.1f} s {:14.4f} J {:12.4f} J {:12.4f} J {:12.4f} J\n",
                               elapsed_time, energy(explicit_state), energy(semi_implicit_state),
                               energy(average_state), energy(verlet_state));
    }
  }
}

#include <cmath>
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
  state.position += state.velocity * dt;
  state.velocity += acceleration(state) * dt;
  return state;
};

SpringState step_semi_implicit(SpringState state) {
  state.velocity += acceleration(state) * dt;
  state.position += state.velocity * dt;
  return state;
};

SpringState step_average_velocity(SpringState state) {
  SpringState pos_first = state;
  pos_first.position += pos_first.velocity * dt;
  pos_first.velocity += acceleration(pos_first) * dt;
  SpringState vel_first = state;
  vel_first.velocity += acceleration(vel_first) * dt;
  vel_first.position += vel_first.velocity * dt;
  state.position = (pos_first.position + vel_first.position) / 2;
  state.velocity = (pos_first.velocity + vel_first.velocity) / 2;
  return state;
}
} // namespace

int main() {
  constexpr SpringState start{.position = 1.0, .velocity = 0.0};
  const int step_count = static_cast<int>(std::lround(run_time / dt));
  const int steps_per_print = static_cast<int>(std::lround(print_interval / dt));

  SpringState explicit_state = start;
  SpringState semi_implicit = start;
  SpringState avarage = start;

  for (int i = 0; i < step_count; ++i) {
    explicit_state = step_explicit(explicit_state);
    semi_implicit = step_semi_implicit(semi_implicit);
    avarage = step_average_velocity(avarage);
    if (i % steps_per_print == 0) {
      std::cout << "Time: " << dt * i << "s" << std::endl;
      std::cout << "Explicit: " << energy(explicit_state) << "J" << std::endl;
      std::cout << "Semi-implicit: " << energy(semi_implicit) << "J" << std::endl;
      std::cout << "avarage: " << energy(avarage) << "J" << std::endl;
    }
  }

  // three copies of start, one per method, stepped side by side
}

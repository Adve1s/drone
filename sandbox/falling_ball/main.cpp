#include <cmath>
#include <iostream>

void simulate(double dt) {
  double y = 0;
  double v = 0;
  int step = 0;
  const double g = 9.81;
  long expected_steps = std::lround(1 / dt);

  while (step < expected_steps) {
    step++;
    v += g * dt;
    y += v * dt;
  }

  double y2 = 0;
  v = 0;
  step = 0;

  while (step < expected_steps) {
    step++;
    y2 += v * dt;
    v += g * dt;
  }

  std::cout << "dt: " << dt << " velocity-first y: " << y << " position-first y:" << y2
            << " real: 4.905" << std::endl;
}

int main() {
  simulate(0.25);
  simulate(1.0 / 30);
  simulate(1.0 / 60);
  simulate(1.0 / 100);
  simulate(1.0 / 144);
  return 0;
}

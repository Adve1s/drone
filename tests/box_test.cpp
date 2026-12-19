#include "sim/box.h"
#include "sim/timing.h"
#include "sim/world.h"
#include <cmath>
#include <gtest/gtest.h>

TEST(BoxStep, HoverThrustKeepsVelocity) {
  sim::Box box;
  box.position.y = 100.0; // metres, well above the floor
  box.velocity.y = 3.0;   // m/s, not zero, so "keeps" means something
  const sim::BoxCommand hover{.thrust = box.mass * sim::gravity}; // thrust = weight

  const sim::Box after = sim::step(box, hover, sim::fixed_dt);

  EXPECT_DOUBLE_EQ(after.velocity.y, box.velocity.y);
}

TEST(BoxStep, FreeFallDropsExpectedAmount) {
  constexpr double fall_time = 1.0;           // seconds
  constexpr double position_tolerance = 1e-9; // metres
  constexpr double velocity_tolerance = 1e-9; // m/s
  constexpr double start_height = 100.0;      // metres, well above the floor
  sim::Box box;
  box.position.y = start_height;

  const int steps = static_cast<int>(std::lround(fall_time / sim::fixed_dt));
  sim::Box after = box;
  for (int i = 0; i < steps; ++i) {
    after = sim::step(after, sim::BoxCommand{}, sim::fixed_dt);
  }

  const double exact_drop = 0.5 * sim::gravity * fall_time * fall_time;      // ½·g·t²
  const double euler_extra = 0.5 * sim::gravity * fall_time * sim::fixed_dt; // ½·g·t·dt
  EXPECT_NEAR(after.position.y, start_height - exact_drop - euler_extra, position_tolerance);
  EXPECT_NEAR(after.velocity.y, -sim::gravity * fall_time, velocity_tolerance);
}

TEST(BoxStep, FloorStopsFallingBox) {
  sim::Box box;
  box.position.y = box.size.y / 2.0; // metres
  box.velocity.y = -5.0;             // m/s, enough to fall to the ground in one step

  const sim::Box after = sim::step(box, sim::BoxCommand(), sim::fixed_dt);

  EXPECT_DOUBLE_EQ(sim::bottom_height(after), 0.0);
  EXPECT_DOUBLE_EQ(after.velocity.y, 0.0);
}

TEST(BoxStep, ThrustLiftsRestingBox) {
  sim::Box box;
  box.position.y = box.size.y / 2.0;
  const sim::BoxCommand lift{.thrust = box.mass * sim::gravity * 2.0}; // thrust = 2 * weight

  const sim::Box after = sim::step(box, lift, sim::fixed_dt);

  EXPECT_GT(after.velocity.y, box.velocity.y);
  EXPECT_GT(after.position.y, box.position.y);
}

TEST(BoxStep, HeavierBoxAcceleratesLess) {
  sim::Box light_box;
  light_box.mass = 1.0;
  light_box.position.y = light_box.size.y / 2.0;
  sim::Box heavy_box = light_box;
  heavy_box.mass = 2.0;

  const sim::BoxCommand lift{.thrust = heavy_box.mass * sim::gravity * 2.0};

  const sim::Box light_after = sim::step(light_box, lift, sim::fixed_dt);
  const sim::Box heavy_after = sim::step(heavy_box, lift, sim::fixed_dt);

  EXPECT_GT(light_after.velocity.y, heavy_after.velocity.y);
  EXPECT_GT(light_after.position.y, heavy_after.position.y);
}

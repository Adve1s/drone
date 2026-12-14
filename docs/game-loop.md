# Game loop

Explanation of how game loop works in this project.

## Overview
Simulation runs at 100 Hz, fixed delta time is defined in `timing.h` in `sim/include` folder.
Physics depend on delta time, it is fixed, so every machine and FPS give same deterministic result.

## What happens each frame
1) Get frame time and clamp if needed.
2) Add frame time to accumulator.
3) Read user inputs.
4) Run simulation steps based on accumulator time.
5) Calculate alpha (how much into next step we are).
6) Render everything

## Accumulator
Accumulator holds real time that hasn't been simulated, and based on that X amount of steps are run.
After that usually some time is left over because of fixed delta time that is taken for each step.

## Frame time clamp
Frame time is capped to `max_frame_time`. It prevents situations where one freeze frame falls behind so far, that its impossible to catch up and  it ends up in a spiral.

## Interpolation
Interpolation is done to smoothen transitions between frames. Because sim step time isn't synced to render time, it is needed to smoothen transitions. Alpha is calculated on each loop, which is basically how far in between steps are we, and depending on that with interpolation we get middle position and draw it.

## Sim time
Simulation time is calculated from step count and fixed delta, because raw time calculation wouldn't be accurate enough.
Because each loops `fixed_dt` is an `double` and they can't be stored exactly, so small errors add up with each loop.

## Controls
Arrow keys - box movement.
1-4 - FPS cap swapping.

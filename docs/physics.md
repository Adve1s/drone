# Physics

The sim moves one rigid body under two forces: thrust and its own weight.

## Forces
- **Thrust** `T` pushes the body up. It comes from the command, in newtons.
- **Weight** pulls the body down: `W = m * g`, where `m` is the mass and `g = 9.81 m/s²`.
- **Net force** is the sum of all forces, with up as positive: `F_net = T - m * g`.

Newton's 2nd law turns the net force into acceleration: `a = F_net / m`.

The same force gives a heavier body less acceleration. When thrust equals the weight, `F_net = 0` and `a = 0`, so the velocity stays the same. The body doesn't stop but keeps moving at the same speed.

## One step
Each step moves the sim forward by `dt` (see [game_loop.md](docs/game_loop.md)):

1. `F_net = T - m * g`
2. `a = F_net / m`
3. `v_new = v + a * dt`: velocity changes by acceleration * time
4. `y_new = y + v_new * dt`: position moves by the **new** velocity * time
5. Floor check (below)

This order (velocity first, then position with the new velocity) is called **semi-implicit Euler**. It's the standard method in game physics. It needs the forces only once per step, from the current state, and it stays stable for motion that swings back and forth, because it doesn't build up energy over time.

Its error is proportional to `dt`. With a constant acceleration `a`, the position ends up exactly `½·a·t·dt` too far after time `t`.

## Floor
The floor is at `y = 0`. If the bottom of the body ends a step below it, the body is put back on the floor and its downward velocity is set to 0. This stands in for the floor pushing back (the normal force), without calculating that force.

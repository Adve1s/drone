# Conventions

Describes conventions to use across the project.

## Units
| Quantity | Unit | Symbol |
|---|---|---|
| Length | metre | m |
| Time | second | s |
| Mass | kilogram | kg |
| Force | newton | N |
| Velocity | metre per second | m/s |
| Acceleration | metre per second squared | m/s² |
| Angle | radian | rad |

All physical values in the project use these units.

## World coordinates
The floor is at `y = 0`, and `y` points up. `x = 0` is the middle of the world, and `x` points right. An object's position is its centre.
Angles are in radians, positive counter-clockwise.

## Drawing
Pixels exist only in `app/`. Everything is converted from world coordinates in one place.

## Naming
| What | Style | Example |
|---|---|---|
| Types (struct, class, enum) | PascalCase | `Box`, `BoxCommand`, `Vec2` |
| Functions | snake_case | `step`, `bottom_height`, `world_to_screen` |
| Variables and parameters | snake_case | `burn_steps_left`, `frame_time` |
| Constants | snake_case, `constexpr` | `fixed_dt`, `pixels_per_metre` |
| Namespaces | lowercase | `sim` |
| Files | snake_case | `box.h`, `game_loop.md` |
| Macros | ALL_CAPS (only macros) | `KEY_SPACE` (from raylib) |

- Spelling is British: "metre", "centre".
- When a name holds a quantity whose unit isn't obvious, the unit can be part of the name: `half_width_metres`, `rotation_degrees`.
- Booleans read as a yes/no question: `is_burn_step`.

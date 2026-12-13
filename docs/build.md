# Build

## Layout
`app/` runs the real-time loop: it opens the window, turns input into commands for the simulation and renders the results. No physics in app/.
`sim/` is used for simulation model and rule definitions, this defines how everything happens, it doesn't know about real time, inputs or rendering. Only logic and math should be in sim/.
`tests/` is used for unit tests for sim/.

## How the targets fit together
drone is the main target that links everything together. It depends on drone_sim for the simulation logic, raylib for rendering, and uses drone_warnings for compilation flags, all as a PRIVATE.
drone_sim is the simulation target that contains the simulation logic and rules. It uses drone_warnings for compilation flags as a PRIVATE.
drone_warnings is an INTERFACE library that contains compilation flags. It is used by drone and drone_sim as a PRIVATE.
raylib is a third-party library used for rendering. It is linked to drone as a PRIVATE, but not to drone_sim, as the simulation logic should not depend on rendering.

## Building
For Linux (Debug): `cmake --preset linux-debug` and `cmake --build --preset linux-debug`. The output will be in build/linux-debug/app/drone.
For Windows (Debug): `cmake --preset windows-debug` and `cmake --build --preset windows-debug`. The output will be in build/windows-debug/app/Debug/drone.exe.

compile_commands.json is generated in build/linux-debug on Linux configurations and found through `.clangd` file.
raylib gets downloaded when project gets configured, using FetchContent, pinned to version 6.2.

## Requirements

- CMake 3.25 or newer (4.2 or newer for the Windows preset)
- A C++20 compiler: GCC on Linux, Visual Studio 2026 on Windows ("Desktop development with C++" workload)
- Git
- Linux only: Ninja and the window-system development packages. On Arch:

  ```
  sudo pacman -S --needed base-devel cmake ninja git libx11 libxrandr libxinerama libxcursor libxi libxext libxkbcommon wayland wayland-protocols mesa
  ```

raylib 6.2 is downloaded and built automatically on the first configure.

Project code is compiled as C++20 without compiler extensions, with warnings on.
cmake_minimum_required(VERSION 3.25...4.2)

project(Drone)

set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
  raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 6.2
  GIT_SHALLOW TRUE
  SYSTEM
)
FetchContent_MakeAvailable(raylib)

add_library(drone_warnings INTERFACE)
if(MSVC)
  target_compile_options(drone_warnings INTERFACE /W4)
else()
  target_compile_options(drone_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

add_subdirectory(sim)
add_subdirectory(app)
add_subdirectory(sandbox)

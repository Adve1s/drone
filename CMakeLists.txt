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
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.18.0
  GIT_SHALLOW TRUE
  SYSTEM
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib googletest)

enable_testing()

add_library(drone_warnings INTERFACE)
if(MSVC)
  target_compile_options(drone_warnings INTERFACE /W4)
else()
  target_compile_options(drone_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

add_subdirectory(sim)
add_subdirectory(app)
add_subdirectory(sandbox)
add_subdirectory(tests)

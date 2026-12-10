cmake_minimum_required(VERSION 3.23)

project(Drone)

set(CMAKE_CXX_EXTENSIONS OFF)

add_library(drone_warnings INTERFACE)
if(MSVC)
  target_compile_options(drone_warnings INTERFACE /W4)
else()
  target_compile_options(drone_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

add_subdirectory(sim)
add_subdirectory(app)

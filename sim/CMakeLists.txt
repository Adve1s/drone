add_library(drone_sim)

target_sources(drone_sim
  PRIVATE
    src/box.cpp

  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      include
    FILES
      include/sim/vec2.h
      include/sim/box.h
      include/sim/timing.h
      include/sim/world.h
)

target_compile_features(drone_sim PUBLIC cxx_std_20)
target_link_libraries(drone_sim PRIVATE drone_warnings)

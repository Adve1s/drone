add_library(drone_sim)

target_sources(drone_sim
  PRIVATE
    src/hello.cpp

  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      include
    FILES
      include/sim/hello.h
)

target_compile_features(drone_sim PUBLIC cxx_std_20)
target_link_libraries(drone_sim PRIVATE drone_warnings)

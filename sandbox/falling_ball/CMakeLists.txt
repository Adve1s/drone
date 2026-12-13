add_executable(falling_ball)

target_sources(falling_ball PRIVATE main.cpp)

target_compile_features(falling_ball PRIVATE cxx_std_20)
target_link_libraries(falling_ball PRIVATE drone_warnings)

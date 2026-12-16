add_executable(spring)

target_sources(spring PRIVATE main.cpp)

target_compile_features(spring PRIVATE cxx_std_20)
target_link_libraries(spring PRIVATE drone_warnings)

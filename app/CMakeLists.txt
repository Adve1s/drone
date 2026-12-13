add_executable(drone)

target_sources(drone PRIVATE main.cpp)

target_link_libraries(drone PRIVATE drone_sim drone_warnings raylib)


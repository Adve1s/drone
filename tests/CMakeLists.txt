add_executable(drone_sim_tests)

target_sources(drone_sim_tests PRIVATE box_test.cpp)

target_link_libraries(drone_sim_tests PRIVATE drone_sim drone_warnings GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(drone_sim_tests)

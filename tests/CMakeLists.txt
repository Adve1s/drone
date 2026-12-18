add_executable(tests)

target_sources(tests PRIVATE box_test.cpp)

target_link_libraries(tests PRIVATE drone_sim drone_warnings GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(tests)

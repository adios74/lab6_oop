add_executable(lab6_oop lab6_main.cpp src/lab6_func.cpp)
add_executable(lab6_tests test/lab6_tests.cpp src/lab6_func.cpp)
target_link_libraries(lab6_tests GTest::gtest_main)
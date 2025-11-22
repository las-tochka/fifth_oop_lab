cmake_minimum_required(VERSION 3.16)
project(fourth_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include_directories(include)

add_executable(main main.cpp)
target_include_directories(main PRIVATE include)
find_package(GTest REQUIRED)
add_executable(tests tests/tests.cpp)

target_include_directories(tests PRIVATE include)
target_link_libraries(tests PRIVATE GTest::gtest GTest::gtest_main pthread)

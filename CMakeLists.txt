cmake_minimum_required(VERSION 3.13)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -g")
project(assoc_structs CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(assoc_structs tests/main.cpp)
target_include_directories(assoc_structs PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(assoc_structs PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests/include)

add_subdirectory(tests_gtest)

target_include_directories(tree_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(tree_tests PRIVATE gtest_main
    gmock_main)

enable_testing()
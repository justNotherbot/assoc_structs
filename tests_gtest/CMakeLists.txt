include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/releases/download/v1.16.0/googletest-1.16.0.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP ON
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

file(GLOB TREE_TESTS_SRC "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(
  tree_tests
  ${TREE_TESTS_SRC}
)

target_include_directories(tree_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
include(GoogleTest)
gtest_discover_tests(tree_tests)
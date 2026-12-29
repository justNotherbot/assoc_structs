#pragma once

#include <stdexcept>

namespace my_stl_tests {

class TestException : public std::exception {
  const char* str_;
public:
  TestException(const char* ptr) : str_{ptr} {}

  const char* what() const noexcept override {
    return str_;
  }
};
} // namespace my_stl_tests

#define MY_ASSERT_IMPL(Expression, line) do { if(!(Expression)) {throw ::my_stl_tests::TestException{"Error: " #Expression " in file " __FILE__ ":" #line};} } while(false)

#define MY_ASSERT_BASE(Expression, line) MY_ASSERT_IMPL(Expression, line)

#define MY_ASSERT_EQ(a, b) MY_ASSERT_BASE(a == b, __LINE__)
#define MY_ASSERT_LE(a, b) MY_ASSERT_BASE(a <= b, __LINE__)
#define MY_ASSERT_GE(a, b) MY_ASSERT_BASE(a >= b, __LINE__)
#define MY_ASSERT_NE(a, b) MY_ASSERT_BASE(a != b, __LINE__)
#define MY_ASSERT_TRUE(a) MY_ASSERT_BASE(a, __LINE__)
#define MY_ASSERT_FALSE(a) MY_ASSERT_BASE(!(a), __LINE__)

#pragma once

#include <cassert>
#include <cstddef>
#include <cstdlib>

#include <iostream>
#include <stdexcept>
#include <utility>

namespace tree_check {

template <typename T>
class TestAllocator final {
  std::size_t diff_ = 0;

 public:
  using value_type = T;
  using propagate_on_container_swap = std::true_type;

  friend void swap(TestAllocator& a, TestAllocator& b) noexcept {
    std::swap(a.diff_, b.diff_);
  }

  TestAllocator() = default;

  TestAllocator(const TestAllocator& other) = default;

  template<typename U>
  TestAllocator(const TestAllocator<U>& other) : diff_{other.GetDiff()} {}

  TestAllocator& operator=(const TestAllocator& other) = default;

  std::size_t GetDiff() const noexcept {
    return diff_;
  }

  T* allocate(std::size_t cnt) {
    T* out = static_cast<T*>(std::malloc(cnt * sizeof(T)));
    if (out == nullptr) {
      throw std::bad_alloc{};
    }
    diff_ += cnt;
    return out;
  }

  void deallocate(T* ptr, std::size_t cnt) {
    if (ptr == nullptr) {
      assert(cnt == 0);
      std::cerr << "Test allocator: nullptr provided to deallocate\n";
      return;
    }
    assert(cnt <= diff_);
    std::free(ptr);
    diff_ -= cnt;
  }

  friend bool operator==(
    const TestAllocator&, const TestAllocator&) noexcept {
    return true;
  }

  friend bool operator!=(
    const TestAllocator&, const TestAllocator&) noexcept {
    return false;
  }

  ~TestAllocator() { assert(diff_ == 0); }
};
}  // namespace tree_check
#pragma once

#include <cstdint>

#include <memory>
#include <vector>

namespace my_stl_tests {

class AllocationLog {
public:
  struct log_entry_t {
    std::uint64_t alloc_id;
    bool is_deallocation;
  };
private:
  std::vector<log_entry_t> log_;
public:
  std::size_t Size() const { return log_.size(); }

  void AddEntry(std::uint64_t id, bool is_dealloc) {
    log_.emplace_back(id, is_dealloc);
  }

  log_entry_t GetEntryAt(std::size_t index) {
    return log_.at(index);
  }
};

template<typename T>
class StatefulAllocator {
  std::uint64_t alloc_id_ = 0U;
  std::shared_ptr<AllocationLog> log_ptr_;
public:
  using value_type = T;
  using pointer = T*;
  using propagate_on_container_copy_assignment = std::true_type;
  using propagate_on_container_move_assignment = std::true_type;
  using propagate_on_container_swap            = std::true_type;

  StatefulAllocator() = default;

  StatefulAllocator(
    std::uint64_t id, std::shared_ptr<AllocationLog> log) : 
      alloc_id_{id}, log_ptr_{log} {}

  std::shared_ptr<AllocationLog> GetLogPtr() const noexcept {
    return log_ptr_;
  }

  std::uint64_t GetId() const noexcept {
    return alloc_id_;
  }

  template<typename U>
  StatefulAllocator(const StatefulAllocator<U>& other) : 
    alloc_id_{other.GetId()}, log_ptr_{other.GetLogPtr()} {}

  pointer allocate(std::size_t cnt) noexcept {
    log_ptr_->AddEntry(alloc_id_, false);
    return (pointer)std::malloc(cnt * sizeof(value_type));
  }

  void deallocate(pointer ptr, std::size_t cnt) noexcept {
    std::free(ptr);
    log_ptr_->AddEntry(alloc_id_, true);
  }

  friend bool operator==(const StatefulAllocator& a, const StatefulAllocator& b) {
    return a.alloc_id_ == b.alloc_id_;
  }

  friend bool operator!=(const StatefulAllocator& a, const StatefulAllocator& b) {
    return !(a == b);
  }
};
} // namespace my_stl_tests

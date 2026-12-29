#pragma once

#include <containers.hpp>

#include "stateful_allocator.hpp"

namespace my_stl_tests {

class StatefulAllocatorTests {
  void Test1() const noexcept {
    AllocationLog* raw_ptr = new AllocationLog;
    std::shared_ptr<AllocationLog> log_ptr(raw_ptr);
    StatefulAllocator<int> alloc(123, log_ptr);
    {
      my_stl::Set<int, std::less<int>, StatefulAllocator<int>> test_set{
        std::less<int>{}, alloc};
      test_set.insert(32);
    }
    assert(log_ptr->Size() == 2);
    assert(log_ptr->GetEntryAt(0).alloc_id == 123);
    assert(log_ptr->GetEntryAt(0).is_deallocation == false);
    assert(log_ptr->GetEntryAt(1).alloc_id == 123);
    assert(log_ptr->GetEntryAt(1).is_deallocation == true);
  }
public:
  void VerifyAllCases() const noexcept {
    Test1();
  }
};
}

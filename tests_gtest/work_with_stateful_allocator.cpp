#include <containers.hpp>

#include <gtest/gtest.h>

#include "stateful_allocator.hpp"

TEST(AllocatorTests, StatefulAllocator) {
  my_stl_tests::AllocationLog* raw_ptr = new my_stl_tests::AllocationLog;
  std::shared_ptr<my_stl_tests::AllocationLog> log_ptr(raw_ptr);
  my_stl_tests::StatefulAllocator<int> alloc(123, log_ptr);
  {
    my_stl::Set<int, std::less<int>, my_stl_tests::StatefulAllocator<int>> test_set{
      std::less<int>{}, alloc};
    test_set.insert(32);
  }
  ASSERT_EQ(log_ptr->Size(), 2);
  ASSERT_EQ(log_ptr->GetEntryAt(0).alloc_id, 123);
  ASSERT_FALSE(log_ptr->GetEntryAt(0).is_deallocation);
  ASSERT_EQ(log_ptr->GetEntryAt(1).alloc_id, 123);
  ASSERT_TRUE(log_ptr->GetEntryAt(1).is_deallocation);
}
#include <gtest/gtest.h>

#include <containers.hpp>
#include <set>
#include <vector>

#include "test_allocator.hpp"

namespace {

template<typename Test, typename IntToKey, typename Control>
class ContainerTester final {
public:
  using test_type = Test;
  using value_type = typename test_type::value_type;
  using converter_type = IntToKey;
  using control_type = Control;

private:
  converter_type converter_;

  template <typename MySet, typename StdSet>
  static ::testing::AssertionResult CompareToStdSet(const MySet& my_set,
                                            const StdSet& std_set) {
    if (my_set.size() != std_set.size()) {
      return ::testing::AssertionFailure() << "Sizes aren't equal";
    }
    auto st_it = my_set.begin();
    for (auto key : std_set) {
      if (key != *st_it) {
        return ::testing::AssertionFailure() << "Forward pass: iterators not equal";
      }
      ++st_it;
    }
    auto my_rev_it = my_set.crbegin();
    auto std_rev_it = std_set.crbegin();
    while (std_set.crend() != std_rev_it) {
      if (*my_rev_it != *std_rev_it) {
        return ::testing::AssertionFailure() << "Backward pass: iterators not equal";
      }
      my_rev_it++;
      std_rev_it++;
    }

    return ::testing::AssertionSuccess();
  }

  std::vector<value_type> ToKeyVec(const std::vector<int>& intvec) const {
    std::vector<value_type> ret;
    for(auto i: intvec) {
      ret.push_back(converter_(i));
    }
    return ret;
  }

  void IterationTest() const noexcept {
    std::vector<int> keys = {1, 9, 5, 2, 6};
    test_type tr;
    tr.get_allocator();
    tr.max_size();
    control_type set_keys;
    for(auto key: keys) {
      value_type act_key = converter_(key);
      auto [iter, was_inserted] = tr.insert(act_key);
      auto [s_iter, s_was_inserted] = set_keys.insert(act_key);
      ASSERT_EQ(was_inserted, s_was_inserted);
    }

    ASSERT_TRUE(CompareToStdSet(tr, set_keys));
  }

  void FromVectorTest() const noexcept {
    std::vector<int> int_vec = {5, 2, 13, 42, 21, 32};
    std::vector<value_type> key_vec = ToKeyVec(int_vec);
    ASSERT_EQ(int_vec.size(), key_vec.size());
    test_type tr{key_vec.begin(), key_vec.end()};
    control_type target{key_vec.begin(), key_vec.end()};
    ASSERT_TRUE(CompareToStdSet(tr, target));
    const test_type& cref = tr;
    ASSERT_TRUE(CompareToStdSet(cref, target));
  }

  void CopyTest() const noexcept {
    std::vector<int> int_vec = {1, 89, 211, -3, 344, 45, 3};
    std::vector<value_type> key_vec = ToKeyVec(int_vec);
    test_type tr{key_vec.begin(), key_vec.end()};
    test_type tr1 = tr;
    ASSERT_EQ(tr1, tr);
    control_type target{key_vec.begin(), key_vec.end()};
    ASSERT_TRUE(CompareToStdSet(tr, target));
    ASSERT_TRUE(CompareToStdSet(tr1, target));
    test_type tr2;
    tr2.insert(converter_(3));
    ASSERT_NE(tr1, tr2);
    ASSERT_NE(tr, tr2);
    tr2 = tr;
    ASSERT_EQ(tr1, tr2);
    ASSERT_EQ(tr, tr2);
    ASSERT_TRUE(CompareToStdSet(tr2, target));
  }

  void EmplaceTest() const noexcept {
    test_type tr;
    auto [iter, is_inserted] = tr.emplace(converter_(1));
    ASSERT_TRUE(is_inserted);
    ASSERT_NE(tr.find(1), tr.end());
    ASSERT_EQ(tr.size(), 1);
  }

  void EraseTest() const noexcept {
    std::vector<int> int_vec = {2, 54, 4, 9};
    std::vector<int> delete_vec = {2, 4, 6, 8};
    std::vector<value_type> key_vec = ToKeyVec(int_vec);
    test_type tr{key_vec.begin(), key_vec.end()};
    tr.erase(delete_vec.begin(), delete_vec.end());
    std::vector<value_type> res_key = {key_vec[1], key_vec[3]};
    test_type res_tr{res_key.begin(), res_key.end()};
    ASSERT_EQ(res_tr, tr);
    ASSERT_EQ(res_tr.count(54), 1);
    ASSERT_EQ(res_tr.count(9), 1);
    ASSERT_TRUE(res_tr.contains(54));
    ASSERT_TRUE(res_tr.contains(9));
  }
public:
  void VerifyAllCases() const noexcept {
    IterationTest();
    FromVectorTest();
    CopyTest();
    EmplaceTest();
    EraseTest();
  }
};

struct NoDefaultConstructible {
  int val;

  NoDefaultConstructible(int x) : val{x} {}

  friend bool operator<(const NoDefaultConstructible& a,
    const NoDefaultConstructible& b) noexcept {
    return a.val < b.val;
  }

  friend bool operator==(const NoDefaultConstructible& a,
    const NoDefaultConstructible& b) noexcept {
    return a.val == b.val;
  }

  friend bool operator!=(const NoDefaultConstructible& a,
    const NoDefaultConstructible& b) noexcept {
    return !(a == b);
  }
};

struct NdcCompare {
  bool operator()(const NoDefaultConstructible& a, 
    const NoDefaultConstructible& b) const noexcept {
    return a.val < b.val;
  }
};

struct NdcFromInt {
  NoDefaultConstructible operator()(int x) const noexcept {
    return NoDefaultConstructible{x};
  }
};
}  // namespace

TEST(ContainerTests, SetContainerInt) {
  using set_tests = ContainerTester<
    my_stl::Set<int, std::less<int>, 
    tree_check::TestAllocator<int>>, trees::Identity<int>, std::set<int>>;
  set_tests tester;
  tester.VerifyAllCases();
}

TEST(ContainerTests, SetContainerNoDefaultConstructible) {
  using set_tests_no_default = ContainerTester<
    my_stl::Set<NoDefaultConstructible, NdcCompare, 
    tree_check::TestAllocator<int>>, 
    NdcFromInt, 
    std::set<NoDefaultConstructible>>;
  set_tests_no_default no_default_tester;
  no_default_tester.VerifyAllCases();
}

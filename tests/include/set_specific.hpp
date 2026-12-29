#pragma once

#include <cassert>

#include <string>
#include <vector>

#include <containers.hpp>

namespace my_stl_tests {

class SetSpecificTests {
  void InitializerList() {
    my_stl::Set<std::string> my_set{"bb", "aa", "a", "kk", "lmn"};
    std::vector<std::string> res{my_set.begin(), my_set.end()};
    std::vector<std::string> target{"a", "aa", "bb", "kk", "lmn"};
    assert(res == target);
    my_stl::Set<std::string> another_set{my_set};
    assert(another_set == my_set);
  }

  void EqualRange() {
    my_stl::Set<int> my_set{1, 2, 3, 4};
    auto lo = my_set.lower_bound(3);
    auto upp = my_set.upper_bound(3);
    int val_lo = *lo;
    int val_upp = *upp;
    assert(val_lo == 3 && val_upp == 4);
    auto [lt, rt] = my_set.equal_range(3);
    assert(*lt == 3 && *rt == 4);
  }
public:
  void VerifyAllCases() {
    InitializerList();
    EqualRange();
  }
};
} // namespace my_stl_tests

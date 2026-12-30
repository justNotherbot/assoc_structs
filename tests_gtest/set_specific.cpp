#include <string>
#include <vector>

#include <gtest/gtest.h>

#include <containers.hpp>

TEST(SetSpecific, InitializerList) {
  my_stl::Set<std::string> my_set{"bb", "aa", "a", "kk", "lmn"};
  std::vector<std::string> res{my_set.begin(), my_set.end()};
  std::vector<std::string> target{"a", "aa", "bb", "kk", "lmn"};
  EXPECT_EQ(res, target);
  my_stl::Set<std::string> another_set{my_set};
  EXPECT_EQ(another_set, my_set);
}

TEST(SetSpecific, EqualRange) {
  my_stl::Set<int> my_set{1, 2, 3, 4};
  auto lo = my_set.lower_bound(3);
  auto upp = my_set.upper_bound(3);
  int val_lo = *lo;
  int val_upp = *upp;
  assert(val_lo == 3 && val_upp == 4);
  EXPECT_EQ(val_lo, 3);
  EXPECT_EQ(val_upp, 4);
  auto [lt, rt] = my_set.equal_range(3);
  EXPECT_EQ(*lt, 3);
  EXPECT_EQ(*rt, 4);
}

TEST(SetSpecific, ExtractTests) {
  my_stl::Set<int> my_set{1, 2, 3, 4};
  my_set.extract(3);
  my_set.extract(3);
  EXPECT_EQ(my_set.size(), 3);
}

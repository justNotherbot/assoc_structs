#pragma once

#include <cassert>
#include <cstddef>
#include <cstdlib>
#include <ctime>

#include <algorithm>
#include <functional>
#include <random>
#include <utility>
#include <vector>

#include <common_operations.hpp>
#include <redblack/rb_tree.hpp>

#include <my_asserts.hpp>

namespace tree_check {

namespace redblack {
template<trees::requirements::TreeType Tree>
class Verificator {
public:
  using test_type = Tree;
  using test_node_type = typename test_type::node_type;
private:
  static void GetBlackHeight(const test_node_type* node, std::size_t& out) noexcept {
    MY_ASSERT_NE(node, nullptr);
    std::size_t cnt_l = 0;
    std::size_t cnt_r = 0;
    if(node->left != nullptr) {
      MY_ASSERT_TRUE(!node->is_red || !node->left->is_red);
      GetBlackHeight(node->left, cnt_l);
    }
    if(node->right != nullptr) {
      MY_ASSERT_TRUE(!node->is_red || !node->right->is_red);
      GetBlackHeight(node->right, cnt_r);
    }
    MY_ASSERT_TRUE(cnt_l == cnt_r || node->left == nullptr || node->right == nullptr);
    out = std::max(cnt_l, cnt_r) + !node->is_red;
  }
public:
  void operator() (const test_type& tree) const {
    if(tree.root == nullptr) {
      return;
    }
    std::size_t _;
    GetBlackHeight(tree.root, _);
  }
};
} // namespace redblack
} // namespace tree_check

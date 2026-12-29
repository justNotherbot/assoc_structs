#pragma once

#include <utility>

#include <tree_common.hpp>

#include <my_asserts.hpp>

namespace tree_check {

template<trees::requirements::TreeType Tree>
class BstVerificator final {
public:
  using test_type = Tree;
  using test_key_type = typename test_type::key_type;
  using test_value_type = typename test_type::value_type;
  using test_projector_type = typename test_type::projection_type;
  using test_node_type = typename test_type::node_type;
private:
  using key_pair_type = std::pair<test_key_type, test_key_type>;

  static void MergeSegments(
    const key_pair_type& p1, 
    const key_pair_type& p2,
    key_pair_type& out) {
    MY_ASSERT_TRUE(p1.first <= p1.second && p2.first <= p2.second);
    MY_ASSERT_LE(p1.second, p2.first);
    out = {p1.first, p2.second};
  }

  static void GetRange(
    const test_node_type* node, const test_projector_type& projector,
    key_pair_type& out) noexcept {
    MY_ASSERT_NE(node, nullptr);
    key_pair_type res{
      projector(node->value), 
      projector(node->value)};
    if(node->left != nullptr) {
      MY_ASSERT_NE(node->left, node);
      key_pair_type segl;
      GetRange(node->left, projector, segl);
      MergeSegments(segl, res, res);
    }
    if(node->right != nullptr) {
      MY_ASSERT_NE(node->right, node);
      key_pair_type segr;
      GetRange(node->right, projector, segr);
      MergeSegments(res, segr, res);
    }
    out = res;
  }

  static void CheckParents(
    const test_node_type* node, 
    const test_node_type* root) noexcept {
    if(node == nullptr) {
      return;
    }
    if(node == root) {
      MY_ASSERT_EQ(node->parent, nullptr);
    } else {
      MY_ASSERT_TRUE(node->parent != nullptr && 
        (node == node->parent->left || 
        node == node->parent->right) && 
        node->parent->left != node->parent->right);
    }
    CheckParents(node->left, root);
    CheckParents(node->right, root);
  }
public:
  void operator() (const test_type& tree) const {
    if(tree.root == nullptr) {
      return;
    }
    key_pair_type _;
    GetRange(tree.root, tree.projector, _);
    CheckParents(tree.root, tree.root);
  }
};
} // namespace tree_check

#pragma once

#include <cassert>

#include <stdexcept>

namespace trees {

template<typename Node>
class SingleNodeAllocator {
  Node* node_ = nullptr;
public:
  using value_type = Node;
  using pointer = Node*;

  SingleNodeAllocator() = default;

  SingleNodeAllocator(Node* node) : node_{node} {}

  pointer GetNode() { return node_; }

  pointer allocate(std::size_t cnt) {
    if(node_ == nullptr || cnt < 1) {
      throw std::bad_alloc{};
    }
    pointer out = node_;
    node_ = nullptr;
    return out;
  }

  template<typename ... Args>
  void construct(pointer, Args&&...) {}

  void destroy(pointer ptr) { ptr->left = nullptr; ptr->right = nullptr; }

  void deallocate(pointer ptr, std::size_t cnt) {
    if(ptr == nullptr || cnt < 1) {
      return;
    }
    assert(node_ == nullptr);
    node_ = ptr;
  }

  friend bool operator==(const SingleNodeAllocator& a, const SingleNodeAllocator& b) {
    return false;
  }

  friend bool operator!=(const SingleNodeAllocator& a, const SingleNodeAllocator& b) {
    return true;
  }
};
} // namespace trees
